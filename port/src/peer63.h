#ifndef MB_PEER63_H
#define MB_PEER63_H

/* One session per console. All calls live on the game thread. */
enum { PEER63_LAN, PEER63_HOST, PEER63_JOIN, PEER63_AUTO };
enum {
    PEER63_IDLE = 0, PEER63_WAIT = 1, PEER63_PUNCH = 2, PEER63_READY = 3,
    PEER63_CONFIG = -1, PEER63_NET = -2, PEER63_TIMEOUT = -3,
    PEER63_BUSY = -4, PEER63_LEFT = -5, PEER63_DESYNC = -6, PEER63_OPTIONS = -7
};

/* room is 000000..999999, ignored in LAN and AUTO. start and poll return state. */
int peer63_start(int mode, unsigned room);
int peer63_poll(void);
/* LAN may still find a compatible player after seeing other advertisements. */
int peer63_incompatible(void);
void peer63_stop(void);

/* Valid in READY. The host always controls P1. */
int peer63_host(void);
unsigned peer63_seed(void);
unsigned peer63_frame(void);

/* Call until 1 on both sides at each scene boundary. Same key, same tick.
 * A completed barrier discards buffered input, preserving the total frame. */
int peer63_barrier(unsigned key);

/* Call once per render tick. Returns 1 with both inputs in canonical order
 * when exactly one game tick can run, 0 to keep waiting, <0 on disconnect.
 * No extra poll needed. The first sample for a frame wins on retries. */
int peer63_step(unsigned local, unsigned *p1, unsigned *p2);

#endif

