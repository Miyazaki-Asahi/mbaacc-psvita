/* Two-player UDP lockstep. LAN is direct. Online prefers direct and can
 * fall back to an address-verified relay. Uses the game thread only.
 * All frames are absolute within this session. A scene barrier changes the
 * epoch so a delayed input from character select cannot reach the fight. */
#include "peer63.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef __vita__
#include <psp2/net/net.h>
#include <psp2/net/netctl.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/rng.h>
extern int mb_startnet63(void); /* hle.c owns the shared SceNet pool */
typedef SceNetSockaddrIn Address;
typedef SceNetSockaddr SockAddr;
typedef unsigned SockLen;
typedef int Socket;
#define BAD_SOCKET (-1)
#define udp_send sceNetSendto
#define udp_recv sceNetRecvfrom
#define udp_close sceNetSocketClose
#define net16 sceNetHtons
#define net32 sceNetHtonl
#define net_parse sceNetInetPton
#define AF_INET SCE_NET_AF_INET
#define PEER_CONFIG "ux0:data/mbaacc/peer63.txt"
#define PEER_DEFAULT "app0:/sce_sys/peer123.txt"
static unsigned now_ms(void) { return (unsigned)(sceKernelGetProcessTimeWide()/1000); }
static int random_id(uint64_t *id) { return sceKernelGetRandomNumber(id, sizeof *id) >= 0; }
static Socket open_udp(Address *local, int lan)
{
    int fd = sceNetSocket("MBAA P2P", SCE_NET_AF_INET, SCE_NET_SOCK_DGRAM, 0);
    if (fd < 0) return BAD_SOCKET;
    int on = 1;
    if (sceNetSetsockopt(fd, SCE_NET_SOL_SOCKET, SCE_NET_SO_NBIO, &on, sizeof on) < 0 ||
        (lan && sceNetSetsockopt(fd, SCE_NET_SOL_SOCKET, SCE_NET_SO_BROADCAST, &on, sizeof on) < 0) ||
        sceNetBind(fd, (SockAddr *)local, sizeof *local) < 0) {
        udp_close(fd);
        return BAD_SOCKET;
    }
    return fd;
}
#elif defined(PEER63_TEST)
/* Host test adapter. Real sockets, virtual clock, loopback discovery target. */
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET Socket;
typedef int SockLen;
#define BAD_SOCKET INVALID_SOCKET
#define udp_close closesocket
#else
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>
typedef int Socket;
typedef socklen_t SockLen;
#define BAD_SOCKET (-1)
#define udp_close close
#endif
typedef struct sockaddr_in Address;
typedef struct sockaddr SockAddr;
#define udp_send sendto
#define udp_recv recvfrom
#define net16 htons
#define net32 htonl
#define net_parse inet_pton
#define PEER_CONFIG "peer63.txt"
#define PEER_DEFAULT "peer123.txt"
static unsigned clock_ms, local_port, discovery_port, drop_frames;
static uint64_t test_id;
void peer63_test_setup(unsigned local, unsigned target, unsigned id)
{
    local_port = local;
    discovery_port = target;
    test_id = UINT64_C(0x7efba12500000000) | id;
    drop_frames = 0;
}
void peer63_test_clock(unsigned ms) { clock_ms = ms; }
void peer63_test_drop(unsigned count) { drop_frames = count; }
static unsigned now_ms(void) { return clock_ms; }
static int random_id(uint64_t *id) { *id = test_id; return 1; }
static Socket open_udp(Address *local, int lan)
{
    (void)lan;
#ifdef _WIN32
    static int started;
    WSADATA data;
    if (!started && WSAStartup(MAKEWORD(2, 2), &data)) return BAD_SOCKET;
    started = 1;
#endif
    Socket fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == BAD_SOCKET) return BAD_SOCKET;
#ifdef _WIN32
    u_long on = 1;
    int err = ioctlsocket(fd, FIONBIO, &on);
#else
    int err = fcntl(fd, F_SETFL, O_NONBLOCK);
#endif
    if (err || bind(fd, (SockAddr *)local, sizeof *local) < 0) {
        udp_close(fd);
        return BAD_SOCKET;
    }
    return fd;
}
#else
#error "Define __vita__ for the console or PEER63_TEST for the host tests"
#endif

enum {
    PORT = 37663, SEARCH_MS = 120000, SIGNAL_MS = 10000, PUNCH_MS = 15000, IDLE_MS = 15000,
    BARRIER_MS = 120000, HISTORY = 12, SLOTS = 32,
    LEGACY_MS = 1500, RELAY_MS = 1200,
    HEADER = 28, META = HEADER + 12, SAMPLES = META + 4, MAX_SIZE = SAMPLES + HISTORY*4
};
typedef unsigned char Byte;
typedef struct {
    int state, mode, host;
    Socket fd;
    Address target, peer;
    uint64_t self, other, cookie;
    unsigned options, incompatible;
    int legacy, can_relay, relayed;
    int discover;
    unsigned local_ip, netmask, last_info;
    uint64_t probe;
    unsigned room, seed, started, last_rx, last_search, last_send, last_progress;
    unsigned frame, epoch, key, base, end, delay;
    unsigned mine[SLOTS], theirs[SLOTS];
    Byte valid[SLOTS];
    int pending, seen, grace;
    unsigned sync_start, want, next_key, next_frame;
} Session;

static Session s = { .fd = BAD_SOCKET };

static Address address(unsigned ip, unsigned port)
{
    Address a;
    memset(&a, 0, sizeof a);
#ifdef __vita__
    a.sin_len = sizeof a;
#endif
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = net32(ip);
    a.sin_port = net16((uint16_t)port);
    return a;
}

static int unicast(const Address *a)
{
    unsigned first = net32(a->sin_addr.s_addr) >> 24;
    return a->sin_port && first && first < 224;
}

/* A service is separate from the IP that Wi-Fi assigned to the Vita.
 * Never store dynamic addresses, and never mistake the router for a server.
 * Missing, AUTO, and the R122 documentation example all request discovery. */
static int server_address(const char *path, Address *out)
{
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    char buf[64] = {0};
    int ok = fgets(buf, sizeof buf, f) != NULL;
    fclose(f);
    if (!ok) return 0;
    char *ip = buf;
    if (!strncmp(ip, "\xef\xbb\xbf", 3)) ip += 3;
    ip += strspn(ip, " \t");
    ip[strcspn(ip, "\r\n \t")] = 0;
    if (!*ip || *ip == '#' || !strcmp(ip, "AUTO") || !strcmp(ip, "auto") ||
        !strcmp(ip, "192.0.2.10:37663") || !strcmp(ip, "192.0.2.10")) return 0;
    char *port = strchr(ip, ':');
    unsigned num = PORT;
    if (port) {
        *port++ = 0;
        if (!*port || strlen(port) > 5 || port[strspn(port, "0123456789")]) return -1;
        num = (unsigned)strtoul(port, NULL, 10);
        if (!num || num > 65535) return -1;
    }
    *out = address(0, num);
    return net_parse(AF_INET, ip, &out->sin_addr) == 1 && unicast(out) ? 1 : -1;
}

/* Refresh while still looking for a local endpoint. Once paired, the
 * transport keeps its verified addresses and no longer touches NetCtl. */
static int local_subnet(unsigned ip, unsigned mask)
{
    unsigned hosts = ~mask;
    return mask && hosts > 1 && !(hosts & (hosts+1)) && (ip>>24) &&
           (ip>>24)<224 && (ip & hosts) && (ip & hosts)!=hosts;
}

static void local_network(unsigned now)
{
    unsigned ip = 0, mask = 0;
#ifdef __vita__
    SceNetCtlInfo info = {0};
    int owned = sceNetCtlInit() == 0;
    if (sceNetCtlInetGetInfo(SCE_NETCTL_INFO_GET_IP_ADDRESS, &info) >= 0) {
        info.ip_address[sizeof info.ip_address-1] = 0;
        if (net_parse(AF_INET, info.ip_address, &ip) != 1) ip = 0;
    }
    memset(&info, 0, sizeof info);
    if (sceNetCtlInetGetInfo(SCE_NETCTL_INFO_GET_NETMASK, &info) >= 0) {
        info.netmask[sizeof info.netmask-1] = 0;
        if (net_parse(AF_INET, info.netmask, &mask) != 1) mask = 0;
    }
    if (owned) sceNetCtlTerm();
    ip = net32(ip);
    mask = net32(mask);
#else
    ip = 0x7f000001u;
    mask = 0xff000000u;
#endif
    s.local_ip = s.netmask = 0;
    if (local_subnet(ip, mask)) {
        s.local_ip = ip;
        s.netmask = mask;
    }
#ifdef PEER63_TEST
    s.target = address(0x7f000001, discovery_port);
#else
    s.target = address(s.local_ip | ~s.netmask, PORT);
#endif
    s.last_info = now;
}

/* The larger linked stage list must never be paired with the old list.
 * Both direct and relayed packets pin the roster and display flags. */
extern unsigned mb_fullscreen116(void);
extern int mb_hidden73(void);
enum { DIRECT_VERSION = 122 };
static unsigned options118(void)
{
    return (mb_fullscreen116() ? 1u : 0u) | (mb_hidden73() ? 2u : 0u);
}

/* Wire prefix: MB63, verb, version, options, zero, room, sender, recipient.
 * Integers are little-endian except for the server's IPv4 and UDP port. */
static void put32(Byte *p, uint32_t v)
{
    p[0] = (Byte)v; p[1] = (Byte)(v >> 8); p[2] = (Byte)(v >> 16); p[3] = (Byte)(v >> 24);
}
static uint32_t get32(const Byte *p)
{
    return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}
static void put64(Byte *p, uint64_t v) { put32(p, (uint32_t)v); put32(p + 4, (uint32_t)(v >> 32)); }
static uint64_t get64(const Byte *p) { return get32(p) | (uint64_t)get32(p + 4) << 32; }

static void header(Byte *p, int verb, uint64_t to)
{
    memcpy(p, "MB63", 4);
    p[4] = (Byte)verb;
    int server = verb == 'H' || verb == 'J' || verb == 'A' || verb == 'X';
    p[5] = server && s.legacy ? 0 : DIRECT_VERSION;
    p[6] = server && s.legacy ? 0 : (Byte)s.options;
    p[7] = 0;
    put32(p + 8, s.room);
    put64(p + 12, s.self);
    put64(p + 20, to);
}

static void send_bytes(const Address *a, const Byte *p, unsigned size)
{
    if (a == &s.peer && s.relayed) a = &s.target;
#ifdef PEER63_TEST
    if ((p[4] == 'F' || p[4] == 'S') && drop_frames) { --drop_frames; return; }
#endif
    /* Transient queue pressure is handled by resending the input window. */
    udp_send(s.fd, (const char *)p, size, 0, (const SockAddr *)a, sizeof *a);
}

static void signal_to(const Address *a, int verb, uint64_t to)
{
    Byte p[HEADER];
    header(p, verb, to);
    send_bytes(a, p, sizeof p);
}

static int finish(int result)
{
    if (s.fd != BAD_SOCKET) {
        for (int i = 0; i < 3; ++i) {
            if (s.other) signal_to(&s.peer, 'Q', s.other);
            if (s.mode != PEER63_LAN && !s.discover) signal_to(&s.target, 'X', s.can_relay ? s.other : 0);
        }
        udp_close(s.fd);
    }
    memset(&s, 0, sizeof s);
    s.fd = BAD_SOCKET;
    s.state = result;
    return result;
}

void peer63_stop(void) { finish(PEER63_IDLE); }
int peer63_host(void) { return s.host; }
int peer63_incompatible(void) { return s.state == PEER63_WAIT && s.incompatible; }
unsigned peer63_seed(void) { return s.seed; }
unsigned peer63_frame(void) { return s.frame; }

int peer63_start(int mode, unsigned room)
{
    peer63_stop();
    if (mode < PEER63_LAN || mode > PEER63_AUTO || ((mode == PEER63_HOST || mode == PEER63_JOIN) && room > 999999))
        return finish(PEER63_CONFIG);
    s.options = options118();
    s.mode = mode;
    s.host = mode == PEER63_HOST;
    s.delay = mode == PEER63_LAN ? 2 : 4;
    s.room = mode == PEER63_LAN ? 0 : mode == PEER63_AUTO ? 1000000 : room;
#ifdef PEER63_TEST
    Address local = address(0x7f000001, local_port);
#else
    if (!mb_startnet63()) return finish(PEER63_NET);
    Address local = address(0, mode == PEER63_LAN ? PORT : 0);
#endif
    if (!random_id(&s.self) || !s.self) return finish(PEER63_NET);
    if (mode != PEER63_LAN) {
        int configured = server_address(PEER_CONFIG, &s.target);
        if (!configured) configured = server_address(PEER_DEFAULT, &s.target);
        if (configured < 0) return finish(PEER63_CONFIG);
        s.discover = !configured;
        if (s.discover && (!random_id(&s.probe) || !s.probe)) return finish(PEER63_NET);
    }
    int broadcast = mode == PEER63_LAN || s.discover;
    s.fd = open_udp(&local, broadcast);
    if (s.fd == BAD_SOCKET) return finish(PEER63_NET);
    s.state = PEER63_WAIT;
    s.started = now_ms();
    if (broadcast) local_network(s.started);
    s.last_search = s.started - 500;
    return peer63_poll();
}

static void metadata(Byte *p, unsigned epoch, unsigned key, unsigned base)
{
    put32(p + HEADER, epoch);
    put32(p + HEADER + 4, key);
    put32(p + HEADER + 8, base);
}

/* Keep resending the most recent committed samples while blocked. The
 * furthest legal lead is delay+1 frames, so the history always includes
 * the oldest frame that can still be missing at the other end. */
static void send_window(unsigned now)
{
    Byte p[MAX_SIZE];
    unsigned count = s.end - s.base;
    if (count > HISTORY) count = HISTORY;
    unsigned first = s.end - count;
    header(p, 'F', s.other);
    metadata(p, s.epoch, s.key, s.base);
    put32(p + META, first);
    for (unsigned i = 0; i < count; ++i)
        put32(p + SAMPLES + i*4, s.mine[(first+i) % SLOTS]);
    send_bytes(&s.peer, p, SAMPLES + count*4);
    if (s.pending) {
        header(p, 'S', s.other);
        metadata(p, s.epoch + 1, s.want, s.frame);
        send_bytes(&s.peer, p, META);
    }
    s.last_send = now;
}

static void pair_with(const Address *peer, uint64_t other, unsigned now)
{
    s.peer = *peer;
    s.other = other;
    if (s.mode == PEER63_LAN || s.mode == PEER63_AUTO) s.host = s.self < s.other;
    uint64_t mix = s.self ^ s.other;
    s.seed = (unsigned)(mix ^ (mix >> 32));
    if (!s.seed) s.seed = 1;
    s.state = PEER63_PUNCH;
    s.last_rx = now;
    s.last_send = now - 100;
}

static int from_server(const Address *addr, const Byte *p, int n, unsigned now)
{
    if (s.mode == PEER63_LAN || addr->sin_addr.s_addr != s.target.sin_addr.s_addr ||
        addr->sin_port != s.target.sin_port || get64(p + 20) != s.self) return 0;
    if (s.state == PEER63_READY ||
        p[5] != (s.legacy ? 0 : DIRECT_VERSION) ||
        p[6] != (s.legacy ? 0 : s.options)) return 1;
    uint64_t id = get64(p + 12);
    if (p[4] == 'C' && n == HEADER && id) {
        s.cookie = id; /* server challenge, echoed only to its configured address */
        s.last_search = now - 500;
    } else if (p[4] == 'B' && n == HEADER && !id) {
        finish(PEER63_BUSY);
    } else if (p[4] == 'E' && n == HEADER && !id && !s.legacy) {
        finish(PEER63_OPTIONS);
    } else if (p[4] == 'Q' && n == HEADER && id && (!s.other || s.other == id)) {
        finish(PEER63_LEFT);
    } else if (p[4] == 'M' && n == HEADER + 6 && s.state == PEER63_WAIT && id && id != s.self) {
        Address peer = address(0, 0);
        memcpy(&peer.sin_addr.s_addr, p + HEADER, 4);
        memcpy(&peer.sin_port, p + HEADER + 4, 2);
        if (unicast(&peer)) {
            s.can_relay = !s.legacy;
            pair_with(&peer, id, now);
        }
    }
    return 1;
}

/* The first data packet of epoch N also confirms barrier N in case the
 * final S packet was lost. A later retry carries this even during loading. */
static void receive_window(const Byte *p, int n)
{
    unsigned epoch = get32(p + HEADER);
    unsigned key = get32(p + HEADER + 4);
    unsigned base = get32(p + HEADER + 8);
    if (epoch == s.epoch + 1) {
        s.seen = 1;
        s.next_key = key;
        s.next_frame = base;
        return;
    }
    if (p[4] != 'F' || epoch != s.epoch || key != s.key || base != s.base) return;
    unsigned first = get32(p + META);
    unsigned count = (unsigned)(n - SAMPLES)/4;
    if (first < base || first > s.frame + HISTORY) return;
    for (unsigned i = 0; i < count; ++i) {
        unsigned at = first + i;
        if (at < s.frame || at - s.frame >= SLOTS) continue;
        unsigned slot = at % SLOTS;
        if (!s.valid[slot]) {
            s.theirs[slot] = get32(p + SAMPLES + 4*i);
            s.valid[slot] = 1;
        }
    }
}

static void receive_packet(const Address *a, const Byte *p, int n, unsigned now)
{
    if (s.discover) {
        /* No room, profile or session token on broadcast. Accept exactly
         * one reply from the current subnet, never an advertised redirect. */
        if (n != 16 || memcmp(p, "MB63HERE", 8) || get64(p+8) != s.probe ||
            !s.netmask || !unicast(a) || a->sin_port != s.target.sin_port) return;
        unsigned ip = net32(a->sin_addr.s_addr);
        if (((ip ^ s.local_ip) & s.netmask) || !local_subnet(ip, s.netmask)) return;
        s.target = *a;
        s.discover = 0;
        s.started = now;
        s.last_search = now - 500;
        return;
    }
    if (n < HEADER || n > MAX_SIZE || memcmp(p, "MB63", 4) || p[7] ||
        get32(p + 8) != s.room || !unicast(a)) return;
    uint64_t id = get64(p + 12), to = get64(p + 20);
    int verb = p[4];
    /* Relay traffic must be from the configured service and the already
     * matched sender. Never let a relayed packet create or rebind a pair. */
    int via = s.can_relay && id == s.other && to == s.self &&
              a->sin_addr.s_addr == s.target.sin_addr.s_addr &&
              a->sin_port == s.target.sin_port &&
              ((n == HEADER && (verb == 'P' || verb == 'R' || verb == 'Q')) ||
               (verb == 'S' && n == META) ||
               (verb == 'F' && n >= SAMPLES && (n - SAMPLES) % 4 == 0));
    if (!via && from_server(a, p, n, now)) return;
    if (!id || id == s.self) return;
    int compatible = p[5] == DIRECT_VERSION && p[6] == s.options;
    if (s.mode == PEER63_LAN && s.state == PEER63_WAIT && n == HEADER &&
        ((verb == 'L' && !to) || (verb == 'P' && to == s.self))) {
        /* Keep searching so an unrelated console with a different profile
         * cannot prevent two compatible players from finding one another. */
        if (!compatible) { s.incompatible = 1; return; }
        pair_with(a, id, now);
    }
    if (to != s.self || id != s.other) return;
    if (!via && a->sin_addr.s_addr != s.peer.sin_addr.s_addr) return;
    if (!via && a->sin_port != s.peer.sin_port) {
        /* Some routers remap the source port for traffic to a different
         * endpoint. Learn that port only in the verified handshake. */
        if (s.state != PEER63_PUNCH || s.mode == PEER63_LAN || verb != 'P' || n != HEADER) return;
        if (compatible) s.peer.sin_port = a->sin_port;
    }
    /* Also guard S/F: either can serve as a lost READY acknowledgement. */
    if (!compatible) {
        if ((n == HEADER && (verb == 'P' || verb == 'R' || verb == 'Q')) ||
            (n == META && verb == 'S') ||
            (verb == 'F' && n >= SAMPLES && (n - SAMPLES) % 4 == 0))
            finish(PEER63_OPTIONS);
        return;
    }
    if (verb == 'Q' && n == HEADER) { finish(PEER63_LEFT); return; }
    /* One-way NAT can leave only one side in PUNCH. The other side must
     * also answer relay probes after READY, including at the first barrier. */
    if (via) s.relayed = 1;
    if (verb == 'P' && n == HEADER) {
        signal_to(&s.peer, 'R', id);
        return;
    }
    if (!((verb == 'R' && n == HEADER) || (verb == 'S' && n == META) ||
          (verb == 'F' && n >= SAMPLES && (n - SAMPLES) % 4 == 0))) return;
    if (s.state == PEER63_PUNCH) {
        s.state = PEER63_READY;
        s.last_progress = now;
        signal_to(&s.peer, 'R', id);
    }
    s.last_rx = now;
    if (verb != 'R') receive_window(p, n);
}

int peer63_poll(void)
{
    if (s.state <= PEER63_IDLE) return s.state;
    if (options118() != s.options) return finish(PEER63_OPTIONS);
    unsigned now = now_ms();
    /* Always drain before timeout checks. A synchronous asset load can
     * leave packets queued for longer than the usual idle threshold. */
    for (int i = 0; i < 48; ++i) {
        Byte data[MAX_SIZE + 1];
        Address addr;
        SockLen size = sizeof addr;
        int n = udp_recv(s.fd, (char *)data, sizeof data, 0, (SockAddr *)&addr, &size);
        if (n < 0) break;
        if (size == sizeof addr) receive_packet(&addr, data, n, now);
        if (s.state < 0) return s.state;
    }
    if (s.state == PEER63_READY) {
        if (s.pending) {
            if (now - s.sync_start >= BARRIER_MS) return finish(PEER63_TIMEOUT);
        } else if (now - s.last_rx >= (s.grace ? BARRIER_MS : IDLE_MS)) {
            return finish(PEER63_TIMEOUT);
        }
        if (now - s.last_send >= (s.pending ? 50u : 250u)) send_window(now);
        return s.state;
    }
    if (s.mode != PEER63_LAN && !s.cookie && now - s.started >= SIGNAL_MS)
        return finish(PEER63_NET);
    if (now - s.started >= SEARCH_MS) return finish(PEER63_TIMEOUT);
    if (s.state == PEER63_PUNCH) {
        if (now - s.last_rx >= PUNCH_MS) return finish(PEER63_TIMEOUT);
        if (now - s.last_send >= 100) {
            if (s.can_relay && now - s.last_rx >= RELAY_MS) s.relayed = 1;
            signal_to(&s.peer, 'P', s.other);
            s.last_send = now;
        }
    }
    if (now - s.last_search >= 500) {
        if (s.state == PEER63_WAIT && (s.mode == PEER63_LAN || s.discover) &&
            now - s.last_info >= 2000) local_network(now);
        if (s.discover) {
            if (s.netmask) {
                Byte probe[16];
                memcpy(probe, "MB63FIND", 8);
                put64(probe+8, s.probe);
                send_bytes(&s.target, probe, sizeof probe);
            }
        } else if (s.mode != PEER63_LAN) {
            /* Only downgrade registration on an old, silent service. The
             * direct peer version and option checks are never downgraded. */
            if (!s.cookie && now - s.started >= LEGACY_MS) s.legacy = 1;
            signal_to(&s.target, s.mode == PEER63_AUTO ? 'A' : s.mode == PEER63_HOST ? 'H' : 'J', s.cookie);
        } else if (s.state == PEER63_WAIT) {
            signal_to(&s.target, 'L', 0);
#ifdef __vita__
            if (s.netmask) {
                Address limited = address(0xffffffffu, PORT);
                signal_to(&limited, 'L', 0);
            }
#endif
        }
        s.last_search = now;
    }
    return s.state;
}

int peer63_barrier(unsigned key)
{
    if (s.state != PEER63_READY) return s.state < 0 ? s.state : 0;
    unsigned now = now_ms();
    if (!s.pending) {
        s.pending = 1;
        s.sync_start = now;
        s.want = key;
        s.last_send = now - 50;
    } else if (s.want != key) return finish(PEER63_DESYNC);
    if (peer63_poll() < 0) return s.state;
    if (!s.seen) return 0;
    if (s.next_key != key || s.next_frame != s.frame) return finish(PEER63_DESYNC);
    ++s.epoch;
    s.key = key;
    s.base = s.end = s.frame;
    s.pending = s.seen = 0;
    s.grace = 1;
    s.last_progress = s.last_rx = now;
    memset(s.valid, 0, sizeof s.valid);
    memset(s.mine, 0, sizeof s.mine);
    send_window(now);
    return 1;
}

int peer63_step(unsigned local, unsigned *p1, unsigned *p2)
{
    int state = peer63_poll();
    if (state < 0) return state;
    if (state != PEER63_READY || s.pending) return 0;
    if (s.seen && s.next_frame <= s.frame) return finish(PEER63_DESYNC);
    unsigned now = now_ms();
    unsigned at = s.frame + s.delay;
    /* Fill the initial delay with neutral inputs. Never resample a frame
     * when its remote half hasn't arrived or a packet needs a retry. */
    if (s.end <= at) {
        s.last_progress = now;
        s.mine[at % SLOTS] = local;
        s.end = at + 1;
        send_window(now);
    } else if (now - s.last_send >= 12) {
        send_window(now);
    }
    unsigned slot = s.frame % SLOTS;
    if (!s.valid[slot]) {
        if (now - s.last_progress >= (s.grace ? BARRIER_MS : IDLE_MS)) return finish(PEER63_TIMEOUT);
        return 0;
    }
    *p1 = s.host ? s.mine[slot] : s.theirs[slot];
    *p2 = s.host ? s.theirs[slot] : s.mine[slot];
    s.valid[slot] = 0;
    ++s.frame;
    s.last_progress = now;
    s.grace = 0;
    return 1;
}
