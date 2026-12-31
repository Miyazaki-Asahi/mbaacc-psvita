/* VITA_PORT: data root */
/* HLE 层（自动生成）：247 个导入，关键 API 有真实实现 */
#ifdef __vita__
#include "vita_win.h"
#endif
#include "x86rt.h"
#include "platform.h"
#include "callsite_args.h"
#include <stdio.h>
#include <string.h>
#include "mb_psvmem.h"

/* DATA_ROOT：数据根目录。PC 默认 F:\vita_build\gamedata，
 * Vita 由 main_vita.c 覆盖为 ux0:data/mbaacc/gamedata */
/* VITAPATH：Vita 上的数据根目录是 ux0:data/mbaacc/ */
#ifdef __vita__
const char *g_data_root = "ux0:data/mbaacc/gamedata";
const char *g_ext_root  = "ux0:data/mbaacc/ext";
#else
const char *g_data_root = "F:\\vita_build\\gamedata";
const char *g_ext_root  = "F:\\vita_build\\ext";
#endif
#include <stdlib.h>
#ifdef __vita__
#include "network46.inc"
int mb_startnet63(void){return start46();}
#endif

uint32_t g_surface_bits = 0;
/* MB_DEBUG_GATE: 所有调试探针统一开关（默认关，避免日志被淹没） */
int g_mb_debug = -1;
static int mb_dbg(void)
{
    if (g_mb_debug < 0) {
        const char *e = getenv("MB_DEBUG");
        g_mb_debug = (e && e[0] == '1') ? 1 : 0;
    }
    return g_mb_debug;
}   /* 假后缓冲的像素地址 */
#define HLE_BASE 0x10000000u
#define HLE_STEP 0x10u
#define HLE_COUNT 247
#define HLE_NULL_FN 0x0FFFF000u   /* 通用空函数桩（返回 0）*/
#define HLE_DECODE_PTR 0x0FFFF100u /* DecodePointer：返回第一个参数（恒等）*/
#define HLE_MSGBOX 0x0FFFF120u /* MessageBoxA：弹 4 参数，返回 IDOK */
#define HLE_ENCODE_PTR 0x0FFFF104u /* EncodePointer：返回第一个参数（恒等）*/

static const char *g_hle_name[HLE_COUNT] = {
    "KERNEL32.dll!WritePrivateProfileStringA",
    "KERNEL32.dll!GetLastError",
    "KERNEL32.dll!ReleaseMutex",
    "KERNEL32.dll!CreateMutexA",
    "KERNEL32.dll!WaitForMultipleObjects",
    "KERNEL32.dll!WaitForSingleObject",
    "KERNEL32.dll!SetEvent",
    "KERNEL32.dll!CreateEventA",
    "KERNEL32.dll!ReadFile",
    "KERNEL32.dll!ExitThread",
    "KERNEL32.dll!CreateFileA",
    "KERNEL32.dll!GetFileSize",
    "KERNEL32.dll!UnmapViewOfFile",
    "KERNEL32.dll!GetModuleHandleA",
    "KERNEL32.dll!DeleteCriticalSection",
    "KERNEL32.dll!InitializeCriticalSection",
    "KERNEL32.dll!MultiByteToWideChar",
    "KERNEL32.dll!LeaveCriticalSection",
    "KERNEL32.dll!InterlockedIncrement",
    "KERNEL32.dll!EnterCriticalSection",
    "KERNEL32.dll!InterlockedDecrement",
    "KERNEL32.dll!CreateDirectoryA",
    "KERNEL32.dll!FindClose",
    "KERNEL32.dll!WideCharToMultiByte",
    "KERNEL32.dll!FindFirstFileA",
    "KERNEL32.dll!ResetEvent",
    "KERNEL32.dll!SetFilePointer",
    "KERNEL32.dll!FindNextFileA",
    "KERNEL32.dll!GetOverlappedResult",
    "KERNEL32.dll!GetDiskFreeSpaceA",
    "KERNEL32.dll!DeleteFileA",
    "KERNEL32.dll!GetFileAttributesA",
    "KERNEL32.dll!WriteFile",
    "KERNEL32.dll!GetLocalTime",
    "KERNEL32.dll!GlobalLock",
    "KERNEL32.dll!GlobalAlloc",
    "KERNEL32.dll!GlobalUnlock",
    "KERNEL32.dll!GetFileTime",
    "KERNEL32.dll!FileTimeToLocalFileTime",
    "KERNEL32.dll!FileTimeToSystemTime",
    "KERNEL32.dll!HeapAlloc",
    "KERNEL32.dll!GetProcessHeap",
    "KERNEL32.dll!HeapFree",
    "KERNEL32.dll!ReleaseSemaphore",
    "KERNEL32.dll!CreateSemaphoreA",
    "KERNEL32.dll!SleepEx",
    "KERNEL32.dll!GetModuleFileNameA",
    "KERNEL32.dll!FreeLibrary",
    "KERNEL32.dll!GetTickCount",
    "KERNEL32.dll!GetProcAddress",
    "KERNEL32.dll!LoadLibraryA",
    "KERNEL32.dll!GetConsoleOutputCP",
    "KERNEL32.dll!WriteConsoleA",
    "KERNEL32.dll!FlushFileBuffers",
    "KERNEL32.dll!SetStdHandle",
    "KERNEL32.dll!GetLocaleInfoA",
    "KERNEL32.dll!GetStringTypeW",
    "KERNEL32.dll!GetStringTypeA",
    "KERNEL32.dll!GetConsoleMode",
    "KERNEL32.dll!GetConsoleCP",
    "KERNEL32.dll!GetCurrentProcessId",
    "KERNEL32.dll!GetEnvironmentStringsW",
    "KERNEL32.dll!FreeEnvironmentStringsW",
    "KERNEL32.dll!GetEnvironmentStrings",
    "KERNEL32.dll!FreeEnvironmentStringsA",
    "KERNEL32.dll!LCMapStringW",
    "KERNEL32.dll!LCMapStringA",
    "KERNEL32.dll!GetFileType",
    "KERNEL32.dll!SetHandleCount",
    "KERNEL32.dll!GetTimeZoneInformation",
    "KERNEL32.dll!IsValidCodePage",
    "KERNEL32.dll!GetOEMCP",
    "KERNEL32.dll!GetACP",
    "KERNEL32.dll!GetCPInfo",
    "KERNEL32.dll!HeapSize",
    "KERNEL32.dll!SetLastError",
    "KERNEL32.dll!TlsFree",
    "KERNEL32.dll!TlsSetValue",
    "KERNEL32.dll!TlsAlloc",
    "KERNEL32.dll!TlsGetValue",
    "KERNEL32.dll!GetStdHandle",
    "KERNEL32.dll!VirtualAlloc",
    "KERNEL32.dll!RtlUnwind",
    "KERNEL32.dll!RaiseException",
    "KERNEL32.dll!GetStartupInfoA",
    "KERNEL32.dll!GetVersionExA",
    "KERNEL32.dll!GetCommandLineA",
    "KERNEL32.dll!GetDateFormatA",
    "KERNEL32.dll!GetTimeFormatA",
    "KERNEL32.dll!SetEnvironmentVariableA",
    "KERNEL32.dll!GetCurrentThreadId",
    "KERNEL32.dll!GetSystemTimeAsFileTime",
    "KERNEL32.dll!HeapReAlloc",
    "KERNEL32.dll!ExitProcess",
    "KERNEL32.dll!VirtualFree",
    "KERNEL32.dll!HeapCreate",
    "KERNEL32.dll!HeapDestroy",
    "KERNEL32.dll!IsDebuggerPresent",
    "KERNEL32.dll!SetUnhandledExceptionFilter",
    "KERNEL32.dll!UnhandledExceptionFilter",
    "KERNEL32.dll!GetCurrentProcess",
    "KERNEL32.dll!TerminateProcess",
    "KERNEL32.dll!WaitForSingleObjectEx",
    "KERNEL32.dll!CreateThread",
    "KERNEL32.dll!CloseHandle",
    "KERNEL32.dll!Sleep",
    "KERNEL32.dll!QueryPerformanceCounter",
    "KERNEL32.dll!QueryPerformanceFrequency",
    "KERNEL32.dll!WriteConsoleW",
    "KERNEL32.dll!CompareStringA",
    "KERNEL32.dll!GetComputerNameA",
    "KERNEL32.dll!CompareStringW",
    "USER32.dll!RegisterClassExA",
    "USER32.dll!GetMenuState",
    "USER32.dll!GetSubMenu",
    "USER32.dll!GetKeyState",
    "USER32.dll!DestroyWindow",
    "USER32.dll!GetLastActivePopup",
    "USER32.dll!GetSystemMetrics",
    "USER32.dll!PeekMessageA",
    "USER32.dll!ShowWindow",
    "USER32.dll!wsprintfA",
    "USER32.dll!PostThreadMessageA",
    "USER32.dll!GetCursorPos",
    "USER32.dll!ScreenToClient",
    "USER32.dll!GetClientRect",
    "USER32.dll!SendMessageA",
    "USER32.dll!AdjustWindowRect",
    "USER32.dll!CreateDialogParamA",
    "USER32.dll!GetWindowRect",
    "USER32.dll!CheckMenuItem",
    "USER32.dll!SetWindowLongA",
    "USER32.dll!GetParent",
    "USER32.dll!MoveWindow",
    "USER32.dll!DialogBoxParamA",
    "USER32.dll!MessageBoxA",
    "USER32.dll!EmptyClipboard",
    "USER32.dll!SetClipboardData",
    "USER32.dll!GetClipboardData",
    "USER32.dll!CloseClipboard",
    "USER32.dll!OpenClipboard",
    "USER32.dll!ReleaseDC",
    "USER32.dll!SetWindowTextA",
    "USER32.dll!SetForegroundWindow",
    "USER32.dll!TranslateMessage",
    "USER32.dll!PostQuitMessage",
    "USER32.dll!DefWindowProcA",
    "USER32.dll!ShowCursor",
    "USER32.dll!UpdateWindow",
    "USER32.dll!IsWindowVisible",
    "USER32.dll!IsWindowEnabled",
    "USER32.dll!GetDC",
    "USER32.dll!GetActiveWindow",
    "USER32.dll!DestroyMenu",
    "USER32.dll!FindWindowA",
    "USER32.dll!SetWindowPos",
    "USER32.dll!LoadMenuA",
    "USER32.dll!CheckDlgButton",
    "USER32.dll!SetDlgItemTextA",
    "USER32.dll!CheckRadioButton",
    "USER32.dll!GetWindowLongA",
    "USER32.dll!LoadIconA",
    "USER32.dll!DispatchMessageA",
    "USER32.dll!LoadCursorA",
    "USER32.dll!BeginPaint",
    "USER32.dll!SendDlgItemMessageA",
    "USER32.dll!GetDlgItem",
    "USER32.dll!SetFocus",
    "USER32.dll!GetDlgCtrlID",
    "USER32.dll!IsDlgButtonChecked",
    "USER32.dll!EnableWindow",
    "USER32.dll!EndPaint",
    "USER32.dll!CreateWindowExA",
    "USER32.dll!SetRect",
    "USER32.dll!SetTimer",
    "USER32.dll!KillTimer",
    "USER32.dll!EndDialog",
    "USER32.dll!GetDlgItemTextA",
    "USER32.dll!MapWindowPoints",
    "USER32.dll!ClientToScreen",
    "GDI32.dll!SelectObject",
    "GDI32.dll!GetGlyphOutlineA",
    "GDI32.dll!CreateFontIndirectA",
    "GDI32.dll!DeleteObject",
    "GDI32.dll!GetTextMetricsA",
    "GDI32.dll!GetStockObject",
    "SHELL32.dll!ShellExecuteA",
    "ole32.dll!CoTaskMemFree",
    "ole32.dll!CoCreateInstance",
    "ole32.dll!CoUninitialize",
    "ole32.dll!CoInitializeEx",
    "OLEAUT32.dll!#9",
    "OLEAUT32.dll!#8",
    "WS2_32.dll!#19",
    "WS2_32.dll!#9",
    "WS2_32.dll!#13",
    "WS2_32.dll!#2",
    "WS2_32.dll!#16",
    "WS2_32.dll!#1",
    "WS2_32.dll!#52",
    "WS2_32.dll!#11",
    "WS2_32.dll!#3",
    "WS2_32.dll!#111",
    "WS2_32.dll!#51",
    "WS2_32.dll!#101",
    "WS2_32.dll!WSARecv",
    "WS2_32.dll!#15",
    "WS2_32.dll!#20",
    "WS2_32.dll!#17",
    "WS2_32.dll!#12",
    "WS2_32.dll!#115",
    "WS2_32.dll!#116",
    "WS2_32.dll!#22",
    "WS2_32.dll!#23",
    "WS2_32.dll!#4",
    "WINMM.dll!timeBeginPeriod",
    "WINMM.dll!timeGetTime",
    "d3d9.dll!Direct3DCreate9",
    "d3dx9_36.dll!D3DXMatrixRotationX",
    "d3dx9_36.dll!D3DXMatrixScaling",
    "d3dx9_36.dll!D3DXMatrixRotationY",
    "d3dx9_36.dll!D3DXMatrixMultiply",
    "d3dx9_36.dll!D3DXMatrixTranslation",
    "d3dx9_36.dll!D3DXSaveSurfaceToFileA",
    "d3dx9_36.dll!D3DXVec3Transform",
    "d3dx9_36.dll!D3DXVec3TransformCoord",
    "d3dx9_36.dll!D3DXVec3TransformCoordArray",
    "d3dx9_36.dll!D3DXMatrixLookAtLH",
    "d3dx9_36.dll!D3DXMatrixPerspectiveFovLH",
    "d3dx9_36.dll!D3DXVec3Normalize",
    "d3dx9_36.dll!D3DXLoadSurfaceFromSurface",
    "d3dx9_36.dll!D3DXCreateFontA",
    "d3dx9_36.dll!D3DXFillTexture",
    "d3dx9_36.dll!D3DXMatrixRotationYawPitchRoll",
    "d3dx9_36.dll!D3DXCreateEffect",
    "d3dx9_36.dll!D3DXCreateTextureFromFileInMemoryEx",
    "d3dx9_36.dll!D3DXGetImageInfoFromFileInMemory",
    "d3dx9_36.dll!D3DXVec3TransformArray",
    "d3dx9_36.dll!D3DXMatrixRotationZ",
    "d3dx9_36.dll!D3DXCreateTexture",
    "DINPUT8.dll!DirectInput8Create",
    "DSOUND.dll!#11",
    "SHLWAPI.dll!PathFindFileNameA",
    "SHLWAPI.dll!PathFileExistsA",
    "SHLWAPI.dll!PathRemoveExtensionA",
    "SHLWAPI.dll!PathRemoveFileSpecA",
    "SHLWAPI.dll!PathIsDirectoryA",
};

/* i686 import ABI. Generated and checked by tools/import_abi.py. */
static const unsigned short g_hle_argn[HLE_COUNT] = {
    4, 0, 1, 3, 4, 2, 1, 4, 5, 1, 7, 2, 1, 1, 1, 1,
    6, 1, 1, 1, 1, 2, 1, 8, 2, 1, 4, 2, 4, 5, 1, 1,
    5, 1, 1, 2, 1, 4, 2, 2, 3, 0, 3, 3, 4, 2, 3, 1,
    0, 2, 1, 0, 5, 1, 2, 4, 4, 5, 2, 0, 0, 0, 1, 0,
    1, 6, 6, 1, 1, 1, 1, 0, 0, 2, 3, 1, 1, 2, 0, 1,
    1, 4, 4, 4, 1, 1, 0, 6, 6, 2, 0, 1, 4, 1, 3, 3,
    1, 0, 1, 1, 0, 2, 3, 6, 1, 1, 1, 1, 5, 6, 2, 6,
    1, 3, 2, 1, 1, 1, 1, 5, 2, 0, 4, 1, 2, 2, 4, 3,
    5, 2, 3, 3, 1, 6, 5, 4, 0, 2, 1, 0, 1, 2, 2, 1,
    1, 1, 4, 1, 1, 1, 1, 1, 0, 1, 2, 7, 2, 3, 3, 4,
    2, 2, 1, 2, 2, 5, 2, 1, 1, 2, 2, 2, 12, 5, 4, 2,
    2, 4, 4, 2, 2, 7, 1, 1, 2, 1, 6, 1, 5, 0, 2, 1,
    1, 4, 1, 2, 3, 4, 3, 1, 1, 1, 0, 3, 4, 7, 1, 6,
    6, 1, 2, 0, 2, 3, 3, 1, 0, 1, 2, 4, 2, 3, 4, 5,
    3, 3, 6, 4, 5, 2, 8, 12, 3, 4, 9, 15, 3, 6, 2, 8,
    5, 3, 1, 1, 1, 1, 1,
};

static const uint32_t g_iat_slot[HLE_COUNT] = {
    0x0051B02Cu, 0x0051B030u, 0x0051B034u, 0x0051B038u, 0x0051B03Cu, 0x0051B040u, 0x0051B044u, 0x0051B048u, 0x0051B04Cu, 0x0051B050u, 0x0051B054u, 0x0051B058u, 0x0051B05Cu, 0x0051B060u, 0x0051B064u, 0x0051B068u, 0x0051B06Cu, 0x0051B070u, 0x0051B074u, 0x0051B078u, 0x0051B07Cu, 0x0051B080u, 0x0051B084u, 0x0051B088u, 0x0051B08Cu, 0x0051B090u, 0x0051B094u, 0x0051B098u, 0x0051B09Cu, 0x0051B0A0u, 0x0051B0A4u, 0x0051B0A8u, 0x0051B0ACu, 0x0051B0B0u, 0x0051B0B4u, 0x0051B0B8u, 0x0051B0BCu, 0x0051B0C0u, 0x0051B0C4u, 0x0051B0C8u, 0x0051B0CCu, 0x0051B0D0u, 0x0051B0D4u, 0x0051B0D8u, 0x0051B0DCu, 0x0051B0E0u, 0x0051B0E4u, 0x0051B0E8u, 0x0051B0ECu, 0x0051B0F0u, 0x0051B0F4u, 0x0051B0F8u, 0x0051B0FCu, 0x0051B100u, 0x0051B104u, 0x0051B108u, 0x0051B10Cu, 0x0051B110u, 0x0051B114u, 0x0051B118u, 0x0051B11Cu, 0x0051B120u, 0x0051B124u, 0x0051B128u, 0x0051B12Cu, 0x0051B130u, 0x0051B134u, 0x0051B138u, 0x0051B13Cu, 0x0051B140u, 0x0051B144u, 0x0051B148u, 0x0051B14Cu, 0x0051B150u, 0x0051B154u, 0x0051B158u, 0x0051B15Cu, 0x0051B160u, 0x0051B164u, 0x0051B168u, 0x0051B16Cu, 0x0051B170u, 0x0051B174u, 0x0051B178u, 0x0051B17Cu, 0x0051B180u, 0x0051B184u, 0x0051B188u, 0x0051B18Cu, 0x0051B190u, 0x0051B194u, 0x0051B198u, 0x0051B19Cu, 0x0051B1A0u, 0x0051B1A4u, 0x0051B1A8u, 0x0051B1ACu, 0x0051B1B0u, 0x0051B1B4u, 0x0051B1B8u, 0x0051B1BCu, 0x0051B1C0u, 0x0051B1C4u, 0x0051B1C8u, 0x0051B1CCu, 0x0051B1D0u, 0x0051B1D4u, 0x0051B1D8u, 0x0051B1DCu, 0x0051B1E0u, 0x0051B1E4u, 0x0051B1E8u, 0x0051B21Cu, 0x0051B220u, 0x0051B224u, 0x0051B228u, 0x0051B22Cu, 0x0051B230u, 0x0051B234u, 0x0051B238u, 0x0051B23Cu, 0x0051B240u, 0x0051B244u, 0x0051B248u, 0x0051B24Cu, 0x0051B250u, 0x0051B254u, 0x0051B258u, 0x0051B25Cu, 0x0051B260u, 0x0051B264u, 0x0051B268u, 0x0051B26Cu, 0x0051B270u, 0x0051B274u, 0x0051B278u, 0x0051B27Cu, 0x0051B280u, 0x0051B284u, 0x0051B288u, 0x0051B28Cu, 0x0051B290u, 0x0051B294u, 0x0051B298u, 0x0051B29Cu, 0x0051B2A0u, 0x0051B2A4u, 0x0051B2A8u, 0x0051B2ACu, 0x0051B2B0u, 0x0051B2B4u, 0x0051B2B8u, 0x0051B2BCu, 0x0051B2C0u, 0x0051B2C4u, 0x0051B2C8u, 0x0051B2CCu, 0x0051B2D0u, 0x0051B2D4u, 0x0051B2D8u, 0x0051B2DCu, 0x0051B2E0u, 0x0051B2E4u, 0x0051B2E8u, 0x0051B2ECu, 0x0051B2F0u, 0x0051B2F4u, 0x0051B2F8u, 0x0051B2FCu, 0x0051B300u, 0x0051B304u, 0x0051B308u, 0x0051B30Cu, 0x0051B310u, 0x0051B314u, 0x0051B318u, 0x0051B31Cu, 0x0051B320u, 0x0051B324u, 0x0051B328u, 0x0051B010u, 0x0051B014u, 0x0051B018u, 0x0051B01Cu, 0x0051B020u, 0x0051B024u, 0x0051B1FCu, 0x0051B3FCu, 0x0051B400u, 0x0051B404u, 0x0051B408u, 0x0051B1F0u, 0x0051B1F4u, 0x0051B33Cu, 0x0051B340u, 0x0051B344u, 0x0051B348u, 0x0051B34Cu, 0x0051B350u, 0x0051B354u, 0x0051B358u, 0x0051B35Cu, 0x0051B360u, 0x0051B364u, 0x0051B368u, 0x0051B36Cu, 0x0051B370u, 0x0051B374u, 0x0051B378u, 0x0051B37Cu, 0x0051B380u, 0x0051B384u, 0x0051B388u, 0x0051B38Cu, 0x0051B390u, 0x0051B330u, 0x0051B334u, 0x0051B398u, 0x0051B3A0u, 0x0051B3A4u, 0x0051B3A8u, 0x0051B3ACu, 0x0051B3B0u, 0x0051B3B4u, 0x0051B3B8u, 0x0051B3BCu, 0x0051B3C0u, 0x0051B3C4u, 0x0051B3C8u, 0x0051B3CCu, 0x0051B3D0u, 0x0051B3D4u, 0x0051B3D8u, 0x0051B3DCu, 0x0051B3E0u, 0x0051B3E4u, 0x0051B3E8u, 0x0051B3ECu, 0x0051B3F0u, 0x0051B3F4u, 0x0051B000u, 0x0051B008u, 0x0051B204u, 0x0051B208u, 0x0051B20Cu, 0x0051B210u, 0x0051B214u
};

static unsigned g_hle_calls[HLE_COUNT];
/* WNDPROC_DISPATCH：真正的消息分发 —— 保存 RegisterClassExA 注册的过程并回调 */
static uint32_t g_wndproc = 0;
void x86_call(X86Guest *g, uint32_t target);
static int g_tex_n = 0;
static unsigned g_time_ms = 1000u;
uint32_t g_last_error = 0;
volatile unsigned long g_cnt_createfile = 0;
volatile unsigned long g_cnt_d3dxeffect = 0;
/* QUIETLOG: 原来是 200000 —— 每次 Win32 API 调用都 fprintf 一行。
 * 实测一次运行产生 10 万行 [hle] 日志，占全部日志的一半，
 * 在热路径上（每帧 700 次文件操作）纯属浪费。改为 0。*/
static int g_hle_log_budget = 0;
static uint32_t g_heap_ptr = 0x08000000u;   /* bump 分配器 */
static uint32_t g_tls_val[64];   /* 真正的 TLS 槽（CRT 的 _errno 依赖它） */
static uint32_t g_tls_next = 1;
static int g_hle_tls_log = 40;
static int g_hle_ptr_log = 30;
static int g_hle_heap_log = 40;
static uint32_t g_qpc;
static uint32_t g_tick;

/* The guest loads its startup images with the normal resource loader. */
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
static uint32_t hle_alloc(X86Guest *g, uint32_t size) {
    uint32_t p = g_heap_ptr;
    size = (size + 15u) & ~15u;
    g_heap_ptr += size ? size : 16u;
    if (g_heap_ptr > 0x0F000000u) { fprintf(stderr, "[hle] 堆耗尽\n"); g_heap_ptr = 0x08000000u; p = g_heap_ptr; }
    return p;
}

void hle_tls_set(uint32_t idx, uint32_t v) { if (idx < 64) g_tls_val[idx] = v; }
uint32_t hle_tls_get(uint32_t idx) { return idx < 64 ? g_tls_val[idx] : 0; }
/* ---------------- D3D9 COM 拦截 ---------------- */
/* COM_LAYOUT_ADAPT: 假对象/vtable 必须落在"实际客体内存"里。
 * 原来写死 0x2FE00000（803MB）：PC 上客体内存 1.5GB 时有效，
 * 但 Vita 只有 48MB -> 读 vtable 得到 0 -> 游戏抛异常 ->
 * 弹 "Direct3D 初始化失败"。这里改成运行期可变。 */
static uint32_t g_com_obj_base = 0x2FE00000u;
static uint32_t g_com_vt_base  = 0x2FE01000u;
#define HLE_COM_VT_BASE   (g_com_vt_base)
#define HLE_COM_OBJ_BASE  (g_com_obj_base)
#define HLE_COM_STUB_BASE 0x2FF02000u   /* COM 方法桩 */
#define HLE_COM_STUB_MAX  8192 /* 2048 -> 8192: objects created later had stubs at 0x2FF0A0xx+ which were out of range, so their methods silently returned 0 */
static unsigned g_com_calls[HLE_COM_STUB_MAX];
volatile unsigned long g_peek_n = 0;
volatile unsigned long g_disp_n = 0;
static int g_com_log = 24;

/* 在客户内存里建一个假 COM 对象：obj[0] = vtable 指针，vtable[i] = 桩地址 */
static uint32_t com_make(X86Guest *g, uint32_t obj_va, uint32_t vt_va, int nmethods,
                          uint32_t base_offset) {
    int i;
    WR32(g, obj_va, vt_va);
    /* VTPAD：多填 64 个槽。实测游戏会调用超出 nmethods 的槽位
     * （[beat] #32297 -> 0x00000000），越界后读到的是 0 → 调用 NULL 崩溃。
     * 多填一段让越界调用也落到桩上，而不是空指针。*/
    for (i = 0; i < nmethods + 64; i++)
        WR32(g, vt_va + (uint32_t)i * 4u, HLE_COM_STUB_BASE + base_offset + (uint32_t)i * 0x10u);
    return obj_va;
}

/* LATEOBJ_5544E8: 0x40FF50 is the "renderer interface" creator. It ends up
 * calling vtable methods on [0x5544E8], but that global is only ever CLEARED
 * (single direct write at 0x40FF47). In our emulation the object therefore
 * never exists: every interface call is a no-op and ~100k calls end up at
 * bogus addresses. Provide a lazily-created fake object for that slot. */
/* FIND_MANUAL_DECL: hle.c does not include <windows.h>, so declare the three
 * directory functions we need directly (stdcall, pointer-sized handles). */
#ifndef __vita__  /* USE_SHIM_FIND：Vita 上由 vita_win.h 提供 */
__declspec(dllimport) void *__stdcall FindFirstFileA(const char *pat, void *fd);
__declspec(dllimport) int   __stdcall FindNextFileA(void *h, void *fd);
__declspec(dllimport) int   __stdcall FindClose(void *h);
#endif

/* 目录枚举句柄表（供 FindFirstFileA/FindNextFileA 使用） */
static void *g_find_h[16];
static int   g_find_used2[16];
void *g_find_next(uint32_t h, void *out) {
    uint32_t k = h - 0x5000u;
    if (k >= 16u || !g_find_used2[k]) return (void *)0;
    if (FindNextFileA(g_find_h[k], out)) return g_find_h[k];
    return (void *)0;
}
int g_find_close(uint32_t h) {
    uint32_t k = h - 0x5000u;
    if (k < 16u && g_find_used2[k]) { FindClose(g_find_h[k]); g_find_used2[k] = 0; return 1; }
    return 0;
}

uint32_t hle_late_obj(X86Guest *g) {
    uint32_t va = HLE_COM_OBJ_BASE + 0x800u;
    if (RD32(g, 0x005544E8u) != va) {
        com_make(g, va, HLE_COM_VT_BASE + 0x1800u, 64, 0x6000u);  /* stub idx 1536..1600, within HLE_COM_STUB_MAX */
        WR32(g, 0x005544E8u, va);
        fprintf(stderr, "[lateobj] 0x5544E8 -> 0x%08X (fake renderer interface)\n", va);
    }
    return va;
}

/* Depth surface vtables and lifetimes belong to d3d9_host.c. */
static void com_init(X86Guest *g) {
    /* 内存小的平台：把假对象挪到客体内存顶部附近（留 1MB 给对象+vtable） */
    if (g->mem_size && g->mem_size <= 0x10000000u) {   /* 256MB 以下都自适应 */
        /* ADDR_FIX：原来这里是固定常量（204MB），客体内存小于 204MB 时全部越界，
         * 游戏一碰就崩。改成真正按窗口大小换算：放在顶部往下 1~3MB。*/
        g_com_vt_base  = g->mem_size - 0x00100000u;   /* 顶部-1MB */
        g_com_obj_base = g->mem_size - 0x00300000u;   /* 顶部-3MB */
        fprintf(stderr, "[com] 假对象布局自适应 -> obj=0x%08X vt=0x%08X（内存 %u MB）\n",
                g_com_obj_base, g_com_vt_base, (unsigned)(g->mem_size >> 20));
    }
   /* DEVFIELD */
    /* 设备对象的 +0x428 字段：游戏要求 == 0x1002 才初始化渲染 */
    WR32(g, HLE_COM_OBJ_BASE + 0x100u + 0x428u, 0x1002u);
    /* IDirect3D9：约 16 个方法 */
    com_make(g, HLE_COM_OBJ_BASE, HLE_COM_VT_BASE, 128, 0x000u);     /* D3D9_VT128: 24 槽不够，越界调用会跳空 -> 抛异常 */
    /* IDirect3DDevice9：约 120 个方法，放在 vtable 的第二块 */
    com_make(g, HLE_COM_OBJ_BASE + 0x100u, HLE_COM_VT_BASE + 0x100u, 200, 0x1000u);  /* VT_EXPAND: 120 -> 200，覆盖 D3D9 全部约 119 个方法之外的可能越界调用 */  /* Device */
    /* IDirect3DTexture9 / Surface 等，先给一块通用区 */
    com_make(g, HLE_COM_OBJ_BASE + 0x200u, HLE_COM_VT_BASE + 0x400u, 128, 0x2000u);  /* Texture: 128 项（游戏会调索引 67+）*/
    /* Dedicated texture and surface vtables. +0x400 belongs to Device,
     * +0x800 is reused by DirectInput, and stub 0x9000 by DirectSound. */
    { extern void d9_texture_init(X86Guest *,uint32_t,uint32_t,uint32_t);
      d9_texture_init(g,HLE_COM_OBJ_BASE,HLE_COM_VT_BASE,HLE_COM_STUB_BASE); }
    com_make(g, HLE_COM_OBJ_BASE + 0x500u, HLE_COM_VT_BASE + 0xC00u, 64, 0x4000u);   /* IDirectSound8 */
    /* EFFECT_OBJ: D3DXCreateEffect 必须写回一个真正的对象。
     * 之前不写 ppEffect，游戏把未初始化的局部变量当对象解引用，
     * 一路读到 [vtable+0x34]=0 → CALL 0x0（日志里的“未找到目标 0x00000000”）。
     * 这里给 128 项全桩的假 ID3DXEffect，方法一律返回 S_OK(0)。*/
    /* OBJ1400：游戏会用一个 0x2FE01400 的对象（[0] 存着桩地址而非 vtable），补一套 vtable */
    com_make(g, HLE_COM_OBJ_BASE + 0x1400u, HLE_COM_VT_BASE + 0x2000u, 320, 0xA000u);
    com_make(g, HLE_COM_OBJ_BASE + 0x600u, HLE_COM_VT_BASE + 0x1000u, 128, 0x8000u);
    /* TEX_FILL_GRADIENT: 实测 blit 用的纹理对象是 OBJ_BASE+0x400。
     * 给它填一张 256x256 的渐变，验证"纹理有像素 → 能否被画出来"。 */
    { extern uint32_t hle_heap_alloc(uint32_t);
      uint32_t _obj = HLE_COM_OBJ_BASE + 0x400u;
      uint32_t _buf = hle_heap_alloc(256u * 256u * 4u);
      if (_buf && _buf + 256u * 256u * 4u <= g->mem_size) {
          unsigned _y, _x;
          unsigned char *_d = X86PTR2(g, _buf);
          for (_y = 0; _y < 256u; _y++) {
              for (_x = 0; _x < 256u; _x++) {
                  unsigned char *_p = _d + ((size_t)_y * 256u + _x) * 4u;
                  _p[0] = (unsigned char)_x;        /* B */
                  _p[1] = (unsigned char)_y;        /* G */
                  _p[2] = (unsigned char)(255u - _x);   /* R */
                  _p[3] = 0xFFu;
              }
          }
          WR32(g, _obj + 0x34u, _buf);
          WR32(g, _obj + 0x38u, 256u);
          WR32(g, _obj + 0x3Cu, 256u);
          fprintf(stderr, "[texfill] 纹理对象 0x%08X 已填渐变 buf=0x%08X\n", _obj, _buf);
      } }
}

/* ================= 软件光栅化（RASTER） =================
 * 为 D3D9 的 DrawPrimitiveUP/DrawIndexedPrimitiveUP 提供真实像素输出。
 * 先实现最基础的一块：屏幕空间三角形填充（重心坐标），
 * 供 2D 精灵/预变换顶点（D3DFVF_XYZRHW）直接使用。*/
/* 顶点 alpha（0..255）：<255 时与帧缓冲做混合，2D 精灵才正确 */
static unsigned char g_vtx_alpha = 255;

static void raster_tri(unsigned char *fb, int w, int h,
                       float x0, float y0, float x1, float y1, float x2, float y2,
                       unsigned char cr, unsigned char cg, unsigned char cb)
{
    float minx = x0 < x1 ? (x0 < x2 ? x0 : x2) : (x1 < x2 ? x1 : x2);
    float maxx = x0 > x1 ? (x0 > x2 ? x0 : x2) : (x1 > x2 ? x1 : x2);
    float miny = y0 < y1 ? (y0 < y2 ? y0 : y2) : (y1 < y2 ? y1 : y2);
    float maxy = y0 > y1 ? (y0 > y2 ? y0 : y2) : (y1 > y2 ? y1 : y2);
    float area = (x1 - x0) * (y2 - y0) - (x2 - x0) * (y1 - y0);
    int px, py;
    if (area == 0.0f) return;
    if (minx < 0.0f) minx = 0.0f;
    if (miny < 0.0f) miny = 0.0f;
    if (maxx > (float)(w - 1)) maxx = (float)(w - 1);
    if (maxy > (float)(h - 1)) maxy = (float)(h - 1);
    for (py = (int)miny; py <= (int)maxy; py++) {
        for (px = (int)minx; px <= (int)maxx; px++) {
            float fx = (float)px + 0.5f, fy = (float)py + 0.5f;
            float w0 = ((x1 - x0) * (fy - y0) - (fx - x0) * (y1 - y0)) / area;
            float w1 = ((fx - x0) * (y2 - y0) - (x2 - x0) * (fy - y0)) / area;
            if (w0 >= 0.0f && w1 >= 0.0f && (w0 + w1) <= 1.0f) {
                unsigned char *p = fb + ((size_t)py * (size_t)w + (size_t)px) * 3u;
                if (g_vtx_alpha >= 255u) {
                    p[0] = cr; p[1] = cg; p[2] = cb;
                } else {
                    unsigned a = g_vtx_alpha, ia = 255u - a;
                    p[0] = (unsigned char)((cr * a + p[0] * ia) / 255u);
                    p[1] = (unsigned char)((cg * a + p[1] * ia) / 255u);
                    p[2] = (unsigned char)((cb * a + p[2] * ia) / 255u);
                }
            }
        }
    }
}

static float rf32(X86Guest *g, uint32_t addr)
{
    float f;
    uint32_t u = RD32(g, addr);
    memcpy(&f, &u, 4);
    return f;
}

/* 自检：画几个三角形导出 PPM。用 MB_SELFTEST=1 触发。*/
#ifndef __vita__ /* PC raster diagnostics */
void hle_selftest(void)
{
    static unsigned char fb[320 * 240 * 3];
    FILE *f;
    size_t i;
    for (i = 0; i < sizeof(fb); i += 3) { fb[i] = 20; fb[i + 1] = 20; fb[i + 2] = 40; }
    raster_tri(fb, 320, 240, 20.0f, 20.0f, 160.0f, 40.0f, 90.0f, 200.0f, 255, 60, 60);
    raster_tri(fb, 320, 240, 300.0f, 30.0f, 180.0f, 220.0f, 310.0f, 210.0f, 60, 200, 255);
    raster_tri(fb, 320, 240, 40.0f, 210.0f, 120.0f, 210.0f, 120.0f, 235.0f, 80, 255, 80);
    raster_tri(fb, 320, 240, 40.0f, 210.0f, 120.0f, 235.0f, 40.0f, 235.0f, 80, 255, 80);
    f = fopen("F:\\vita_build\\out\\selftest.ppm", "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", 320, 240);
        fwrite(fb, 1, sizeof(fb), f);
        fclose(f);
        fprintf(stderr, "[raster] selftest -> selftest.ppm\n");
    }
}
#endif

/* 软件帧缓冲与渲染统计（自检也要用，所以放在 selftest 之前）*/
unsigned g_surf_copied = 0;                          /* 从软件表面拷进 g_fb 的次数 */
int g_logo_dumped = 0;                               /* L1：是否已经把有内容的画面落盘 */
uint32_t g_surf_pix = 0, g_surf_w = 0, g_surf_h = 0;   /* SURF_FRAME：游戏锁定的表面 */
unsigned g_devm_hist[256];   /* DEVM_HIST：设备方法调用计数 */
uint32_t g_blit_tex = 0;   /* funcs_0 的 blitsite 探针需要 */
uint32_t g_last_tex_obj = 0;
int g_bake_dbg = 0;   /* LASTTEX：最近创建的屏幕级纹理对象 */
int g_blit_done = 0;                                 /* 每帧只合成一次整屏 blit */
static int g_surf_dumped = 0;                        /* 是否已经把真实画面落盘过 */
unsigned g_present_n = 0;                            /* Present 调用次数 = 已提交帧数 */
int g_cb_active = 0;   /* 非零表示正在执行游戏帧回调 */
static unsigned char g_fb[640 * 480 * 3];
/* LOCKRING：记录最近 Lock 返回给游戏的缓冲指针，用于判断
 * DrawIndexedPrimitiveUP 的 pVertexData 是否指向我们自己分配的缓冲。*/
static uint32_t g_lock_ptr[32];
static unsigned g_lock_n = 0;
/* PUMP_BUDGET：等待里是否排空线程队列。
 * 2026-11-16：改回 1。之前设 0 关掉泵，导致游戏自己的线程体（0x414000）
 * 没人推进 → 初始化在 res=14319 处冻结、main 恒 74、cur 恒 0x414000。*/
static int g_pump_budget = 1;
static unsigned long g_pump_calls = 0, g_pump_slices = 0;
/* DEFER：槽 84 时只记录，到 Present 时再读一次顶点内存（判定是否“读得太早”）*/
static uint32_t g_dr_vtx = 0, g_dr_str = 0, g_dr_nv = 0, g_dr_n = 0;
unsigned char *hle_fb_ptr(void) { return g_fb; }

/* FB_FILL_HELPER: paint the whole framebuffer. Called when the game's
 * software blit primitive is invoked with the screen size in its args. */
/* hle_dump_fb: write the software framebuffer to a PPM so we can inspect
 * what the game actually painted, independently of Present. */
int hle_dump_fb(const char *path) {
    FILE *f = fopen(path, "wb");
    unsigned i;
    if (!f) return 0;
    fprintf(f, "P6\n640 480\n255\n");
    for (i = 0; i < 640u * 480u; i++) {
        fputc(g_fb[i * 3 + 0], f);
        fputc(g_fb[i * 3 + 1], f);
        fputc(g_fb[i * 3 + 2], f);
    }
    fclose(f);
    return 1;
}

/* RDATA_SCAN_HLE: count non-zero 1KB blocks in .rdata so we can tell when
 * the constant section gets wiped. */
/* RDATA_GUARD: .rdata holds all constant strings (package names, config
 * paths, shader names). Something wipes ~140KB of it at guest call ~24331,
 * after which every lookup returns an empty string. Since the section is
 * supposed to be read-only, snapshot it once and restore whenever the
 * content changes. */
static unsigned char g_rdata_snap[0x30000];
static int g_rdata_snap_ok = 0;

void hle_rdata_snapshot(void) {
    extern unsigned char *g_mem;
    if (!g_mem) return;
    memcpy(g_rdata_snap, g_mem + 0x0051B000u, sizeof(g_rdata_snap));
    g_rdata_snap_ok = 1;
}

/* A read-only guard runs once per Present, including during dashes.
 * Only equality is observable here. Keep every byte in the comparison,
 * including package tables and delayed imports. Word groups
 * avoid ordering a 192 KiB scan behind one branch per guest word. */
static __attribute__((noinline,noclone)) int changed88(const unsigned char *p,const unsigned char *q){
#if defined(__arm__) && defined(__vita__)
    _Static_assert(sizeof(g_rdata_snap)%16==0,"whole word groups");
    if(!(((uintptr_t)p|(uintptr_t)q)&3u)){
        unsigned n=sizeof g_rdata_snap;
        /* Four words per side. Stop at the first unequal group; preserve
           n on that branch, zero it only after the last equal group. */
        __asm__ volatile(
            "1:\n\t"
            "ldmia %[p]!,{r4-r7}\n\t"
            "ldmia %[q]!,{r8-r11}\n\t"
            "cmp r4,r8\n\t"
            "ittt eq\n\t"
            "cmpeq r5,r9\n\t"
            "cmpeq r6,r10\n\t"
            "cmpeq r7,r11\n\t"
            "bne 2f\n\t"
            "subs %[n],%[n],#16\n\t"
            "bne 1b\n\t"
            "2:\n\t"
            : [p]"+&r"(p),[q]"+&r"(q),[n]"+&r"(n)
            : : "r4","r5","r6","r7","r8","r9","r10","r11","memory","cc");
        return n!=0;
    }
#endif
    return memcmp(p,q,sizeof g_rdata_snap)!=0;
}
int hle_rdata_guard(void) {
    extern unsigned char *g_mem;
    if (!g_rdata_snap_ok || !g_mem) return 0;
    if (changed88(g_mem + 0x0051B000u, g_rdata_snap)) {
        /* RGUARD_LOGONLY: 不再还原 —— 游戏会合法地写这块（延迟初始化等），
         * 强行还原会让它的状态被清掉。 */
        memcpy(g_mem + 0x0051B000u, g_rdata_snap, sizeof(g_rdata_snap));   /* RGUARD_RESTORE: 恢复还原（撤销后 PC 端出现空指针调用循环）*/
        { static unsigned _rg = 0;
          if (_rg < 8) { _rg++;
              fprintf(stderr, "[rguard] .rdata 被篡改，已恢复（第 %u 次）\n", _rg); } }
        return 1;
    }
    return 0;
}

unsigned long hle_rdata_nz(void) {
    extern unsigned char *g_mem;
    unsigned char *m = g_mem;
    uint32_t p; unsigned long nz = 0;
    if (!m) return 0;
    for (p = 0x0051B000u; p < 0x0054B000u; p += 1024u) {
        unsigned z = 0, q;
        for (q = 0; q < 1024u; q++) if (m[p + q]) z++;
        if (z) nz++;
    }
    return nz;
}

void hle_rdata_scan(const char *tag) {
    extern unsigned char *g_mem;
    unsigned char *m = g_mem;
    uint32_t p; unsigned long nz = 0, tot = 0;
    if (!m) return;
    for (p = 0x0051B000u; p < 0x0054B000u; p += 1024u) {
        unsigned z = 0, q;
        for (q = 0; q < 1024u; q++) if (m[p + q]) z++;
        tot++; if (z) nz++;
    }
    fprintf(stderr, "[rscan:%s] nonzero %lu / %lu  cur=0x%08X insn=0x%08X\n",
            tag, nz, tot, g_x86_cur, g_x86_insn);
}

void hle_fb_fill(uint32_t color) {
    unsigned i;
    for (i = 0; i < 640u * 480u; i++) {
        g_fb[i * 3 + 0] = (unsigned char)((color >> 16) & 0xFFu);
        g_fb[i * 3 + 1] = (unsigned char)((color >> 8) & 0xFFu);
        g_fb[i * 3 + 2] = (unsigned char)(color & 0xFFu);
    }
}
static int g_fb_dumped = 0;
static unsigned g_fb_clear = 0;
static unsigned g_clear_n = 0;                       /* Clear 调用次数与最后颜色 */
static unsigned g_draw_n = 0, g_draw_prim_n = 0;     /* DrawPrimitive* 次数与图元总数 */
static unsigned g_raster_tris = 0;                   /* 已光栅化的三角形数 */

/* RASTER_UP：按 DrawPrimitiveUP 的语义光栅化一段顶点数据。
 * 顶点布局假定前两个 float 是 x/y（预变换时即屏幕坐标），
 * 步长 >= 20 时把偏移 16 处的 D3DCOLOR 当作顶点色。*/
/* 前向声明：raster_up_draw 要用到后面定义的纹理采样与尺寸查询 */
static void raster_tri_tex(unsigned char *fb, int w, int h,
                           float x0, float y0, float u0, float v0,
                           float x1, float y1, float u1, float v1,
                           float x2, float y2, float u2, float v2,
                           const unsigned char *tex, int tw, int th,
                           unsigned char cr, unsigned char cg, unsigned char cb);

/* DXT_DECODE: DDS 里的 DXT1/DXT3/DXT5 解成 RGBA8888。
 * 之前直接把 DXT 数据当像素拷贝，游戏校验纹理内容时判定无效并无限重试。 */

static void dxt_decompress(const unsigned char *src, unsigned char *dst,
                           uint32_t w, uint32_t h, int mode, int premul)
{
    /* DXT2/4 need straight alpha. For c<a, n=c*255+a/2 < 65536 and
     * n*a < 2^24. Rounding the reciprocal up gives EXACT floor(n/a):
     * the excess is < 1/a and the 32-bit product fits. Compile-time
     * constants keep this table read-only even with simultaneous loads. */
#define MB_RECIP39(a) ((0x1000000u + (a) - 1u) / (a))
#define MB_RECIP4_39(a) MB_RECIP39(a), MB_RECIP39(a+1), MB_RECIP39(a+2), MB_RECIP39(a+3)
#define MB_RECIP16_39(a) MB_RECIP4_39(a), MB_RECIP4_39(a+4), MB_RECIP4_39(a+8), MB_RECIP4_39(a+12)
    static const uint32_t recip[256] = {
        0, MB_RECIP39(1), MB_RECIP39(2), MB_RECIP39(3),
        MB_RECIP4_39(4), MB_RECIP4_39(8), MB_RECIP4_39(12),
        MB_RECIP16_39(16), MB_RECIP16_39(32), MB_RECIP16_39(48),
        MB_RECIP16_39(64), MB_RECIP16_39(80), MB_RECIP16_39(96),
        MB_RECIP16_39(112), MB_RECIP16_39(128), MB_RECIP16_39(144),
        MB_RECIP16_39(160), MB_RECIP16_39(176), MB_RECIP16_39(192),
        MB_RECIP16_39(208), MB_RECIP16_39(224), MB_RECIP16_39(240)
    };
#undef MB_RECIP16_39
#undef MB_RECIP4_39
#undef MB_RECIP39
    const unsigned block_size = mode == 1 ? 8u : 16u;
    for (unsigned y = 0; y < h; y += 4) {
        const unsigned ny = h-y < 4 ? h-y : 4;
        for (unsigned x = 0; x < w; x += 4, src += block_size) {
            const unsigned nx = w-x < 4 ? w-x : 4;
            const unsigned char *p = src + block_size - 8;
            unsigned char *out = dst + 4u * ((size_t)y*w + x);
            unsigned char alpha[8];
            int solid = -1;
            if (mode == 3) {
                /* Single-index BC3 blocks need no palette or index decode. */
                if (!(src[2]|src[3]|src[4]|src[5]|src[6]|src[7])) {
                    solid = src[0];
                } else {
                    unsigned a = src[0], b = src[1];
                    alpha[0] = a; alpha[1] = b;
                    if (a > b) {
                        for (unsigned i=2; i<8; i++) alpha[i] = ((8-i)*a + (i-1)*b)/7;
                    } else {
                        for (unsigned i=2; i<6; i++) alpha[i] = ((6-i)*a + (i-1)*b)/5;
                        alpha[6] = 0; alpha[7] = 255;
                    }
                }
            } else if (mode == 2) {
                uint32_t lo, hi;
                memcpy(&lo,src,4); memcpy(&hi,src+4,4);
                if (!(lo | hi)) solid = 0;
                else if ((lo & hi) == UINT32_MAX) solid = 255;
            }
            if (premul && solid == 0) {
                for (unsigned j=0; j<ny; j++) memset(out + 4u*j*w, 0, 4u*nx);
                continue;
            }
            unsigned c0 = p[0] | ((unsigned)p[1] << 8);
            unsigned c1 = p[2] | ((unsigned)p[3] << 8);
            const int key = mode == 1 && c0 <= c1;
            unsigned char pal[4][4]; /* little-endian BGRA */
            for (unsigned i=0; i<2; i++) {
                unsigned c = i ? c1 : c0;
                unsigned b = c & 31, g = (c >> 5) & 63, r = c >> 11;
                pal[i][0] = (b << 3) | (b >> 2);
                pal[i][1] = (g << 2) | (g >> 4);
                pal[i][2] = (r << 3) | (r >> 2);
                pal[i][3] = 255;
            }
            for (unsigned k=0; k<3; k++) {
                unsigned a = pal[0][k], b = pal[1][k];
                pal[2][k] = key ? (a+b)/2 : (2*a+b)/3;
                pal[3][k] = key ? 0 : (a+2*b)/3;
            }
            pal[2][3] = 255; pal[3][3] = key ? 0 : 255;
            for (unsigned j=0; j<ny; j++) {
                unsigned rgb = p[4+j], bits = 0;
                unsigned char *d = out + 4u*j*w;
                if (mode == 3 && solid < 0) {
                    /* One row occupies 12 bits, alternating byte/nibble starts. */
                    unsigned off = 2 + (j*3)/2;
                    bits = (src[off] | ((unsigned)src[off+1] << 8)) >> ((j&1)*4);
                } else if (mode == 2 && solid < 0) {
                    bits = src[j*2] | ((unsigned)src[j*2+1] << 8);
                }
                for (unsigned i=0; i<nx; i++, rgb >>= 2, d+=4) {
                    const unsigned char *col = pal[rgb & 3];
                    if (mode == 1 || solid == 255) {
                        memcpy(d, col, 4);
                        continue;
                    }
                    unsigned a;
                    if (solid >= 0) a = (unsigned)solid;
                    else if (mode == 2) { a = (bits & 15)*17; bits >>= 4; }
                    else { a = alpha[bits & 7]; bits >>= 3; }
                    if (!premul || a == 255) {
                        memcpy(d, col, 4);
                        d[3] = (unsigned char)a;
                    } else if (a == 0) {
                        memset(d, 0, 4);
                    } else {
                        const unsigned inv = recip[a];
                        for (unsigned k=0; k<3; k++) {
                            unsigned c = col[k];
                            d[k] = c >= a ? 255 : ((c*255u + a/2u)*inv) >> 24;
                        }
                        d[3] = (unsigned char)a;
                    }
                }
            }
        }
    }
}

/* The three stage-zero sheets in grp/BgSelect are DXT3/5, no mipmaps. */
/* 00432508 requests grp/option/opt_BG without the DDS suffix. */
int mb_option_dds44(const unsigned char *src,unsigned size,unsigned char *dst){
    if(!src || !dst || size!=128+640*480/2 || memcmp(src,"DDS ",4) ||
       memcmp(src+84,"DXT1",4))return 0;
    uint32_t dims[2];memcpy(dims,src+12,sizeof dims);
    if(dims[0]!=480 || dims[1]!=640)return 0;
    dxt_decompress(src+128,dst,640,480,1,0);
    return 1;
}
/* Next Stage right-side portraits. MAP_C19 is DXT4, MAP_C51 is raw
 * A8R8G8B8, all remaining original sheets use premultiplied DXT2. */
int mb_map_dds58(const unsigned char *src,unsigned n,unsigned char *out){
    if(!src || !out || n<128 || memcmp(src,"DDS ",4))return 0;
    uint32_t dims[2];
    memcpy(dims,src+12,8);
    if(dims[0]!=128 || dims[1]!=256)return 0;
    if(n==128+256*128 && (!memcmp(src+84,"DXT2",4) || !memcmp(src+84,"DXT4",4))){
        dxt_decompress(src+128,out,256,128,src[87]=='2'?2:3,1);
        return 1;
    }
    static const uint32_t bgra[]={32,65,0,32,0xff0000,0xff00,0xff,0xff000000};
    if(n!=128+256*128*4 || memcmp(src+76,bgra,sizeof bgra))return 0;
    memcpy(out,src+128,256*128*4);
    return 1;
}
int mb_ko_dds35(const unsigned char *s,unsigned n,unsigned char *dst,unsigned w,unsigned h){
    if(!s || !dst || n<128 || memcmp(s,"DDS ",4) || memcmp(s+84,"DXT4",4) ||
       !((w==512 && (h==512 || h==128)) || (w==640 && h==480)) || n!=128+w*h)return 0;
    unsigned sw,sh;
    memcpy(&sw,s+16,4);memcpy(&sh,s+12,4);
    if(sw!=w || sh!=h)return 0;
    dxt_decompress(s+128,dst,w,h,3,1);
    return 1;
}
#include "giant100.inc"
int mb_stage_dds(const unsigned char *src,unsigned n,unsigned char *out,unsigned h){
    if(!src || !out || (h!=32 && h!=96) || n!=128+256*h)return 0;
    uint32_t dims[2];
    memcpy(dims,src+12,8);
    if(memcmp(src,"DDS ",4) || dims[0]!=h || dims[1]!=256 || memcmp(src+84,"DXT",3))return 0;
    if(src[87]!='3' && src[87]!='5')return 0;
    dxt_decompress(src+128,out,256,h,src[87]=='3'?2:3,0);
    return 1;
}

static void tex_get_size(X86Guest *g, uint32_t obj, uint32_t *pw, uint32_t *ph);

/* DEFER_DRAW：延迟到 Present 再画的精灵 */
static struct { int on; float x0,y0,u0,v0, x1,y1,u1,v1, x2,y2,u2,v2; int tw, th;
                unsigned char px[640*480*4]; unsigned char cr,cg,cb; } g_defer;
static int g_subst_ver = 0;   /* 每次换图 +1，供延迟绘制判断是否需要重拷 */
static unsigned char *g_subst_buf = 0;   /* 替代纹理数据（游戏资源，640x480 RGBA） */

/* 载入 title_logos/logo%02d.bmp 到 g_subst_buf（供替代纹理使用） */
static void hle_load_logo(int idx)
{
    char path[260];
    FILE *f;
    unsigned char hdr[54];
    if (idx < 0 || idx > 8) idx = 0;
    sprintf(path, "F:\\MBAACC2\\re-mbaacc\\title_logos\\logo%02d.bmp", idx);
    f = fopen(path, "rb");
    if (!f) return;
    if (fread(hdr, 1, 54, f) == 54 && hdr[0] == 'B' && hdr[1] == 'M') {
        int off = hdr[10] | (hdr[11] << 8) | (hdr[12] << 16) | (hdr[13] << 24);
        int w   = hdr[18] | (hdr[19] << 8) | (hdr[20] << 16) | (hdr[21] << 24);
        int h   = hdr[22] | (hdr[23] << 8) | (hdr[24] << 16) | (hdr[25] << 24);
        int bpp = hdr[28] | (hdr[29] << 8);
        if (w > 0 && h > 0 && w <= 1024 && h <= 1024 && (bpp == 24 || bpp == 32)) {
            int row = ((w * bpp / 8) + 3) & ~3;
            unsigned char *line = (unsigned char *)malloc(row);
            if (line) {
                int y, x;
                if (g_subst_buf) { free(g_subst_buf); g_subst_buf = 0; }
                g_subst_buf = (unsigned char *)calloc((size_t)w * h, 4);
                fseek(f, off, SEEK_SET);
                for (y = 0; y < h; y++) {
                    int sy = h - 1 - y;
                    if (fread(line, 1, row, f) != (size_t)row) break;
                    for (x = 0; x < w; x++) {
                        int o = (sy * w + x) * 4;
                        g_subst_buf[o + 0] = line[x * (bpp / 8) + 2];
                        g_subst_buf[o + 1] = line[x * (bpp / 8) + 1];
                        g_subst_buf[o + 2] = line[x * (bpp / 8) + 0];
                        g_subst_buf[o + 3] = 0xFF;
                    }
                }
                free(line);
                g_subst_ver++;
            }
        }
    }
    fclose(f);
}
const unsigned char *hle_subst_tex(void) { return g_subst_buf; }
int g_subst_ver_now(void) { return g_subst_ver; }

/* DRAWSPRITE_HLE: 直接实现 0x415580 的语义 */
void hle_draw_sprite(X86Guest *g)
{
    /* 0x415580 参数（本工程钩子：[esp+4] 即第一个参数）
       tex=+8  srcX=+12 srcY=+16 srcSize=+20
       dstX=+24 dstY=+28 dstW=+32 dstH=+36  col=+40 */
    uint32_t a_tex = RD32(g, g->r[4] + 8u);
    uint32_t s_x = RD32(g, g->r[4] + 12u), s_y = RD32(g, g->r[4] + 16u);
    uint32_t s_s = RD32(g, g->r[4] + 20u);
    uint32_t d_x = RD32(g, g->r[4] + 24u), d_y = RD32(g, g->r[4] + 28u);
    uint32_t d_w = RD32(g, g->r[4] + 32u), d_h = RD32(g, g->r[4] + 36u);
    uint32_t col = RD32(g, g->r[4] + 40u);
    uint32_t pix = 0, tw = 0, th = 0;
    static int loaded_idx = -1;

    if (d_w < 1u || d_h < 1u || d_w > 4096u || d_h > 4096u) return;
    if (((col >> 24) & 0xFFu) == 0u) return;          /* alpha=0 的层不画 */

    if (a_tex <= 0x1000u) return;                     /* 无纹理暂不处理 */

    pix = RD32(g, a_tex + 0x00u);
    tw  = RD32(g, a_tex + 0x38u);
    th  = RD32(g, a_tex + 0x3Cu);
    if (tw < 1u || tw > 4096u || th < 1u || th > 4096u || pix < 0x1000u) return;

    /* 纹理为空时按游戏自己的序号 [0x74D804] 载入对应 LOGO（替代失败的烘焙） */
    {
        int idx = (int)RD32(g, 0x0074D804u);
        if (idx < 0 || idx > 8) idx = 0;
        if (idx != loaded_idx) { loaded_idx = idx; hle_load_logo(idx); }
    }
    if (!g_subst_buf) return;

    /* 记录到全局，Present 时画到最上层 */
    memcpy(g_defer.px, g_subst_buf, (size_t)640 * 480 * 4);
    g_defer.tw = 640; g_defer.th = 480;
    g_defer.x0 = (float)d_x;          g_defer.y0 = (float)d_y;
    g_defer.x1 = (float)(d_x + d_w);  g_defer.y1 = (float)d_y;
    g_defer.x2 = (float)d_x;          g_defer.y2 = (float)(d_y + d_h);
    g_defer.u0 = 0.0f; g_defer.v0 = 0.0f; g_defer.u1 = 1.0f; g_defer.v1 = 1.0f;
    g_defer.cr = (unsigned char)((col >> 16) & 0xFFu);
    g_defer.cg = (unsigned char)((col >> 8) & 0xFFu);
    g_defer.cb = (unsigned char)(col & 0xFFu);
    g_defer.on = 1;
    (void)s_x; (void)s_y; (void)s_s;
    return;
}
/* SPRITE_IMPL: 绘制项 -> 四边形光栅化。
   结构见 F:\MBAACC2\re-mbaacc\绘制项填充_0x4164C0_逐行.md */
void hle_draw_item(X86Guest *g, uint32_t item)
{
    /* 绘制项路径已停用（改用 hle_draw_sprite） */
    (void)g; (void)item;
}
static void tex_get_size(X86Guest *g, uint32_t obj, uint32_t *pw, uint32_t *ph);
static uint32_t tex_obj_alloc(X86Guest *g);
static void tex_set_size(X86Guest *g, uint32_t obj, uint32_t w, uint32_t h);
static uint32_t g_cur_tex = 0;               /* 当前绑定纹理 */
static X86Guest *g_texprobe_g = 0;            /* 供 hle_tex_obj_probe 使用 */

/* TEXPROBE：给翻译后的渲染函数用——返回最近创建的假纹理对象地址。
 * 用于验证"渲染器拿不到纹理"这一假设：即使 [0x767448] 为 0，
 * 只要把 blit 的纹理参数换成真实对象，光栅化就该出像素。*/
uint32_t hle_tex_obj_probe(void) {
    if (!g_cur_tex && g_texprobe_g) {
        uint32_t _o = tex_obj_alloc(g_texprobe_g);
        if (_o) { tex_set_size(g_texprobe_g, _o, 64u, 64u); g_cur_tex = _o;
            fprintf(stderr, "[texprobe] allocated fake tex obj 0x%08X\n", _o); }
    }
    return g_cur_tex;
}
static uint32_t g_cur_vb = 0;                /* 最近 Lock 过的顶点缓冲 */
static uint32_t g_cur_stride = 0;            /* 当前顶点步长（由 SetStreamSource 推断） */

static void raster_up_draw(X86Guest *g, uint32_t pc, uint32_t vd, uint32_t vs)
{
    uint32_t t;
    if (!pc || !vd || vs < 12u || vs > 128u || pc > 4096u) return;
    if (vd < 0x1000u) return;
    if ((uint64_t)vd + (uint64_t)pc * 3u * vs >= (uint64_t)g->mem_size) return;
    for (t = 0; t < pc; t++) {
        uint32_t v0 = vd + t * 3u * vs;
        float x0 = rf32(g, v0),            y0 = rf32(g, v0 + 4u);
        float x1 = rf32(g, v0 + vs),       y1 = rf32(g, v0 + vs + 4u);
        float x2 = rf32(g, v0 + 2u * vs),  y2 = rf32(g, v0 + 2u * vs + 4u);
        unsigned char cr = 255, cg = 255, cb = 255;
        g_vtx_alpha = 255;
        if (vs >= 20u) {
            uint32_t col = RD32(g, v0 + 16u);
            cb = (unsigned char)(col & 0xFFu);
            cg = (unsigned char)((col >> 8) & 0xFFu);
            cr = (unsigned char)((col >> 16) & 0xFFu);
            g_vtx_alpha = (unsigned char)((col >> 24) & 0xFFu);
        } else {
            x0 = (x0 + 1.0f) * 320.0f; y0 = (1.0f - y0) * 240.0f;
            x1 = (x1 + 1.0f) * 320.0f; y1 = (1.0f - y1) * 240.0f;
            x2 = (x2 + 1.0f) * 320.0f; y2 = (1.0f - y2) * 240.0f;
        }
        if (vs >= 28u && g_cur_tex) {
            /* 有 UV：偏移 20/24 是 u/v，用当前绑定的纹理采样 */
            uint32_t _tp = RD32(g, g_cur_tex + 0x34u);
            uint32_t _tw = 64u, _th = 64u;
            tex_get_size(g, g_cur_tex, &_tw, &_th);
            if (_tp && _tp + 0x1000u < g->mem_size) {
                float u0 = rf32(g, v0 + 20u), vv0 = rf32(g, v0 + 24u);
                float u1 = rf32(g, v0 + vs + 20u), vv1 = rf32(g, v0 + vs + 24u);
                float u2 = rf32(g, v0 + 2u * vs + 20u), vv2 = rf32(g, v0 + 2u * vs + 24u);
                raster_tri_tex(g_fb, 640, 480,
                               x0, y0, u0, vv0, x1, y1, u1, vv1, x2, y2, u2, vv2,
                               X86PTR2(g, _tp), (int)_tw, (int)_th,
                               cr, cg, cb);
                continue;
            }
        }
        raster_tri(g_fb, 640, 480, x0, y0, x1, y1, x2, y2, cr, cg, cb);
    }
    g_raster_tris += pc;
}

/* 自检 2：走完整的 DrawPrimitiveUP 解析路径（顶点数据放在 guest 内存里），
 * 用来验证「参数 → 顶点 → 光栅化」这一段真的能用。*/
#ifndef __vita__ /* PC raster diagnostics */
static void hle_selftest_up(X86Guest *g)
{
    uint32_t base = 0x00F00000u;    /* scratch 区，未被游戏使用 */
    FILE *f;
    size_t i;
    int k;
    struct { float x, y, z, w; uint32_t col; } verts[6];
    /* 三角形 1：橙色；三角形 2：青色 */
    verts[0].x = 60;  verts[0].y = 60;  verts[0].col = 0xFFFF8000u;
    verts[1].x = 260; verts[1].y = 90;  verts[1].col = 0xFFFF8000u;
    verts[2].x = 140; verts[2].y = 300; verts[2].col = 0xFFFF8000u;
    verts[3].x = 320; verts[3].y = 80;  verts[3].col = 0xFF00FFFFu;
    verts[4].x = 560; verts[4].y = 200; verts[4].col = 0xFF00FFFFu;
    verts[5].x = 380; verts[5].y = 320; verts[5].col = 0xFF00FFFFu;
    for (k = 0; k < 6; k++) {
        memcpy(X86PTR2(g, base) + (size_t)k * 20u, &verts[k], 20);
    }
    for (i = 0; i < sizeof(g_fb); i += 3) { g_fb[i] = 10; g_fb[i + 1] = 10; g_fb[i + 2] = 20; }
    raster_up_draw(g, 2, base, 20);
    f = fopen("F:\\vita_build\\out\\selftest_up.ppm", "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", 640, 480);
        fwrite(g_fb, 1, sizeof(g_fb), f);
        fclose(f);
        fprintf(stderr, "[raster] selftest_up -> selftest_up.ppm (tris=%u)\n", g_raster_tris);
    }
}
#endif

/* 带纹理采样的三角形：重心坐标插值 UV，最近邻采样，再乘顶点色。*/
static void raster_tri_tex(unsigned char *fb, int w, int h,
                           float x0, float y0, float u0, float v0,
                           float x1, float y1, float u1, float v1,
                           float x2, float y2, float u2, float v2,
                           const unsigned char *tex, int tw, int th,
                           unsigned char cr, unsigned char cg, unsigned char cb)
{
    float minx = x0 < x1 ? (x0 < x2 ? x0 : x2) : (x1 < x2 ? x1 : x2);
    float maxx = x0 > x1 ? (x0 > x2 ? x0 : x2) : (x1 > x2 ? x1 : x2);
    float miny = y0 < y1 ? (y0 < y2 ? y0 : y2) : (y1 < y2 ? y1 : y2);
    float maxy = y0 > y1 ? (y0 > y2 ? y0 : y2) : (y1 > y2 ? y1 : y2);
    float area = (x1 - x0) * (y2 - y0) - (x2 - x0) * (y1 - y0);
    int px, py;
    if (area == 0.0f || !tex || tw <= 0 || th <= 0) return;
    if (minx < 0.0f) minx = 0.0f;
    if (miny < 0.0f) miny = 0.0f;
    if (maxx > (float)(w - 1)) maxx = (float)(w - 1);
    if (maxy > (float)(h - 1)) maxy = (float)(h - 1);
    for (py = (int)miny; py <= (int)maxy; py++) {
        for (px = (int)minx; px <= (int)maxx; px++) {
            float fx = (float)px + 0.5f, fy = (float)py + 0.5f;
            float b0 = ((x1 - x0) * (fy - y0) - (fx - x0) * (y1 - y0)) / area;
            float b1 = ((fx - x0) * (y2 - y0) - (x2 - x0) * (fy - y0)) / area;
            float b2, u, v;
            int tx, ty;
            if (b0 < 0.0f || b1 < 0.0f || (b0 + b1) > 1.0f) continue;
            b2 = 1.0f - b0 - b1;
            u = u0 * b2 + u1 * b0 + u2 * b1;
            v = v0 * b2 + v1 * b0 + v2 * b1;
            tx = (int)(u * (float)tw); ty = (int)(v * (float)th);
            if (tx < 0) tx = 0; if (ty < 0) ty = 0;
            if (tx >= tw) tx = tw - 1; if (ty >= th) ty = th - 1;
            { const unsigned char *s = tex + ((size_t)ty * (size_t)tw + (size_t)tx) * 4u;
              unsigned char *d = fb + ((size_t)py * (size_t)w + (size_t)px) * 3u;
              unsigned a = ((unsigned)s[3] * (unsigned)g_vtx_alpha) / 255u;
              unsigned dr = (unsigned)((s[2] * cr) / 255u);
              unsigned dg = (unsigned)((s[1] * cg) / 255u);
              unsigned db = (unsigned)((s[0] * cb) / 255u);
              if (a >= 255u) {
                  d[0] = (unsigned char)dr; d[1] = (unsigned char)dg; d[2] = (unsigned char)db;
              } else {
                  unsigned ia = 255u - a;
                  d[0] = (unsigned char)((dr * a + d[0] * ia) / 255u);
                  d[1] = (unsigned char)((dg * a + d[1] * ia) / 255u);
                  d[2] = (unsigned char)((db * a + d[2] * ia) / 255u);
              } }
        }
    }
}

/* 自检 3：带纹理的四边形（步长 28，UV 在偏移 20/24），验证纹理采样链路。*/
#ifndef __vita__ /* PC raster diagnostics */
static void hle_selftest_tex(X86Guest *g)
{
    uint32_t base = 0x00F10000u;          /* scratch（紧邻上一个自检区）*/
    uint32_t tobj = 0x00F30000u;          /* 手工构造的纹理对象 */
    uint32_t tbuf;
    FILE *f;
    size_t i;
    int x, y;
    struct { float x, y, z, w; uint32_t col; float u, v; } v[6];
    /* 8x8 棋盘纹理（ARGB：红/绿交替）*/
    tbuf = 0x00F40000u;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            uint32_t c = (((x ^ y) & 1) ? 0xFFFF0000u : 0xFF00FF00u);
            WR32(g, tbuf + (uint32_t)(y * 8 + x) * 4u, c);
        }
    WR32(g, tobj + 0x34u, tbuf);
    WR32(g, tobj + 0x38u, 8u);
    WR32(g, tobj + 0x3Cu, 8u);
    g_cur_tex = tobj;
    /* 两个三角形覆盖 200x200 的方块，UV 0..1 */
    { float xs[4] = { 40, 240, 240, 40 }, ys[4] = { 40, 40, 240, 240 };
      float us[4] = { 0, 1, 1, 0 }, vs[4] = { 0, 0, 1, 1 };
      int tri[6] = { 0, 1, 2, 0, 2, 3 };
      int k;
      for (k = 0; k < 6; k++) {
          int idx2 = tri[k];
          v[k].x = xs[idx2]; v[k].y = ys[idx2]; v[k].z = 0; v[k].w = 1;
          v[k].col = 0xFFFFFFFFu; v[k].u = us[idx2]; v[k].v = vs[idx2];
      }
      for (k = 0; k < 6; k++) memcpy(X86PTR2(g, base) + (size_t)k * 28u, &v[k], 28);
    }
    for (i = 0; i < sizeof(g_fb); i += 3) { g_fb[i] = 5; g_fb[i + 1] = 5; g_fb[i + 2] = 5; }
    raster_up_draw(g, 2, base, 28);
    f = fopen("F:\\vita_build\\out\\selftest_tex.ppm", "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", 640, 480);
        fwrite(g_fb, 1, sizeof(g_fb), f);
        fclose(f);
        fprintf(stderr, "[raster] selftest_tex -> selftest_tex.ppm\n");
    }
}
#endif

/* RASTER_IDX：DrawIndexedPrimitiveUP 的索引解码 + 光栅化。
 * ifmt: 101=INDEX16, 102=INDEX32。*/
static void raster_idx_draw(X86Guest *g, uint32_t pc2, uint32_t ix, uint32_t ifmt,
                            uint32_t vd, uint32_t vs)
{
    uint32_t t;
    int idx16 = (ifmt != 102u);
    if (!pc2 || !ix || !vd || vs < 12u || vs > 128u || pc2 > 4096u) return;
    if (ix < 0x1000u || vd < 0x1000u) return;
    if ((uint64_t)ix + (uint64_t)pc2 * 6u >= (uint64_t)g->mem_size) return;
    if ((uint64_t)vd + (uint64_t)pc2 * 3u * vs >= (uint64_t)g->mem_size) return;
    for (t = 0; t < pc2; t++) {
        uint32_t i0, i1, i2, v0, v1, v2;
        if (idx16) {
            uint32_t ib = ix + t * 6u;
            i0 = RD16(g, ib); i1 = RD16(g, ib + 2u); i2 = RD16(g, ib + 4u);
        } else {
            uint32_t ib = ix + t * 12u;
            i0 = RD32(g, ib); i1 = RD32(g, ib + 4u); i2 = RD32(g, ib + 8u);
        }
        v0 = vd + i0 * vs; v1 = vd + i1 * vs; v2 = vd + i2 * vs;
        { float x0 = rf32(g, v0), y0 = rf32(g, v0 + 4u);
          float x1 = rf32(g, v1), y1 = rf32(g, v1 + 4u);
          float x2 = rf32(g, v2), y2 = rf32(g, v2 + 4u);
          unsigned char cr = 255, cg = 255, cb = 255;
          g_vtx_alpha = 255;
          if (vs >= 20u) {
              uint32_t col = RD32(g, v0 + 16u);
              cb = (unsigned char)(col & 0xFFu);
              cg = (unsigned char)((col >> 8) & 0xFFu);
              cr = (unsigned char)((col >> 16) & 0xFFu);
              g_vtx_alpha = (unsigned char)((col >> 24) & 0xFFu);
          } else {
              x0 = (x0 + 1.0f) * 320.0f; y0 = (1.0f - y0) * 240.0f;
              x1 = (x1 + 1.0f) * 320.0f; y1 = (1.0f - y1) * 240.0f;
              x2 = (x2 + 1.0f) * 320.0f; y2 = (1.0f - y2) * 240.0f;
          }
          raster_tri(g_fb, 640, 480, x0, y0, x1, y1, x2, y2, cr, cg, cb); }
    }
    g_raster_tris += pc2;
}

/* 自检 4：索引绘制（DrawIndexedPrimitiveUP），验证索引解码。*/
#ifndef __vita__ /* PC raster diagnostics */
static void hle_selftest_idx(X86Guest *g)
{
    uint32_t vbase = 0x00F50000u, ibase = 0x00F60000u;
    FILE *f;
    size_t i;
    int k;
    struct { float x, y, z, w; uint32_t col; } v[4];
    uint16_t idx[6];
    v[0].x = 100; v[0].y = 100; v[0].col = 0xFFFFFF00u;   /* 黄 */
    v[1].x = 500; v[1].y = 120; v[1].col = 0xFFFFFF00u;
    v[2].x = 480; v[2].y = 400; v[2].col = 0xFFFF00FFu;   /* 品红 */
    v[3].x = 120; v[3].y = 380; v[3].col = 0xFFFF00FFu;
    idx[0] = 0; idx[1] = 1; idx[2] = 2;
    idx[3] = 0; idx[4] = 2; idx[5] = 3;
    for (k = 0; k < 4; k++) memcpy(X86PTR2(g, vbase) + (size_t)k * 20u, &v[k], 20);
    memcpy(X86PTR2(g, ibase), idx, sizeof(idx));
    for (i = 0; i < sizeof(g_fb); i += 3) { g_fb[i] = 8; g_fb[i + 1] = 8; g_fb[i + 2] = 8; }
    raster_idx_draw(g, 2, ibase, 101u, vbase, 20u);
    f = fopen("F:\\vita_build\\out\\selftest_idx.ppm", "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", 640, 480);
        fwrite(g_fb, 1, sizeof(g_fb), f);
        fclose(f);
        fprintf(stderr, "[raster] selftest_idx -> selftest_idx.ppm (tris=%u)\n", g_raster_tris);
    }
}
#endif

/* RASTER_VB：用当前绑定的顶点缓冲绘制（DrawPrimitive）。*/
static void raster_vb_draw(X86Guest *g, uint32_t start, uint32_t pc)
{
    uint32_t base, vs = g_cur_stride;
    if (!g_cur_vb || !pc || pc > 4096u) return;
    if (vs < 12u || vs > 128u) vs = 20u;
    base = RD32(g, g_cur_vb + 0x34u);
    if (!base || base < 0x1000u) return;
    if ((uint64_t)base + (uint64_t)(start + pc * 3u) * vs >= (uint64_t)g->mem_size) return;
    raster_up_draw(g, pc, base + start * vs, vs);
}

/* 自检 5：顶点缓冲绘制（DrawPrimitive），验证 VB + SetStreamSource 推断。*/
#ifndef __vita__ /* PC raster diagnostics */
static void hle_selftest_vb(X86Guest *g)
{
    uint32_t vobj = HLE_COM_OBJ_BASE + 0x20000u;   /* VB 池第一个对象 */
    uint32_t vbuf = 0x00F70000u;
    FILE *f;
    size_t i;
    int k;
    struct { float x, y, z, w; uint32_t col; } v[3];
    v[0].x = 200; v[0].y = 120; v[0].col = 0xFF40C0FFu;   /* 浅蓝 */
    v[1].x = 540; v[1].y = 300; v[1].col = 0xFF40C0FFu;
    v[2].x = 220; v[2].y = 420; v[2].col = 0xFF40C0FFu;
    for (k = 0; k < 3; k++) memcpy(X86PTR2(g, vbuf) + (size_t)k * 20u, &v[k], 20);
    WR32(g, vobj + 0x34u, vbuf);
    WR32(g, vobj + 0x38u, 0x1000u);
    g_cur_vb = vobj;
    g_cur_stride = 20u;
    for (i = 0; i < sizeof(g_fb); i += 3) { g_fb[i] = 6; g_fb[i + 1] = 12; g_fb[i + 2] = 6; }
    raster_vb_draw(g, 0, 1);
    f = fopen("F:\\vita_build\\out\\selftest_vb.ppm", "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", 640, 480);
        fwrite(g_fb, 1, sizeof(g_fb), f);
        fclose(f);
        fprintf(stderr, "[raster] selftest_vb -> selftest_vb.ppm\n");
    }
}
#endif

/* 自检 6：Alpha 混合。红底上画 50% 透明绿三角，期望得到约 (127,127,0)。*/
#ifndef __vita__ /* PC raster diagnostics */
static void hle_selftest_alpha(X86Guest *g)
{
    uint32_t base = 0x00F80000u;
    FILE *f;
    size_t i;
    int k;
    struct { float x, y, z, w; uint32_t col; } v[3];
    v[0].x = 100; v[0].y = 100; v[0].col = 0x8000FF00u;   /* A=0x80 绿 */
    v[1].x = 500; v[1].y = 100; v[1].col = 0x8000FF00u;
    v[2].x = 300; v[2].y = 400; v[2].col = 0x8000FF00u;
    for (k = 0; k < 3; k++) memcpy(X86PTR2(g, base) + (size_t)k * 20u, &v[k], 20);
    for (i = 0; i < sizeof(g_fb); i += 3) { g_fb[i] = 255; g_fb[i + 1] = 0; g_fb[i + 2] = 0; }
    raster_up_draw(g, 1, base, 20u);
    f = fopen("F:\\vita_build\\out\\selftest_alpha.ppm", "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", 640, 480);
        fwrite(g_fb, 1, sizeof(g_fb), f);
        fclose(f);
        fprintf(stderr, "[raster] selftest_alpha -> selftest_alpha.ppm\n");
    }
}
#endif

/* 最近一次装载的资源尺寸（由 f_004C8AA0_HLE 在读完文件后设置）。
 * 贴图创建时如果拿不到源码信息，就用这个尺寸，避免一律报 64x64。*/
static unsigned g_res_w = 0, g_res_h = 0;
void hle_note_resource_dims(unsigned w, unsigned h)
{
    if (w >= 1u && w <= 4096u && h >= 1u && h <= 4096u) { g_res_w = w; g_res_h = h; }
}

/* 前向声明（这几个辅助函数定义在本函数之后）*/
static void img_parse(X86Guest *g, uint32_t src, uint32_t len, uint32_t *pw, uint32_t *ph);
static uint32_t tex_obj_alloc(X86Guest *g);
static void tex_set_size(X86Guest *g, uint32_t obj, uint32_t w, uint32_t h);
extern uint32_t d9_tex_create(X86Guest *,uint32_t,uint32_t);
static void mb_upload(X86Guest *,uint32_t,uint32_t,uint32_t);

/* IMGPARSE_HOST: 0x4BD2D0 是资源解析器（cdecl，参数由调用方 ADD ESP,0x10 清理）。
 * 实测它把数据指针放在 EAX、长度放在 arg1，但内部却从 [ESP+0x54]（= arg2）取数据，
 * arg2 恒为 0 → 永远走兜底分支、建 2x2 占位纹理 → 资源无限重载。
 * 这里按「EAX=数据, arg1=长度」的约定实现：解析尺寸后返回一个真实尺寸的纹理对象。*/
void f_004BD2D0_HLE(X86Guest *g)
{
    uint32_t data = g->r[0];
    uint32_t size = RD32(g, g->r[4] + 4u);
    uint32_t obj = 0;
    if (data > 0x1000u && size >= 32u && size <= 0x4000000u && mb_span(g,data,32)) {
        uint32_t w = 64u, h = 64u;
        img_parse(g, data, size, &w, &h);
        obj = d9_tex_create(g,w,h);
        if (obj) mb_upload(g,obj,data,size);
    }
    { static unsigned _n = 0;
      if (_n < 12) { _n++;
          fprintf(stderr, "[imgparse] data=0x%08X size=%u -> obj=0x%08X\n", data, size, obj); } }
    g->r[0] = obj;
    g->r[4] += 4u;   /* 只弹返回地址：参数由调用方的 ADD ESP,0x10 清理 */
}

/* COM 方法分派：记录索引后返回 S_OK(0) */
/* The PC sound wrapper holds an array of buffer interfaces. Keep this
 * interface separate from the notification interface and DirectInput. */
uint32_t mb_pcm_buffer(X86Guest *g){
    uint32_t p=HLE_COM_OBJ_BASE+0x700u,vt=HLE_COM_VT_BASE+0x1200u;
    if(RD32(g,p)!=vt || RD32(g,vt)!=HLE_COM_STUB_BASE+0x9000u)
        com_make(g,p,vt,64,0x9000u);
    return p;
}
static uint32_t g_dsbuf_ptr = 0, g_dsbuf_size = 0;   /* 假 DirectSound 缓冲区的数据区 */
static void img_parse(X86Guest *g, uint32_t src, uint32_t len, uint32_t *pw, uint32_t *ph);

/* 在栈参数里找一个“指向 DDS/BMP/PNG 文件头”的指针。
 * 这个游戏调用 D3DX 贴图 API 时的参数布局和标准签名对不上（实测 arg2 常常是
 * D3DFMT 值而不是数据指针），所以不猜偏移，直接扫描参数。*/
static int img_find(X86Guest *g, int lo, int hi, uint32_t *pw, uint32_t *ph)
{
    int i;
    for (i = lo; i <= hi; i++) {
        uint32_t p = RD32(g, g->r[4] + 4u + (uint32_t)i * 4u);
        if (mb_span(g,p,32u)) {
            const unsigned char *q = X86PTR2(g, p);
            if ((q[0] == 'D' && q[1] == 'D' && q[2] == 'S' && q[3] == ' ') ||
                (q[0] == 'B' && q[1] == 'M') ||
                (q[0] == 0x89 && q[1] == 'P' && q[2] == 'N' && q[3] == 'G')) {
                img_parse(g, p, 32u, pw, ph);
                return 1;
            }
        }
    }
    return 0;
}

/* GAME_FB_TRACK: 游戏锁定的 640x480 表面就是它的后缓冲。 */
static uint32_t g_game_fb = 0;
uint32_t hle_game_fb(void) { return g_game_fb; }

static uint32_t g_texture_pixels = 0;                /* 假纹理的像素缓冲（LockRect 用） */
static uint32_t g_tex_pixels_size = 0;
static uint32_t g_tex_w = 64, g_tex_h = 64;          /* 最近一次贴图的真实尺寸 */
static uint32_t g_last_img = 0, g_last_img_len = 0;  /* 最近一次读进内存的图片缓冲 */

/* 每个纹理对象自带尺寸（obj+0x38/0x3C）。之前用全局 g_tex_w/g_tex_h，
 * 一张图创建后又被另一张覆盖，导致 GetLevelDesc/LockRect 报错尺寸。*/
static void tex_set_size(X86Guest *g, uint32_t obj, uint32_t w, uint32_t h)
{
    if (obj && obj + 0x40u < g->mem_size) {
        WR32(g, obj + 0x38u, w);
        WR32(g, obj + 0x3Cu, h);
    }
}
static void tex_get_size(X86Guest *g, uint32_t obj, uint32_t *pw, uint32_t *ph)
{
    uint32_t w = 64u, h = 64u;
    if (obj && obj + 0x40u < g->mem_size) {
        uint32_t a = RD32(g, obj + 0x38u), b = RD32(g, obj + 0x3Cu);
        if (a && a <= 4096u) w = a;
        if (b && b <= 4096u) h = b;
    }
    *pw = w; *ph = h;
}

/* TEXPOOL: 每张贴图必须有自己的对象地址。之前所有贴图都返回同一个
 * 0x2FE00200 —— 游戏把它们当同一个对象（引用计数、相等比较全乱），
 * 于是每帧重新加载同一张图（实测 520 次/25 秒）。这里给 1024 个对象槽，
 * vtable 共享（分派按 stub 地址，不看对象地址）。*/
static uint32_t tex_obj_alloc(X86Guest *g)
{
    static uint32_t n = 0;
    uint32_t obj = HLE_COM_OBJ_BASE + 0x10000u + (n % 1024u) * 0x40u;
    n++;
    /* 只写 vtable。试过把其余字段全填 1（猜测游戏会检查"已就绪"位），
     * 结果流程立刻倒退到只有 19 次 open、零帧，已回退。*/
    if (obj + 0x40u < g->mem_size) WR32(g, obj, HLE_COM_VT_BASE + 0x400u);
    return obj;
}

/* 从文件头解析图片尺寸（DDS / BMP / PNG），解析不出就用 64x64。
 * 之前一律返回 64x64，和 DDS 头里的真实尺寸不一致，装载器会一直认为贴图无效。*/
static void img_parse(X86Guest *g, uint32_t src, uint32_t len, uint32_t *pw, uint32_t *ph)
{
    uint32_t w = 64, h = 64;
    if (len >= 32u && mb_span(g,src,32u)) {
        const unsigned char *p = X86PTR2(g, src);
        if (p[0] == 'D' && p[1] == 'D' && p[2] == 'S' && p[3] == ' ') {
            h = (uint32_t)p[12] | ((uint32_t)p[13] << 8) | ((uint32_t)p[14] << 16) | ((uint32_t)p[15] << 24);
            w = (uint32_t)p[16] | ((uint32_t)p[17] << 8) | ((uint32_t)p[18] << 16) | ((uint32_t)p[19] << 24);
        } else if (p[0] == 'B' && p[1] == 'M') {
            w = (uint32_t)p[18] | ((uint32_t)p[19] << 8) | ((uint32_t)p[20] << 16) | ((uint32_t)p[21] << 24);
            h = (uint32_t)p[22] | ((uint32_t)p[23] << 8) | ((uint32_t)p[24] << 16) | ((uint32_t)p[25] << 24);
            if ((int32_t)h < 0) h = 0u - h;
        } else if (p[0] == 0x89 && p[1] == 'P' && p[2] == 'N' && p[3] == 'G') {
            w = ((uint32_t)p[16] << 24) | ((uint32_t)p[17] << 16) | ((uint32_t)p[18] << 8) | p[19];
            h = ((uint32_t)p[20] << 24) | ((uint32_t)p[21] << 16) | ((uint32_t)p[22] << 8) | p[23];
        }
    }
    if (w == 0u || w > 4096u) w = 64u;
    if (h == 0u || h > 4096u) h = 64u;
    *pw = w; *ph = h;
}
/* PNG decoder and guest texture are distinct allocations. One source word
   per pixel, retaining alpha and green while swapping red and blue.
   memcpy permits unaligned addresses in the software fallback. */
static void swizzle85(unsigned char *dst,const unsigned char *rgba,uint32_t need)
{
    for (uint32_t i=0;i<need;i+=4) {
        uint32_t p;
        memcpy(&p,rgba+i,4);
        p=(p&0xff00ff00u)|((p&255u)<<16)|((p>>16)&255u);
        memcpy(dst+i,&p,4);
    }
}
#include "name92.inc"
static void mb_upload(X86Guest *g, uint32_t obj, uint32_t src, uint32_t len)
{
    extern uint32_t mb_texture_pixels(X86Guest *,uint32_t obj,uint32_t w,uint32_t h);
    extern uint32_t hle_heap_size(uint32_t);
    extern int png_decode(const unsigned char *,size_t,unsigned char **,int *,int *);
    uint32_t w,h,pix,need;
    /* The translated caller sometimes supplies a code address as size.
     * Never allow a decoder to cross the source allocation. */
    uint32_t capacity=hle_heap_size(src);
    if (capacity && len>capacity) len=capacity;
    const unsigned char *s=mb_span(g,src,len);
    if (!s || len<32u || len>32u*1024u*1024u) return;
    if (memcmp(s,"\211PNG\r\n\032\n",8) && memcmp(s,"DDS ",4) && memcmp(s,"BM",2)) return;
    img_parse(g,src,len,&w,&h);
    pix=mb_texture_pixels(g,obj,w,h);
    need=w*h*4u;
    unsigned char *dst=mb_span(g,pix,need);
    if (!dst) return;
    int ok=0;
    if (!memcmp(s,"\211PNG\r\n\032\n",8)) {
        unsigned char *rgba=NULL; int iw=0,ih=0;
        if (png_decode(s,len,&rgba,&iw,&ih) && rgba && iw==(int)w && ih==(int)h) {
            swizzle85(dst,rgba,need);
            ok=1;
        }
        free(rgba);
    } else if (!memcmp(s,"DDS ",4) && len>=128u) {
        uint32_t four=RD32(g,src+84u);
        int premul=four==0x32545844u || four==0x34545844u;
        int mode=four==0x31545844u ? 1 :
                 (four==0x32545844u || four==0x33545844u) ? 2 :
                 (four==0x34545844u || four==0x35545844u) ? 3 : 0;
        if (RD32(g,src+12)!=h || RD32(g,src+16)!=w) return;
        if (mode && ((w+3)/4)*((h+3)/4)*(mode==1?8:16)<=len-128u) {
            dxt_decompress(s+128,dst,w,h,mode,premul);
            ok=1;
        } else if (!four && RD32(g,src+88u)==32u && need<=len-128u) {
            memcpy(dst,s+128,need); ok=1;
        }
    } else if (s[0]=='B' && s[1]=='M' && len>=54u && !RD32(g,src+30u)) {
        uint32_t off=RD32(g,src+10u),bits=RD16(g,src+28u),step=bits/8u;
        uint32_t row=(w*step+3u)&~3u;
        if (bits==8 && RD32(g,src+14u)==40u && off>=54u && (uint64_t)off+row*h<=len) {
            uint32_t entries=RD32(g,src+46u);
            if (!entries) entries=256;
            if (entries>256u || 54u+4u*entries>off) return;
            for (uint32_t y=0;y<h;y++) {
                const unsigned char *r=s+off+((int32_t)RD32(g,src+22u)<0?y:h-y-1u)*row;
                for (uint32_t x=0;x<w;x++) {
                    if (r[x]>=entries) return;
                    const unsigned char *bgra=s+54u+4u*r[x];
                    unsigned char *d=dst+4u*(y*w+x);
                    d[0]=bgra[0]; d[1]=bgra[1]; d[2]=bgra[2]; d[3]=255;
                }
            }
            ok=1;
        } else if ((bits==24 || bits==32) && off>=54 && (uint64_t)off+row*h<=len) {
            for (uint32_t y=0;y<h;y++) {
                const unsigned char *r=s+off+((int32_t)RD32(g,src+22u)<0?y:h-y-1u)*row;
                for (uint32_t x=0;x<w;x++,r+=step) {
                    unsigned char *d=dst+4u*(y*w+x);
                    d[0]=r[0]; d[1]=r[1]; d[2]=r[2]; d[3]=step==4?r[3]:255;
                }
            }
            ok=1;
        }
    }
    if(ok)nameplate92(dst,w,h,s,len);
    static unsigned count;
    if (count++<12u || (w==640u && h==256u))
        fprintf(stderr,"[upload] obj=%08X src=%08X len=%u size=%ux%u pix=%08X ok=%d\n",
                obj,src,len,w,h,pix,ok);
}
/* On the PC path 00410000 creates the keyboard, 004100A0 the mouse.
 * The common stub must pop the return PC, the COM 'this' and every argument.
 * Input state is interpreted by the original 00410930 / 004A0230 routines. */
static int mb_di_dispatch(X86Guest *g, uint32_t idx) {
    const uint32_t sp=g->r[4], self=RD32(g,sp+4);
    uint32_t argc=0, hr=0;
    if (idx>=0x300u && idx<0x320u && self==HLE_COM_OBJ_BASE+0x400u) {
        switch (idx-0x300u) {
        case 1: hr=2; break;
        case 2: break;
        case 3: {
            uint32_t pp=RD32(g,sp+12);
            argc=3;
            if (pp<0x1000u || pp<g->mem_base || pp-g->mem_base>g->mem_size-4u)
                hr=0x80004003u;
            else WR32(g,pp,HLE_COM_OBJ_BASE+0x480u);
            break;
        }
        case 4: argc=4; break; /* EnumDevices: keyboard is used directly */
        default: return 0;
        }
    } else if (idx>=0x500u && idx<0x540u && self==HLE_COM_OBJ_BASE+0x480u) {
        switch (idx-0x500u) {
        case 1: hr=2; break;
        case 2: case 7: case 8: case 25: break; /* release, acquire, unacquire, poll */
        case 6: case 13: argc=2; break; /* property, cooperative level */
        case 11: argc=1; break; /* data format */
        case 9: {
            const uint32_t cb=RD32(g,sp+8), dst=RD32(g,sp+12);
            argc=2;
            if (!cb || cb>256u || dst<0x1000u || dst<g->mem_base ||
                cb>g->mem_size || dst-g->mem_base>g->mem_size-cb) {
                hr=0x80070057u;
                break;
            }
            unsigned char *state=X86PTR2(g,dst);
            memset(state,0,cb);
            /* Native pad records carry P1 actions. Sending the same actions
             * through DIK keys J/K/L/U would move or start player two. */
            break;
        }
        default: return 0;
        }
    } else return 0;
    g->r[0]=hr;
    g->r[4]=sp+8u+4u*argc;
    return 1;
}

static __attribute__((noinline)) int com_dispatch(X86Guest *g, uint32_t stub) {
    uint32_t idx;
    if (stub < HLE_COM_STUB_BASE || stub >= HLE_COM_STUB_BASE + HLE_COM_STUB_MAX * 0x10u) return 0;
    idx = (stub - HLE_COM_STUB_BASE) / 0x10u;
    /* 0040F523 requests IID_IDirectSoundNotify. The caller dereferences
       its output immediately, then calls SetNotificationPositions + Release. */
    if(idx==0x900u){
        uint32_t sp=g->r[4],iid=RD32(g,sp+8),pp=RD32(g,sp+12);
        g->r[0]=0x80004003u;
        if(mb_span(g,pp,4)){
            WR32(g,pp,0);g->r[0]=0x80004002u;
            if(mb_span(g,iid,16) && RD32(g,iid)==0xb0210783u && RD32(g,iid+4)==0x11d089cdu &&
               RD32(g,iid+8)==0xa00008afu && RD32(g,iid+12)==0x16cd25c9u){
                WR32(g,pp,com_make(g,HLE_COM_OBJ_BASE+0x780u,HLE_COM_VT_BASE+0x1600u,4,0x9600u));
                g->r[0]=0;
            }
        }
        g->r[4]+=16;return 1;
    }
    if(idx>=0x961u && idx<=0x963u){
        g->r[0]=idx==0x963u?0:1;g->r[4]+=idx==0x963u?16:8;return 1;
    }
    if (((idx>=0x300u && idx<0x320u) || (idx>=0x500u && idx<0x540u)) &&
        mb_di_dispatch(g,idx)) return 1;
    { extern int d9_dispatch(X86Guest *g, uint32_t idx);   /* D9_WIRE */
      if (d9_dispatch(g, idx)) return 1; }
    /* IMPORTLOOP：报告"同一个 COM 方法被连续调用"的循环 */
    { static uint32_t _li = 0xFFFFFFFFu; static unsigned _lc = 0, _lr = 0;
      if (idx == _li) { _lc++; } else { _li = idx; _lc = 1; }
      if (_lc == 200000u && _lr < 6u) { _lr++;
          fprintf(stderr, "[importloop] idx=%u 连续调用 20 万次 esp=0x%08X insn=0x%08X\n",
                  idx, g->r[4], g_x86_insn); } }
    /* VT3000_FILL：把 0x2FE03000 当 vtable 用时，填 64 项合法桩（base 0xB000）*/
    { static int _v3 = 0;
      if (!_v3 && g->mem_size > 0x00780000u) { int _k; _v3 = 1;
          for (_k = 0; _k < 64; _k++)
              WR32(g, HLE_COM_OBJ_BASE + 0x3000u + (uint32_t)_k * 4u,
                   HLE_COM_STUB_BASE + 0xB000u + (uint32_t)_k * 0x10u); } }
    { /* SKIP_DRAW_CALLS：绘制相关设备方法一律只弹栈 + 返回成功 */
      if (idx == 512u + 84u) { g->r[0] = 0; g->r[4] += 4u + 8u * 4u; return 1; }  /* DIUP */
      if (idx == 512u + 37u) { g->r[0] = 0; g->r[4] += 4u + 2u * 4u; return 1; }  /* SetRenderTarget */
      if (idx == 512u + 18u) { g->r[0] = 0; g->r[4] += 4u + 4u * 4u; return 1; }  /* GetBackBuffer */
      if (idx == 512u + 38u) { g->r[0] = 0; g->r[4] += 4u + 1u * 4u; return 1; }  /* GetRenderTarget */
    }
    g_com_calls[idx]++;
    /* EFFECT_LOG: ID3DXEffect 对象（索引 2048..2176）的方法调用记录。
     * 如果游戏真的在使用 effect（SetTexture/Begin/BeginPass/CommitChanges/Draw），
     * 那这里就是绘制入口。 */
    if (idx >= 2048u && idx < 2176u) {
        static unsigned _ef[128];
        unsigned _em = idx - 2048u;
        if (_em < 128u && _ef[_em] < 6u) { _ef[_em]++;
            fprintf(stderr, "[effect] method=%u a1=0x%08X a2=0x%08X a3=0x%08X a4=0x%08X insn=0x%08X\n",
                    _em, RD32(g, g->r[4] + 4), RD32(g, g->r[4] + 8),
                    RD32(g, g->r[4] + 12), RD32(g, g->r[4] + 16), g_x86_insn); }
    }
    /* ALLCOM_DUMP: 第 300 万次 COM 调用时，列出所有非零索引 */
    if (mb_dbg()) { static unsigned _ac = 0;
      if ((++_ac % 50000u) == 0u) {
          int _i2;
          fprintf(stderr, "[allcom] n=%u 非零索引:", _ac);
          for (_i2 = 0; _i2 < 2048; _i2++)
              if (g_com_calls[_i2])
                  fprintf(stderr, " %d:%u", _i2, g_com_calls[_i2]);
          fprintf(stderr, "\n");
      } }
    /* REFCOUNT: 所有 COM 对象的 vtable 前三项都是 QueryInterface/AddRef/Release。
     * 之前一律返回 0 —— Release 返回 0 意味着“引用计数归零、对象已销毁”，
     * 游戏于是每帧把纹理/音效释放并重建（实测 D3DXCreateTexture 2,567 次/30 秒）。
     * 这里让 AddRef/Release 都返回正计数。*/
    /* D9M_LOG: 记录 IDirect3D9 上被调用的方法，定位游戏在哪里放弃 */
    if (idx < 512u) {
        static unsigned _d9 = 0;
        _d9++;
        if (_d9 <= 40u)
            fprintf(stderr, "[d9m] #%u method=%u esp=0x%08X a1=0x%08X a2=0x%08X\n",
                    _d9, idx, g->r[4],
                    RD32(g, g->r[4] + 8u), RD32(g, g->r[4] + 12u));
    }
    /* DEVMETHOD_TOP */    /* DEVMETHOD_TOP */
    if (mb_dbg())
    if (idx >= 512u && idx < 1536u) {
        static unsigned _dm = 0;
        if ((++_dm % 3000u) == 0u) {
            int _a, _b, _k;
            int _best[10]; unsigned _bv[10];
            for (_k = 0; _k < 10; _k++) { _best[_k] = -1; _bv[_k] = 0u; }
            for (_a = 512; _a < 1536; _a++) {
                unsigned _v = g_com_calls[_a];
                if (!_v) continue;
                for (_b = 0; _b < 10; _b++) {
                    if (_v > _bv[_b]) {
                        for (_k = 9; _k > _b; _k--) { _bv[_k] = _bv[_k-1]; _best[_k] = _best[_k-1]; }
                        _bv[_b] = _v; _best[_b] = _a - 512;
                        break;
                    }
                }
            }
            fprintf(stderr, "[devtop] n=%u:", _dm);
            for (_k = 0; _k < 10 && _best[_k] >= 0; _k++)
                fprintf(stderr, " m%d=%u", _best[_k], _bv[_k]);
            fprintf(stderr, "\n");
        }
    }
    { uint32_t _mi = (idx < 512u) ? idx : (idx < 1536u ? idx - 512u : idx - 1536u);
      if (_mi == 1u || _mi == 2u) {
          g->r[0] = 1u; g->r[4] += 4u + 4u; return 1; }
      /* CREATE_TEXTURE_IMPL: IDirect3DDevice9::CreateTexture 是 vtable 第 23 项
       * 栈：[esp]=ret [esp+4]=this [esp+8]=W [esp+12]=H [esp+16]=Levels
       *     [esp+20]=Usage [esp+24]=Format [esp+28]=Pool
       *     [esp+32]=ppTexture [esp+36]=pSharedHandle */
      if (idx >= 512u && idx < 1536u && _mi == 23u) {
          uint32_t _w = RD32(g, g->r[4] + 8u);
          uint32_t _h = RD32(g, g->r[4] + 12u);
          uint32_t _f = RD32(g, g->r[4] + 24u);
          uint32_t _pp = RD32(g, g->r[4] + 32u);
          static uint32_t _next_tex = 0;
          static unsigned _ct = 0;
          if (!_next_tex) _next_tex = HLE_COM_OBJ_BASE + 0x8000u;
          { uint32_t _obj = _next_tex;
            _next_tex += 0x100u;
            if (_pp > 0x1000u && _pp + 4u < g->mem_size) WR32(g, _pp, _obj);
            if (_ct < 8u) { _ct++;
                fprintf(stderr, "[tex] CreateTexture %ux%u fmt=%u -> 0x%08X\n",
                        _w, _h, _f, _obj); } }
          g->r[0] = 0u;
          g->r[4] += 4u + 4u + 8u * 4u;
          return 1;
      }
      /* D3D9_QUERY_IMPL: IDirect3D9 的查询方法。
       * 之前一律返回 0，导致 GetAdapterCount 报告"0 个适配器"，
       * 游戏直接判定 Direct3D 初始化失败（实测弹框）。
       * 栈布局：[esp]=ret [esp+4]=this [esp+8..]=参数 */
      if (idx < 512u && _mi != 16u) {
          uint32_t _a = g->r[4];
          if (_mi == 4u) {                    /* GetAdapterCount -> 1 */
              g->r[0] = 1u; g->r[4] += 4u + 4u; return 1; }
          if (_mi == 6u) {                    /* GetAdapterModeCount -> 1 */
              g->r[0] = 1u; g->r[4] += 4u + 4u + 4u; return 1; }
          if (_mi == 8u) {                    /* GetAdapterDisplayMode(Adapter, pMode) */
              uint32_t _pm = RD32(g, _a + 8u);
              if (_pm > 0x1000u && _pm + 16u < g->mem_size) {
                  WR32(g, _pm + 0u, 640u);      /* Width  */
                  WR32(g, _pm + 4u, 480u);      /* Height */
                  WR32(g, _pm + 8u, 60u);       /* RefreshRate */
                  WR32(g, _pm + 12u, 22u);      /* D3DFMT_X8R8G8B8 */
              }
              g->r[0] = 0u; g->r[4] += 4u + 4u + 2u * 4u; return 1; }
          if (_mi == 5u) {                    /* GetAdapterIdentifier(Adapter, Flags, pId) */
              uint32_t _pi = RD32(g, _a + 12u);
              if (_pi > 0x1000u && _pi + 0x40u < g->mem_size)
                  memset(g->mem + _pi - g->mem_base, 0, 0x40);
              g->r[0] = 0u; g->r[4] += 4u + 4u + 2u * 4u; return 1; }
          if (_mi == 14u) {                   /* GetDeviceCaps(Adapter, Type, pCaps) */
              uint32_t _pc = RD32(g, _a + 16u);
              if (_pc > 0x1000u && _pc + 0x100u < g->mem_size)
                  memset(g->mem + _pc - g->mem_base, 0, 0x100);
              g->r[0] = 0u; g->r[4] += 4u + 4u + 3u * 4u; return 1; }
          if (_mi == 15u) {                   /* GetAdapterMonitor -> 假装有显示器 */
              g->r[0] = 0x00010001u; g->r[4] += 4u + 4u + 4u; return 1; }
          if (_mi >= 9u && _mi <= 13u) {      /* CheckDevice* 一律通过 */
              g->r[0] = 0u; g->r[4] += 4u + 4u + 6u * 4u; return 1; }
      }
      /* CREATE_DEVICE_IMPL:      /* CREATE_DEVICE_IMPL: IDirect3D9::CreateDevice 是 vtable 第 16 项。
       * 之前一律返回 0 但不写 ppDevice，游戏拿到 NULL 设备就永不渲染。 */
      if (idx < 512u && _mi == 16u) {
          /* CREATE_DEVICE_FIX: 栈布局 [esp]=ret, [esp+4]=this,
           * [esp+8..]=6 个参数，ppDevice 是最后一个 → [esp+28] */
          uint32_t _pp = RD32(g, g->r[4] + 4u + 4u + 5u * 4u);
          uint32_t _dev = HLE_COM_OBJ_BASE + 0x200u;
          static unsigned _cd = 0;
          if (_pp > 0x1000u && _pp + 4u < g->mem_size) WR32(g, _pp, _dev);
          if (_cd < 4u) { _cd++;
              fprintf(stderr, "[dev] CreateDevice ppDev=0x%08X -> dev=0x%08X\n", _pp, _dev); }
          g->r[0] = 0u;
          g->r[4] += 4u + 4u + 6u * 4u;   /* ret + this + 6 args */
          return 1;
      } }
    /* DEVSITE: 记录关键设备方法的调用点，用于定位渲染提交代码。*/
    { uint32_t _mi2 = (idx < 512u) ? idx : (idx < 1536u ? idx - 512u : idx - 1536u);
      if (idx >= 512u && idx < 1536u &&
          (_mi2 == 67u || _mi2 == 69u || _mi2 == 81u || _mi2 == 83u || _mi2 == 17u || _mi2 == 41u)) {
          static unsigned _ds[6] = {0,0,0,0,0,0};
          int _slot = (_mi2 == 67u) ? 0 : (_mi2 == 69u) ? 1 : (_mi2 == 81u) ? 2 : (_mi2 == 83u) ? 3 : (_mi2 == 17u) ? 4 : 5;
          if (_ds[_slot] < 4) { _ds[_slot]++;
              fprintf(stderr, "[devsite] DEV[%u] from insn=0x%08X fn=0x%08X\n",
                      _mi2, g_x86_insn, g_x86_cur); } } }
    /* LATEOBJ_LOG: the fake renderer-interface object lives at stub indices
     * 1536..1600. Log its calls with arguments so we can implement them. */
    /* IFACE_OK: the renderer-interface methods are called with real payloads
     * (e.g. method 4 receives a function table at 0x410490 and an object at
     * 0x76E9B4 -- the game supplies its own backend). Treat every method as
     * successful so the game can continue. */
    /* DRIVE_FRAME_CB: the game registers its frame callback (0x410490) with
     * the renderer backend and then waits for the backend to call it. Our
     * fake backend must drive it, otherwise nothing is ever drawn. */
    if (idx >= 1536u && idx < 1600u) {
        /* DEFAULT_FRAME_CB: registration (method 4) only happens in some
         * runs. 0x410490 is a fixed code address (a large frame function),
         * so use it as the default callback and drive it on interface calls. */
        static uint32_t g_frame_cb = 0u;   /* DRIVE_OFF: 原版由游戏自己调用帧函数，
                                            * 我们强行驱动会走进错误路径（实测导致
                                            * 0x4105BC 调用 vtable[4]=0xFFFFFFFF 并
                                            * 永远到不了 0x42388D 的角色绘制）。*/
        unsigned _m = idx - 1536u;
        uint32_t _a1 = RD32(g, g->r[4] + 8);
        uint32_t _a2 = RD32(g, g->r[4] + 12);
        uint32_t _a3 = RD32(g, g->r[4] + 16);
        if (_m == 4u && _a2 >= 0x00400000u && _a2 < 0x00600000u) {
            g_frame_cb = _a2;
            fprintf(stderr, "[cbframe] 注册帧回调 0x%08X (ctx=0x%08X n=%u)\n", _a2, _a3, _a1);
        }
        /* IFACE_DRIVE2: also log every interface call (rate-limited) and
         * drive the frame callback on any method other than the register
         * call itself, so a single registration is enough. */
        { static unsigned _il[64];
          if (_m < 64u && _il[_m] < 4u) { _il[_m]++;
              fprintf(stderr, "[iface2] method=%u a1=0x%08X a2=0x%08X a3=0x%08X\n",
                      _m, _a1, _a2, _a3); } }
        /* IFACE13_PROBE: method 13 receives (0x400000, 9, 0x410506). Dump the
         * remaining args and the words around a3 to see if it is a resolver
         * (write protocol) or a registration (read protocol). */
        if (_m == 13u) {
            static unsigned _p13 = 0;
            if (_p13 < 3) { _p13++;
                uint32_t _a4 = RD32(g, g->r[4] + 20);
                uint32_t _a5 = RD32(g, g->r[4] + 24);
                uint32_t _a6 = RD32(g, g->r[4] + 28);
                fprintf(stderr, "[iface13] a1=0x%08X a2=0x%08X a3=0x%08X a4=0x%08X a5=0x%08X a6=0x%08X\n",
                        _a1, _a2, _a3, _a4, _a5, _a6);
                if (_a3 > 0x10000u && _a3 + 32u < g->mem_size)
                    fprintf(stderr, "[iface13]   [a3]=0x%08X [a3+4]=0x%08X [a3+8]=0x%08X [a3+12]=0x%08X\n",
                            RD32(g, _a3), RD32(g, _a3 + 4u), RD32(g, _a3 + 8u), RD32(g, _a3 + 12u));
                if (_a2 > 0x10000u && _a2 + 16u < g->mem_size)
                    fprintf(stderr, "[iface13]   [a2]=0x%08X [a2+4]=0x%08X\n",
                            RD32(g, _a2), RD32(g, _a2 + 4u)); } }
        /* NO_REENTRANT_CB: the frame callback itself calls back into this
         * interface, which re-entered the callback: 0x410490 <-> 0x2FF08030
         * infinitely. Only drive it from outside the callback. */
        { extern int g_cb_active; }
        if (_m != 4u && g_frame_cb && !g_cb_active) {
            extern void x86_call(X86Guest *, uint32_t);
            uint32_t _sv[8];
            int _i;
            for (_i = 0; _i < 8; _i++) _sv[_i] = g->r[_i];
            g->r[4] -= 4;
            /* CB_PASS_CTX: registration looked like
             * RegisterCallback(id=4, fn=0x410490, ctx=0x76E9B4, flag=1),
             * so invoke fn(ctx). */
            g->r[4] -= 4;
            WR32(g, g->r[4], 0x0076E9B4u);      /* arg1 = ctx */
            WR32(g, g->r[4], 0xDEADBEEFu);      /* 伪返回地址 */
            { extern int g_cb_active; g_cb_active = 1; }
            x86_call(g, g_frame_cb);
            g->r[4] += 4;                        /* 清理参数 */
            { extern int g_cb_active; g_cb_active = 0; }
            for (_i = 0; _i < 8; _i++) g->r[_i] = _sv[_i];
            { static unsigned _df = 0;
              if (_df < 4) { _df++;
                  fprintf(stderr, "[cbframe] 已驱动帧回调 0x%08X\n", g_frame_cb); } }
        }
        g->r[0] = 1u;
        return 1;
    }
    { if (idx >= 1536u && idx < 1600u) {
          static unsigned _lo[64];
          unsigned _m = idx - 1536u;
          if (_m < 64u && _lo[_m] < 8u) { _lo[_m]++;
              fprintf(stderr, "[iface] method=%u a1=0x%08X a2=0x%08X a3=0x%08X a4=0x%08X insn=0x%08X\n",
                      _m, RD32(g, g->r[4] + 8), RD32(g, g->r[4] + 12),
                      RD32(g, g->r[4] + 16), RD32(g, g->r[4] + 20), g_x86_insn); } } }
    if (g_com_log > 0) {
        g_com_log--;
        fprintf(stderr, "[d3d] %s[%u] this=0x%08X a1=0x%08X a2=0x%08X\n",
                idx < 512 ? "D3D9" : (idx < 1536 ? "DEV" : "TEX"),
                idx < 512 ? idx : (idx < 1536 ? idx - 512 : idx - 1536),
                RD32(g, g->r[4] + 4), RD32(g, g->r[4] + 8), RD32(g, g->r[4] + 12));
    }
    /* DSOUND_BUF: IDirectSound8 的桩挂在 0x4000 段，但 idx 会算成 1024 落进
     * Device 范围，所以必须按 stub 偏移单独判定。index 3 = CreateSoundBuffer：
     * 必须写出一个缓冲区对象，否则音效加载器认为加载失败、每帧重开同一个 .ogg
     * （实测 .\se\normal_se\SE001.ogg 被重开 837 次/20 秒）。*/
    { uint32_t _off = stub - HLE_COM_STUB_BASE;
      if (_off >= 0x4000u && _off < 0x5000u) {
          uint32_t _m = (_off - 0x4000u) / 0x10u;
          if (_m==6u){g->r[0]=0;g->r[4]+=16;return 1;}
          if (_m == 4u) {                 /* IDirectSound8::GetCaps(pDSCaps) */
              uint32_t p = RD32(g, g->r[4] + 8);
              if (p && p + 96u < g->mem_size) {
                  memset(X86PTR2(g, p), 0, 96);
                  WR32(g, p + 0u, 96u);
                  WR32(g, p + 4u, 0x00000003u);
                  WR32(g, p + 8u, 1u);
                  WR32(g, p + 12u, 16u);
              }
              g->r[0] = 0; g->r[4] += 12u; return 1; }
          if (_m == 3u) {
              uint32_t _pp = RD32(g, g->r[4] + 4 + 2 * 4);
              com_make(g, HLE_COM_OBJ_BASE + 0x700u, HLE_COM_VT_BASE + 0x1200u, 64, 0x9000u);
              if (_pp) WR32(g, _pp, HLE_COM_OBJ_BASE + 0x700u);
              { static unsigned _n = 0; if (_n < 6) { _n++;
                  fprintf(stderr, "[dsound] CreateSoundBuffer -> 0x%08X (pp=0x%08X)\n",
                          HLE_COM_OBJ_BASE + 0x700u, _pp); } }
              g->r[0] = 0; g->r[4] += 4u + 4u * 4u; return 1;   /* 4 个参数 */
          }
          g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
      } }
    /* DSOUND_BUFFER: 缓冲区对象挂在 0x9000 段。Lock/Unlock/Play 参数多，
     * 必须按各自参数个数弹栈，否则 ESP 每帧漂移。*/
    { uint32_t _off = stub - HLE_COM_STUB_BASE;
      if (_off >= 0x9000u && _off < 0x9400u) {
          uint32_t _m = (_off - 0x9000u) / 0x10u;
          if (_m==4u){
              uint32_t p=RD32(g,g->r[4]+8),q=RD32(g,g->r[4]+12);
              if(mb_span(g,p,4))WR32(g,p,0);
              if(mb_span(g,q,4))WR32(g,q,0);
              g->r[0]=0;g->r[4]+=16;return 1;
          }
          if ((_m>=13u && _m<=17u) || (_m>=6u && _m<=8u)){
              g->r[0]=0;g->r[4]+=12;return 1;
          }
          if (_m == 11u) {                 /* Lock(off, bytes, pp1, pdw1, pp2, pdw2, flags) */
              extern uint32_t hle_heap_alloc(uint32_t);
              uint32_t off = RD32(g, g->r[4] + 8);
              uint32_t nb  = RD32(g, g->r[4] + 12);
              uint32_t pp1 = RD32(g, g->r[4] + 16);
              uint32_t pd1 = RD32(g, g->r[4] + 20);
              uint32_t pp2 = RD32(g, g->r[4] + 24);
              uint32_t pd2 = RD32(g, g->r[4] + 28);
              uint32_t base = g_dsbuf_ptr, cap = g_dsbuf_size;
              if (!base) {
                  base = hle_heap_alloc(0x10000u);
                  g_dsbuf_ptr = base; g_dsbuf_size = 0x10000u; cap = 0x10000u;
              }
              if (off + nb > cap) nb = (off < cap) ? (cap - off) : 0u;
              if (pp1) WR32(g, pp1, base + off);
              if (pd1) WR32(g, pd1, nb);
              if (pp2) WR32(g, pp2, 0);
              if (pd2) WR32(g, pd2, 0);
              { static unsigned _n = 0; if (_n < 6) { _n++;
                  fprintf(stderr, "[dsound] Lock off=%u n=%u -> 0x%08X\n", off, nb, base + off); } }
              g->r[0] = 0; g->r[4] += 4u + 8u * 4u; return 1;
          }
          if (_m == 19u) { g->r[0] = 0; g->r[4] += 4u + 5u * 4u; return 1; }   /* Unlock */
          if (_m == 12u) { g->r[0] = 0; g->r[4] += 4u + 4u * 4u; return 1; }   /* Play */
          if (_m == 18u) { g->r[0] = 0; g->r[4] += 8u; return 1; }        /* Stop */
          if (_m == 9u)  {                                                    /* GetStatus */
              uint32_t p = RD32(g, g->r[4] + 8);
              if (p) WR32(g, p, 1u);                                          /* DSBSTATUS_PLAYING */
              g->r[0] = 0; g->r[4] += 12u; return 1; }
          if (_m == 3u) {                                                     /* GetCaps */
              uint32_t p = RD32(g, g->r[4] + 8);
              if (mb_span(g,p,20)){memset(mb_span(g,p,20),0,20);WR32(g,p,20);WR32(g,p+8,g_dsbuf_size);}
              g->r[0] = 0; g->r[4] += 12u; return 1; }
          g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
      } }
    /* IDirect3D9::CreateDevice (vtable 14)：必须写出设备对象指针 */
    if (idx == 14) {
        uint32_t _go = RD32(g, 0x767448u);              /* 游戏对象 */
        uint32_t _ps = _go ? RD32(g, _go + 0x24u) : 0;  /* 参数结构 */
        uint32_t ppDev = _ps ? RD32(g, _ps + 8u) : 0;   /* 游戏从 [params+8] 读设备指针 */
        fprintf(stderr, "[d3d] CreateDevice RET=0x%08X a5=0x%08X a6=0x%08X\n",
                RD32(g, g->r[4]), RD32(g, g->r[4] + 24), RD32(g, g->r[4] + 28));
        if (ppDev) { WR32(g, ppDev, HLE_COM_OBJ_BASE + 0x100u);
        fprintf(stderr, "[d3d]   ppDev=0x%08X params=0x%08X pC=0x%08X caps428=0x%08X\n",
                ppDev, _ps, _ps ? RD32(g, _ps + 0xCu) : 0,
                (_ps && RD32(g, _ps + 0xCu)) ? RD32(g, RD32(g, _ps + 0xCu) + 0x428u) : 0);
        fprintf(stderr, "[d3d]   wrote dev=0x%08X, readback=0x%08X\n",
                HLE_COM_OBJ_BASE + 0x100u, RD32(g, ppDev)); }
        fprintf(stderr, "[d3d] CreateDevice\n");
    }
    /* D3D9[16]：游戏以 7 个参数调用（CreateTexture/CreateDevice 风格），
     * stdcall 需弹 4 + 7*4 = 32 字节。默认只弹 8 会导致 ESP 漂移、函数永不返回。*/
    if (idx == 16u) {
        /* 注意：idx 16 不是 CreateDevice（CreateDevice 是 idx 14，另有处理器）。
         * 这里传进来的 [arg6] 指向堆上 0x08000014 附近，游戏把它当对象指针保存。
         * 实测：写设备对象(0x2FE00100)会把流程打崩（只剩 12 个文件），
         * 写纹理对象(0x2FE00200)反而是正常路径 —— 所以保持原样，别动。*/
        uint32_t _pp = RD32(g, g->r[4] + 4 + 6 * 4);
        if (_pp) WR32(g, _pp, tex_obj_alloc(g));
        g_tex_n++;
        if (g_tex_n <= 8)
            fprintf(stderr, "[d3d] D3D9[16] -> tex 0x%08X (pp=0x%08X #%d)\n",
                    HLE_COM_OBJ_BASE + 0x200u, _pp, g_tex_n);
        g->r[0] = 0; g->r[4] += 4u + 7u * 4u; return 1;
    }
    /* DEVCAPS_ADDED：IDirect3DDevice9 方法（基址 512）*/
    if (idx >= 512u && idx < 1536u) {
        uint32_t m = idx - 512u;
        /* SLOT_STAT: 记录每个虚表槽位的调用次数，找游戏真正的绘制入口 */
        { static unsigned g_slot_cnt[1024];
          static unsigned g_slot_tot = 0;
          if (m < 1024u) g_slot_cnt[m]++;
          g_slot_tot++;
          if ((g_slot_tot % 1000u) == 0u) {
              int _k;
              fprintf(stderr, "[slotstat] 总计 %u 次，非零槽位:", g_slot_tot);
              for (_k = 0; _k < 1024; _k++)
                  if (g_slot_cnt[_k]) fprintf(stderr, " %d:%u", _k, g_slot_cnt[_k]);
              fprintf(stderr, "\n");
          } }
        /* TEXTEX_SET：任何设备/纹理方法里出现纹理池指针，就认为它是 SetTexture。
         * 这个游戏的 vtable 索引与标准有偏移，靠索引判断不可靠，靠指针范围最稳。*/
        { uint32_t _t1 = RD32(g, g->r[4] + 8u), _t2 = RD32(g, g->r[4] + 12u);
          if (_t1 >= HLE_COM_OBJ_BASE + 0x10000u && _t1 < HLE_COM_OBJ_BASE + 0x20000u) g_cur_tex = _t1;
          else if (_t2 >= HLE_COM_OBJ_BASE + 0x10000u && _t2 < HLE_COM_OBJ_BASE + 0x20000u) g_cur_tex = _t2;
          /* SetStreamSource 推断：参数里出现顶点缓冲池指针 + 12..128 的步长 */
          if (_t1 >= HLE_COM_OBJ_BASE + 0x20000u && _t1 < HLE_COM_OBJ_BASE + 0x30000u &&
              _t2 >= 12u && _t2 <= 128u) {
              g_cur_vb = _t1; g_cur_stride = _t2;
          } else if (_t2 >= HLE_COM_OBJ_BASE + 0x20000u && _t2 < HLE_COM_OBJ_BASE + 0x30000u) {
              uint32_t _t3 = RD32(g, g->r[4] + 16u);
              if (_t3 >= 12u && _t3 <= 128u) { g_cur_vb = _t2; g_cur_stride = _t3; }
          } }
        /* PRESENT_M3: 实测 m3 每帧调用一次（≈4330），符合
     * IDirect3DSwapChain9::Present 的特征（交换链 vtable 第 3 项）。
     * 之前只把 m17 当 Present，导致 pf_present 从未被调用。 */
    if (m == 17u || m == 3u) {   /* m3 = IDirect3DSwapChain9::Present */
            extern unsigned g_present_n;
            g_present_n++;
            /* REAL_CONTENT: 在候选地址里挑非零像素最多的当游戏画面。 */
            { extern uint32_t hle_surf767_buf(void);
              extern unsigned char *hle_fb_ptr(void);
              uint32_t _list[3];
              int _bi = 0; unsigned _bn = 0; int _k;
              _list[0] = hle_surf767_buf();
              _list[1] = 0x0568BDE8u;
              _list[2] = RD32(g, 0x00767448u);
              for (_k = 0; _k < 3; _k++) {
                  uint32_t _a = _list[_k];
                  if (!_a || _a < 0x10000u ||
                      (uint64_t)_a + 640u * 480u * 4u > (uint64_t)g->mem_size) continue;
                  { unsigned _i2, _nz = 0;
                    const unsigned char *_sp2 = X86PTR2(g, _a);
                    for (_i2 = 0; _i2 < 640u * 480u; _i2 += 16u) {
                        uint32_t _px; memcpy(&_px, _sp2 + _i2 * 4u, 4);
                        if (_px) _nz++;
                    }
                    if (_nz > _bn) { _bn = _nz; _bi = (int)_a; } } }
              if (_bi && _bn > 20u) {
                  unsigned char *_fb2 = hle_fb_ptr();
                  unsigned _i3;
                  const unsigned char *_sp3 = X86PTR2(g, (uint32_t)_bi);
                  for (_i3 = 0; _i3 < 640u * 480u; _i3++) {
                      uint32_t _px; memcpy(&_px, _sp3 + _i3 * 4u, 4);
                      _fb2[_i3 * 3 + 0] = (unsigned char)((_px >> 16) & 0xFFu);
                      _fb2[_i3 * 3 + 1] = (unsigned char)((_px >> 8) & 0xFFu);
                      _fb2[_i3 * 3 + 2] = (unsigned char)(_px & 0xFFu);
                  }
                  { static unsigned _rc = 0;
                    if (_rc < 5u) { _rc++;
                        fprintf(stderr, "[real] 画面来自 0x%08X（样本非零 %u）\n",
                                (unsigned)_bi, _bn); } }
              } }
            /* PLATFORM: 每帧把软件帧缓冲交给平台层（PC: 统计/落盘；Vita: 上传 GXM）*/
            { extern int pf_present(const unsigned char *, int, int);
              { static unsigned _pt = 0;
                if (_pt < 3u) { _pt++;
                    fprintf(stderr, "[ptrace] PRESENT_TRACE %u\n", _pt); } }
              static int _pf_ok = -1;
              if (_pf_ok < 0) { extern int pf_init(int *); int _b = 0; _pf_ok = pf_init(&_b) ? 1 : 0; }
              if (_pf_ok) pf_present(g_fb, 640, 480); }
            /* PRESENT_EARLY: 改为每次都打印，便于确认渲染是否真的在推进 */
            if (1)
                fprintf(stderr, "[frame] present #%u clears=%u draws=%u prims=%u\n",
                        g_present_n, g_clear_n, g_draw_n, g_draw_prim_n);
            /* 第一次成功 Present 后把软件帧缓冲落盘，作为"真的在画东西"的证据。
             * 帧缓冲内容 = 游戏最后请求的 Clear 颜色（不实现光栅化也能证明管线在跑）。*/
            /* DUMP_LATE_FRAME: 第 2000 帧再 dump 一次 */
    #ifndef __vita__   /* VITA_NO_PPM */
    if (g_present_n == 2000u) {
        FILE *_lf = fopen("F:\\vita_build\\out\\frame2000.ppm", "wb");
        if (_lf) {
            size_t _i2;
            fputs("P6\n640 480\n255\n", _lf);
            for (_i2 = 0; _i2 < sizeof(g_fb); _i2++) fputc(g_fb[_i2], _lf);
            fclose(_lf);
            fprintf(stderr, "[frame2000] dumped draws=%u prims=%u clears=%u\n",
                    g_draw_n, g_draw_prim_n, g_clear_n);
        }
    }
#endif
    #ifndef __vita__   /* VITA_NO_PPM: Windows 路径 fopen 在 Vita 上直接崩溃 */
    if (!g_fb_dumped) {
                FILE *pf;
                size_t _i;
                unsigned _r = (g_fb_clear >> 16) & 0xFFu, _gc = (g_fb_clear >> 8) & 0xFFu,
                         _b = g_fb_clear & 0xFFu;
                for (_i = 0; _i < sizeof(g_fb); _i += 3) {
                    g_fb[_i] = (unsigned char)_r;
                    g_fb[_i + 1] = (unsigned char)_gc;
                    g_fb[_i + 2] = (unsigned char)_b;
                }
                pf = fopen("F:\\vita_build\\out\\frame0.ppm", "wb");
                if (pf) {
                    fprintf(pf, "P6\n%d %d\n255\n", 640, 480);
                    fwrite(g_fb, 1, sizeof(g_fb), pf);
                    fclose(pf);
                    g_fb_dumped = 1;
                    fprintf(stderr, "[frame] dumped 640x480 PPM clear=0x%06X clears=%u\n",
                            g_fb_clear, g_clear_n);
                }
            }
#endif
            /* 注意：不要改这里的弹栈字节数。试过按 4 参数弹 20，结果 ESP 立刻被
             * 破坏（[guard] ESP src 0 bad），流程倒退。保持默认的 4+4。*/
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
        }
        uint32_t a1v = RD32(g, g->r[4] + 8);
        /* 注意：曾经按 this 指针把纹理方法（3/13/14/15/16）全部单独分流，
         * 但游戏会把纹理对象当 device 用（日志里 DEV[57] this=0x2FE00200），
         * SetRenderState 这类 3 参数方法被吞掉后只弹 8 字节 → ESP 崩、流程倒退。
         * 现在只拦截纹理**独占**的方法号（13~16），其它一律放行给 Device 分支。*/
        { uint32_t _ths = RD32(g, g->r[4] + 4);
          if (_ths >= HLE_COM_OBJ_BASE + 0x10000u && _ths < HLE_COM_OBJ_BASE + 0x20000u) {
              extern uint32_t hle_heap_alloc(uint32_t);
              if (m == 13u) {             /* GetLevelCount -> 1 */
                  g->r[0] = 1; g->r[4] += 4u + 4u; return 1; }
              if (m == 14u) {             /* GetLevelDesc(level, pDesc) */
                  uint32_t p = RD32(g, g->r[4] + 12);
                  if (p && p + 32u < g->mem_size) {
                      memset(X86PTR2(g, p), 0, 32);
                      WR32(g, p + 0u, 21u);   /* D3DFMT_A8R8G8B8 */
                      WR32(g, p + 4u, 5u);    /* D3DRTYPE_TEXTURE */
                      WR32(g, p + 12u, 1u);   /* D3DPOOL_DEFAULT */
                      { uint32_t _w2, _h2; tex_get_size(g, _ths, &_w2, &_h2);
                        WR32(g, p + 24u, _w2);  /* Width */
                        WR32(g, p + 28u, _h2); }/* Height */
                  }
                  g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
              if (m == 15u) {             /* Lock / LockRect */
                  uint32_t p = RD32(g, g->r[4] + 12);
                  uint32_t _tw2 = 64u, _th2 = 64u;
                  uint32_t need, _buf;
                  extern uint32_t hle_heap_alloc(uint32_t);
                  /* 顶点缓冲池（0x3FE20000 起）：Lock 返回顶点数组 */
                  if (_ths >= HLE_COM_OBJ_BASE + 0x20000u && _ths < HLE_COM_OBJ_BASE + 0x30000u) {
                      uint32_t _len = RD32(g, _ths + 0x38u);
                      uint32_t _pp = RD32(g, g->r[4] + 8u);
                      if (_len < 0x1000u) _len = 0x1000u;
                      if (_len > 0x400000u) _len = 0x400000u;
                      _buf = RD32(g, _ths + 0x34u);
                      if (!_buf) { _buf = hle_heap_alloc(_len); if (_buf) WR32(g, _ths + 0x34u, _buf); }
                      if (_pp) WR32(g, _pp, _buf);
                      g_cur_vb = _ths;
                      g->r[0] = 0; g->r[4] += 4u + 5u * 4u; return 1;
                  }
                  tex_get_size(g, _ths, &_tw2, &_th2);
                  need = _tw2 * _th2 * 4u;
                  if (need < 0x1000u) need = 0x1000u;
                  if (need > 0x400000u) need = 0x400000u;
                  /* TEXTEX：每张纹理拥有自己的像素缓冲（obj+0x34）。
                   * 之前所有纹理共用一块，纹理采样时内容必然错乱。*/
                  _buf = RD32(g, _ths + 0x34u);
                  if (!_buf) {
                      _buf = hle_heap_alloc(need);
                      if (_buf) WR32(g, _ths + 0x34u, _buf);
                      /* TEX_MEASURE: 统计纹理缓冲累计占用 */
                      { static unsigned long _tb = 0; static unsigned _tn = 0;
                        _tb += need; _tn++;
                        if ((_tn % 20u) == 0u)
                            fprintf(stderr, "[texmem] %u 张累计 %.1f MB\n",
                                    _tn, _tb / 1048576.0); }
                  }
                  /* GAME_FB_TRACK: 640x480 的锁定表面 = 游戏后缓冲 */
                  if (_buf && _tw2 == 640u && _th2 == 480u && g_game_fb != _buf) {
                      g_game_fb = _buf;
                      fprintf(stderr, "[gamefb] 后缓冲 = 0x%08X\n", _buf);
                  }
                  if (p && p + 16u < g->mem_size) {
                      memset(X86PTR2(g, p), 0, 16);
                      WR32(g, p + 0u, _tw2 * 4u);       /* Pitch（按该纹理自己的宽度）*/
                      WR32(g, p + 4u, _buf);            /* pBits */
                  }
                  g->r[0] = 0; g->r[4] += 4u + 5u * 4u; return 1; }
              if (m == 16u) {             /* UnlockRect(level) */
                  g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
          } }
        if (m == 81u || m == 83u) {   /* DrawPrimitive / DrawPrimitiveUP：只统计，弹栈同默认 */
            uint32_t _pc = RD32(g, g->r[4] + 4 + 3 * 4);
            g_draw_n++;
            if (_pc < 0x10000u) g_draw_prim_n += _pc;
            /* RASTER_UP：DrawPrimitiveUP 的顶点数据直接在栈参数里，可以立刻光栅化。 */
            { uint32_t _pc2 = RD32(g, g->r[4] + 12u);   /* 图元数 */
              uint32_t _vd  = RD32(g, g->r[4] + 16u);   /* 顶点数据 */
              uint32_t _vs  = RD32(g, g->r[4] + 20u);   /* 顶点步长 */
    if (m == 83u && _pc2 && _vd && _vs >= 12u && _vs <= 128u && _pc2 <= 4096u &&
                _vd >= 0x1000u && (uint64_t)_vd + (uint64_t)_pc2 * 3u * _vs < (uint64_t)g->mem_size) {
                uint32_t t;
                for (t = 0; t < _pc2; t++) {
                    uint32_t v0 = _vd + t * 3u * _vs;
                    float x0 = rf32(g, v0),             y0 = rf32(g, v0 + 4u);
                    float x1 = rf32(g, v0 + _vs),       y1 = rf32(g, v0 + _vs + 4u);
                    float x2 = rf32(g, v0 + 2u * _vs),  y2 = rf32(g, v0 + 2u * _vs + 4u);
                    unsigned char cr = 255, cg = 255, cb = 255;
                    if (_vs >= 20u) {
                        uint32_t col = RD32(g, v0 + 16u);
                        cb = (unsigned char)(col & 0xFFu);
                        cg = (unsigned char)((col >> 8) & 0xFFu);
                        cr = (unsigned char)((col >> 16) & 0xFFu);
                    } else {
                        /* 未预变换：[-1,1] → 屏幕（按 640x480）*/
                        x0 = (x0 + 1.0f) * 320.0f; y0 = (1.0f - y0) * 240.0f;
                        x1 = (x1 + 1.0f) * 320.0f; y1 = (1.0f - y1) * 240.0f;
                        x2 = (x2 + 1.0f) * 320.0f; y2 = (1.0f - y2) * 240.0f;
                    }
                    raster_tri(g_fb, 640, 480, x0, y0, x1, y1, x2, y2, cr, cg, cb);
                }
                g_raster_tris += _pc2;
            } }
            /* RASTER_VB：DrawPrimitive 用当前绑定的顶点缓冲 */
            if (m == 81u && g_cur_vb) {
                raster_vb_draw(g, RD32(g, g->r[4] + 8u), RD32(g, g->r[4] + 12u));
            }
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
        }   
        if (m == 82u || m == 84u) {   /* DrawIndexedPrimitive(UP)：统计 + UP 版本光栅化 */
            uint32_t _pc = RD32(g, g->r[4] + 4 + 6 * 4);
            g_draw_n++;
            if (_pc < 0x10000u) g_draw_prim_n += _pc;
            /* RASTER_IDX：DrawIndexedPrimitiveUP 的参数布局
             *   +20 图元数  +24 索引数组  +28 索引格式  +32 顶点数据  +36 顶点步长 */
            if (m == 84u) {
                raster_idx_draw(g,
                                RD32(g, g->r[4] + 20u),   /* 图元数 */
                                RD32(g, g->r[4] + 24u),   /* 索引数组 */
                                RD32(g, g->r[4] + 28u),   /* 索引格式 */
                                RD32(g, g->r[4] + 32u),   /* 顶点数据 */
                                RD32(g, g->r[4] + 36u));  /* 顶点步长 */
            }
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
        }
        if (m == 43u) {   /* Clear：记录颜色/次数/调用点，弹栈保持默认的 4+4（改过会崩）*/
            g_fb_clear = RD32(g, g->r[4] + 4 + 4 * 4) & 0xFFFFFFu;
            g_clear_n++;
            { extern uint32_t g_x86_insn; static unsigned _cn = 0;
              if (_cn < 6) { _cn++;
                  fprintf(stderr, "[clear] site=0x%08X color=0x%06X this=0x%08X n=%u\n",
                          g_x86_insn, g_fb_clear, RD32(g, g->r[4] + 4), g_clear_n); } }
            /* SCENEFIX 实验记录：0x432C6B 用字节 [0x76E652] 决定这一帧走哪条路——
             * 非 0 → 只调用 0x40DAE0（设渲染目标 + Clear）；等于 0 → 调用 0x432B40（真实场景渲染）。
             * 试过在这里强写 0：游戏确实改走渲染分支，但立刻掉进资源加载循环
             * （0x4C02B0/0x4150C0 热点），再也出不了帧。说明该标志其实是
             * "资源已就绪"，根因仍在资源管理器。已回退。*/
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
        }
        if (m == 14u) {   /* 兼容：非纹理对象的 14 号方法，返回 S_OK 并弹 8 */
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
        if (m == 15u) { g->r[0] = 0; g->r[4] += 4u + 5u * 4u; return 1; }
        if (m == 16u) { g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
        if (m == 7u && a1v) {   /* GetDeviceCaps(DeviceType, pCaps) */
            uint32_t p = a1v;
            memset(X86PTR2(g, p), 0, 256);
            WR32(g, p + 0u, 1u);        /* DeviceType = HAL */
            WR32(g, p + 8u, 0x00100000u); /* Caps */
            WR32(g, p + 28u, 0x001F0000u);/* DevCaps */
            WR32(g, p + 60u, 0x00030078u);/* TextureCaps */
            WR32(g, p + 64u, 0x000F0000u);/* TextureFilterCaps */
            WR32(g, p + 76u, 0x00000F00u);/* TextureAddressCaps */
            WR32(g, p + 88u, 2048u);     /* MaxTextureWidth */
            WR32(g, p + 92u, 2048u);     /* MaxTextureHeight */
            WR32(g, p + 100u, 8192u);    /* MaxTextureRepeat */
            WR32(g, p + 104u, 1u);       /* MaxTextureAspectRatio */
            WR32(g, p + 108u, 16u);      /* MaxAnisotropy */
            WR32(g, p + 136u, 0x000001FFu);/* StencilCaps */
            WR32(g, p + 140u, 0x000000FFu);/* FVFCaps */
            WR32(g, p + 148u, 8u);       /* MaxTextureBlendStages */
            WR32(g, p + 152u, 8u);       /* MaxSimultaneousTextures */
            WR32(g, p + 156u, 0x0000007Bu);/* VertexProcessingCaps */
            WR32(g, p + 160u, 8u);       /* MaxActiveLights */
            fprintf(stderr, "[d3d] DEV[7] GetDeviceCaps -> filled\n");
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
        }
        /* TEXCREATE：CreateTexture 必须写出纹理对象，否则游戏会反复重试导致内存耗尽 */
        if (m == 23u) {             /* IDirect3DDevice9::CreateTexture */
            uint32_t ppTex = RD32(g, g->r[4] + 4 + 7 * 4);   /* 第 7 个参数 */
            if (ppTex) WR32(g, ppTex, tex_obj_alloc(g));
            g_tex_n++;
            if (g_tex_n <= 20)
                fprintf(stderr, "[d3d] DEV[23] CreateTexture -> tex 0x%08X (#%d)\n",
                        HLE_COM_OBJ_BASE + 0x200u, g_tex_n);
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1;
        }
        /* DEV[67]：游戏高频调用（290 次/帧级），4 个参数，stdcall 需弹 4 + 16 = 20 字节。
         * 默认只弹 8 会导致 ESP 每帧下降、最终撞栈保护。*/
        if (m == 67u) { g->r[0] = 0; g->r[4] += 4u + 4u * 4u; return 1; }
        if (m == 26u) {             /* CreateVertexBuffer：返回带 vtable 的顶点缓冲对象 */
            static uint32_t _vn = 0;
            uint32_t obj = HLE_COM_OBJ_BASE + 0x20000u + (_vn % 256u) * 0x40u;
            uint32_t pp = RD32(g, g->r[4] + 4 + 5 * 4);
            uint32_t len = RD32(g, g->r[4] + 8u);
            _vn++;
            if (obj + 0x40u < g->mem_size) {
                WR32(g, obj, HLE_COM_VT_BASE + 0x400u);
                WR32(g, obj + 0x38u, len);
            }
            if (pp) WR32(g, pp, obj);
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
        if (m == 27u) {             /* CreateIndexBuffer */
            uint32_t pp = RD32(g, g->r[4] + 4 + 5 * 4);
            if (pp) WR32(g, pp, HLE_COM_OBJ_BASE + 0x300u);
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
        if (m == 4u) {              /* GetAvailableTextureMem */
            g->r[0] = 0x08000000u; g->r[4] += 4u + 4u; return 1; }
        if (m == 6u) {              /* GetDirect3D */
            uint32_t pp = RD32(g, g->r[4] + 8);
            if (pp) WR32(g, pp, HLE_COM_OBJ_BASE);
            g->r[0] = 0; g->r[4] += 4u + 4u; return 1; }
    }
    g->r[0] = 0;                 /* S_OK */
    g->r[4] += 4u + 4u;          /* 弹返回地址 + this（其余按 cdecl 由调用方清）*/
    return 1;

    { static unsigned _uk2 = 0;   /* UNKID2_PROBE */
      if (_uk2 < 16u) { _uk2++;
          fprintf(stderr, "[unkid2] idx=%u esp=0x%08X insn=0x%08X\n", idx, g->r[4], g_x86_insn); } }
    g->r[4] += 4u + 4u;   /* 默认弹 1 个参数，避免 ESP 漂移 */
    g->r[0] = 0;
}
/* THREADQ: 协作式线程队列。真实 Windows 的 CreateThread 是异步的，
 * 游戏依赖这一点做文件读取。这里只入队，由 hle_thread_pump 逐个执行。*/
static uint32_t g_q_start[256];
static uint32_t g_q_param[256];
static int g_q_n = 0;
static int g_q_head = 0;
static int g_q_running = 0;
extern volatile int g_xc_phase;
void hle_thread_pump(X86Guest *g) {
    g_xc_phase = 4;
    uint32_t _sp;
    if (g_q_running) return;
    if (g_q_head >= g_q_n) {
        /* 队列排空：重置，下次 CreateThread 从 0 重新入队。
         * 不重置的话 g_q_n 会永久停在 256，后续线程全部被丢弃。*/
        if (g_q_n > 0) { g_q_n = 0; g_q_head = 0; }
        return;
    }
    g_q_running = 1;
    _sp = g->r[4];
    /* CTXSWITCH：线程体是一次真正的上下文切换，必须保存/恢复全部寄存器。
     * 之前只恢复 ESP，结果被调线程会覆盖调用者的 EDI/EBX/ESI/EBP——
     * 实测后果：包构造器调用读出线程后 EDI 变成 0，
     * 紧接着 `CMP [EDI+0x20],0x34` 判定失败，9 个包全部挂载失败（pkgs=0）。*/
    { uint32_t _ctx[8]; int _ci;
      for (_ci = 0; _ci < 8; _ci++) _ctx[_ci] = g->r[_ci];
      g->r[4] -= 4; WR32(g, g->r[4], g_q_param[g_q_head]);
      g->r[4] -= 4; WR32(g, g->r[4], 0xDEADBEEFu);
      g->r[4] -= 4; WR32(g, g->r[4], 0x00414180u);
      { static unsigned _n = 0; if (_n < 20) fprintf(stderr, "[thread] run #%u start=0x%08X\n", _n+1, g_q_start[g_q_head]); _n++; }
      g_xc_phase = 5;
      x86_call(g, g_q_start[g_q_head]);
      g_xc_phase = 6;
      for (_ci = 0; _ci < 8; _ci++) g->r[_ci] = _ctx[_ci];
      g->r[4] = _sp;
    }
    g_q_head++;
    g_q_running = 0;
}

/* Guest thread 0x414180. File handles and guest memory sources can both
 * have a high-segment destination. Never join disjoint host allocations. */
static uint32_t mb_async_read(X86Guest *g, uint32_t pm, uint32_t *buffer, uint32_t len)
{
    extern uint32_t hle_file_read(uint32_t, unsigned char *, uint32_t);
    extern uint32_t hle_heap_size(uint32_t);
    extern uint32_t hle_heap_alloc_noreuse(uint32_t);
    uint32_t h = RD32(g,pm), got = 0, off = 0, left = 0;
    unsigned char *dst, *src = NULL;
    WR32(g,pm+0x20u,0);
    if (!len || len > 0x04000000u) return 0;
    if (h == 0xffffffffu) {
        uint32_t base = RD32(g,pm+4u);
        off = RD32(g,pm+0x10u);
        left = RD32(g,pm+0x24u);
        if (!base || (uint64_t)base+off+len > 0x100000000ull) return 0;
        uint32_t size = hle_heap_size(base);
        if (size && (uint64_t)off+len > size) return 0;
        src = mb_span(g,base+off,len);
        if (!src) return 0;
    }
    int owned = !*buffer;
    if (owned) {
        *buffer = hle_heap_alloc_noreuse(len+16u);
        WR32(g,pm+0x30u,*buffer);
    }
    dst = mb_span(g,*buffer,len);
    if (!dst) return 0;
    uint32_t capacity = hle_heap_size(*buffer);
    if (capacity && capacity < len) return 0;
    if (src) {
        memmove(dst,src,len);
        got = len;
        WR32(g,pm+0x10u,off+got);
        WR32(g,pm+0x24u,left > got ? left-got : 0u);
    } else {
        got = hle_file_read(h,dst,len);
        if (got > len) got = 0;
        if (got < len) memset(dst+got,0,len-got);
    }
    if (owned) memset(dst+len,0,16u);
    WR32(g,pm+0x20u,got);
    return got;
}

void hle_init(X86Guest *g) {
    /* HEAPGUEST_FIX: 之前从未调用 hle_heap_set_guest，导致堆在 free 时读不到
     * 块头（g_heap_g == NULL），sz 恒为默认 64 字节 —— 于是所有大块都以
     * "64 字节"身份进入自由链表，永远无法复用，内存只增不减。
     * 这是"4.97MB 块从不释放"的真正原因。 */
    { extern void hle_heap_set_guest(X86Guest *); hle_heap_set_guest(g); }
    int i;
#ifndef __vita__
    { const char *_st = getenv("MB_SELFTEST");
      if (_st && _st[0] == '1') { hle_selftest(); hle_selftest_up(g); hle_selftest_tex(g); hle_selftest_idx(g); hle_selftest_vb(g); hle_selftest_alpha(g); } }
#endif
    /* CFG_RESET: 每次启动删除 NetConnect.dat，消除跨运行状态漂移（见 hle_file.c）*/
    /* R1 shares the original data. Leave the user configuration intact. */
    com_init(g);
    /* MAKEGOBJ：实测 [0x767448]（游戏的全局渲染对象）从来没有被赋值——
     * 全部 55 处引用都是读，没有任何写入点，渲染器因此拿到 EDI=0。
     * 这里按需主动构造一个最小对象并挂上去，用来验证
     * 「对象存在 → 渲染器能否正常提交精灵」。
     * 字段依据：+0x28 = 纹理（0x432E8E 读取）、+0x2C = 第二纹理、
     * +0x60 起始被当作另一个子结构传给 0x51B078。*/
    { const char *_mo = getenv("MB_MAKEGOBJ");
      if (_mo && _mo[0] == '1') {
          extern uint32_t hle_heap_alloc(uint32_t);
          uint32_t _obj = hle_heap_alloc(0x100u);
          uint32_t _tx = 0;
          if (_obj) {
              int _k;
              for (_k = 0; _k < 0x100; _k++) WR8(g, _obj + (uint32_t)_k, 0);
              g_texprobe_g = g;
              _tx = hle_tex_obj_probe();
              WR32(g, _obj + 0x28u, _tx);
              WR32(g, _obj + 0x2Cu, _tx);
              WR32(g, 0x00767448u, _obj);
              fprintf(stderr, "[makegobj] obj=0x%08X tex=0x%08X -> [0x767448]\n", _obj, _tx);
          }
      } }
    /* 注意：客体代码是**翻译成 C 后编译**的（funcs_*.c），不是从 g_mem 解释执行，
     * 因此对 g_mem 里指令字节的修改不会影响行为。要改逻辑必须改翻译后的 C。
     * （曾尝试在此处写 E9 补丁到 0x4166B1，实测完全无效。）*/
    for (i = 0; i < HLE_COUNT; i++)
        WR32(g, g_iat_slot[i], HLE_BASE + (uint32_t)i * HLE_STEP);
}

/* IATGUARD: 游戏的反调试代码会把窗口句柄写进某些 IAT 槽，导致后续调用目标
 * 变成 HWND（堆地址），x86_call 找不到目标就崩溃。
 * 单独保存一份原始值，检测到污染就恢复。 */
void hle_iat_guard(X86Guest *g) {
    static int inited = 0;
    static uint32_t saved[HLE_COUNT];
    int i, fixed = 0;
    if (!inited) {
        for (i = 0; i < HLE_COUNT; i++)
            saved[i] = HLE_BASE + (uint32_t)i * HLE_STEP;
        inited = 1;
        return;
    }
    for (i = 0; i < HLE_COUNT; i++) {
        uint32_t cur = RD32(g, g_iat_slot[i]);
        if (cur != saved[i]) {
            WR32(g, g_iat_slot[i], saved[i]);
            if (fixed < 4) {
                fprintf(stderr, "[iat] 恢复槽 0x%08X: 0x%08X -> 0x%08X\n",
                        g_iat_slot[i], cur, saved[i]);
                fixed++;
            }
        }
    }
}

/* IATFAST: 只检查已知会被反调试污染的槽（每次调用都调用，开销极小）。
 * 游戏把窗口句柄写进 PeekMessageA 等槽后，调用目标会变成堆地址导致崩溃。*/
uint32_t g_iat_slot_expect[8] = {
    0x10000000u, 0x10000010u, 0x10000020u, 0x10000030u,
    0x10000040u, 0x10000050u, 0x10000060u, 0x10000070u
};
void hle_rdata_scan(const char *tag);
/* Check the fixed hot import slots with one common range guard. */
static inline unsigned import87(const uint8_t *p){
    unsigned x;memcpy(&x,p,4);return x;
}
static inline int live_slots87(X86Guest *g){
    const uint8_t *m=g->mem;
    if(m && !g->mem_base && g->mem_size>=0x76e7d8u)
        return import87(m+0x5544e8u) && import87(m+0x76e7d4u) &&
            import87(m+0x51b238u)==0x10000770u && import87(m+0x51b29cu)==0x10000900u &&
            import87(m+0x51b2e4u)==0x10000a20u;
    return RD32(g,0x5544e8u) && RD32(g,0x76e7d4u) &&
        RD32(g,0x51b238u)==0x10000770u && RD32(g,0x51b29cu)==0x10000900u &&
        RD32(g,0x51b2e4u)==0x10000a20u;
}
void hle_iat_fast(X86Guest *g) {
    /* RSCAN_TRIGGER: sample .rdata at guest-call milestones. */
    { static unsigned long _rc = 0; _rc++;
      /* RDATA_GUARD_TRIGGER */
      if (_rc == 1u) hle_rdata_snapshot();
      else {
          /* A menu frame may dispatch thousands of calls. Check the 192 KiB
           * snapshot once per display in active scenes, plus periodic checks
           * during long loading passes. Keep the hot slot fixes below. */
          extern int d9_frame_count;
          static int checked=-1;
          /* OPTION, story, results and pre-logo setup previously ran every
             cold probe on each call. Keep the live slots checked, and
             never defer the package table restore inside registration. */
          int packages45=(g_x86_insn-0x4db7f0u<0x1e10u);
          if(!packages45 && (d9_frame_count>0 || (_rc>500u && RD32(g,0x55d1d0u)<=25u))) {
              if(checked!=d9_frame_count || !(_rc&8191u)){
                  checked=d9_frame_count;
                  hle_rdata_guard();
              }else if((_rc&63u) && live_slots87(g)){
                  /* Check the window and renderer slots every time. Full
                     package/diagnostic probes are amortized across a batch. */
                  return;
              }
          }else if((_rc % 500u)==0u)hle_rdata_guard();
      }
      }
    /* FLAGWATCH：0x76E652 是"场景/加载忙"标志，实测从 0 变成 95 后不再变化，
     * 导致 0x41E0CB/0x428470/0x432C6B/0x432E3C 这些检查永远走"忙"分支。
     * 这里在每个调用边界采样一次（廉价），把变化精确归因到刚执行的那条指令。*/
    /* NAMESLOT_KEEP: the 9 package names live at 0x535914..0x535974 (12 bytes
     * apart) and are constant in the exe:
     *   ./0008.p ./0003.p ./0005.p ./0002.p ./0007.p ./0000.p ./0004.p
     *   ./0006.p ./0001.p
     * The game clears them after registering (consume-once), but the package
     * registrar 0x4DB7F0 re-reads them while recursing -- with the slots zero
     * it retries forever (~18k opens/200s). Restore any that got zeroed. */
    { static const char names[9][12] = {
        "./0008.p","./0003.p","./0005.p","./0002.p","./0007.p",
        "./0000.p","./0004.p","./0006.p","./0001.p" };
      uint8_t *slots=X86PTR(g,0x00535914u,sizeof(names));
      if(slots) for(unsigned k=0;k<9;k++){
          /* Copy the 8 characters and NUL only, keep the original padding. */
          if(memcmp(slots+12*k,names[k],9))memcpy(slots+12*k,names[k],9);
      }
    }
    /* OBJ_WATCH_5544E8: 0x410000 does MOV EAX,[0x5544E8]; MOV ECX,[EAX];
     * MOV EAX,[ECX+0xC]; CALL EAX -> with a bad object this calls garbage
     * (observed targets: 0x0B14FBD0, 0x009FF690, 0x100). Watch the object
     * and its vtable. */
    /* LATEOBJ_KEEP: 我们的 hle_late_obj 建好渲染器接口对象后，
     * 游戏的 0x40FF50 会立刻把 [0x5544E8] 清零（它自己从不创建）。
     * 之后的代码读到 0 就是空对象 -> CALL [0+0xC] 跳飞。
     * 这里在每次调度时检查：一旦被清零就重建，保证始终可用。 */
    { extern uint32_t hle_late_obj(X86Guest *g);
      static unsigned _lk = 0;
      if (RD32(g, 0x005544E8u) == 0u) {
          uint32_t _nv = hle_late_obj(g);
          if (_nv && _lk < 6u) { _lk++;
              fprintf(stderr, "[latekeep] 重建渲染器接口 -> 0x%08X\n", _nv); } } }
    { static uint32_t _o8 = 0xFFFFFFFFu; static unsigned _on8 = 0;
      uint32_t _ov = RD32(g, 0x005544E8u);
      if (_ov != _o8) {
          if (_on8 < 10) { _on8++;
              uint32_t _vt = (_ov > 0x1000u && _ov < g->mem_size) ? RD32(g, _ov) : 0u;
              fprintf(stderr, "[obj5544e8] 0x%08X -> 0x%08X vtable=0x%08X slot3=0x%08X\n",
                      _o8, _ov, _vt, (_vt > 0x1000u && _vt < g->mem_size) ? RD32(g, _vt + 0xCu) : 0u); }
          _o8 = _ov; } }
    /* VTCHECK: 检查渲染器对象 0x2FE10000 的 vtable 是否正确。
     * 0x432B40 期望 MOV EDX,[EAX]; MOV EAX,[EDX+0x94]; CALL EAX，
     * 但 DEV[37] 从未出现在日志里 → vtable 可能为 0。*/
    { static unsigned char _vc = 0;
      uint32_t _ro = RD32(g, 0x0076E7D4u);
      if (!_vc && _ro) {
          _vc = 1;
          fprintf(stderr, "[vtcheck] 0x76E7D4=0x%08X vtable=0x%08X slot37=0x%08X\n",
                  _ro, RD32(g, _ro), RD32(g, RD32(g, _ro) + 0x94u));
      } }
    /* GATEWATCH：确认进入主循环前的两个门槛函数与循环函数是否被执行。*/
    { static unsigned char _g1 = 0, _g2 = 0, _g3 = 0;
      if (!_g1 && g_x86_cur == 0x0048E920u) { _g1 = 1; fprintf(stderr, "[gate] 进入 0x48E920\n"); }
      if (!_g2 && g_x86_cur == 0x0040D2B0u) { _g2 = 1; fprintf(stderr, "[gate] 进入 0x40D2B0\n"); }
      if (!_g3 && g_x86_cur == 0x0040D310u) { _g3 = 1; fprintf(stderr, "[gate] 进入 0x40D310（消息循环）\n"); }
    }
    /* MSGSLOT_FIX：实测 PeekMessageA 完全没被调用（计数器 0），
     * 说明它的 IAT 槽 0x51B238 也像 ShowCursor 那样被清成了 0，
     * 于是 `CALL EDI` 落到地址 0、被 NULLVT 吞掉 —— 主循环看不见消息，
     * 帧函数因此只在极少数情况下被调用。这里修复三个消息相关槽。*/
    { uint32_t _m1 = RD32(g, 0x0051B238u);
      uint32_t _m2 = RD32(g, 0x0051B29Cu);
      uint32_t _m3 = RD32(g, 0x0051B2E4u);
      static unsigned _ms = 0;
      if (_m1 != 0x10000770u) { WR32(g, 0x0051B238u, 0x10000770u);
          if (_ms < 4) { _ms++; fprintf(stderr, "[msgslot] 修复 PeekMessageA: 0x%08X\n", _m1); } }
      if (_m2 != 0x10000900u) { WR32(g, 0x0051B29Cu, 0x10000900u);
          if (_ms < 4) { _ms++; fprintf(stderr, "[msgslot] 修复 TranslateMessage: 0x%08X\n", _m2); } }
      if (_m3 != 0x10000A20u) { WR32(g, 0x0051B2E4u, 0x10000A20u);
          if (_ms < 4) { _ms++; fprintf(stderr, "[msgslot] 修复 DispatchMessageA: 0x%08X\n", _m3); } } }
    /* RUNFLAG_FORCE：主循环 0x40D347 处 `CMP byte [0x76E650],0; JZ 退出`，
     * 该标志由 WinMain 里 `CALL 0x4C8170` 的返回值决定；为 0 时循环立刻
     * DestroyWindow 并退出（实测帧函数因此只被调用一次）。
     * 这里在初始化阶段之后把它强制置 1，让循环持续运行。*/
    { uint32_t _bump3 = 0;
      { extern uint32_t g_heap_bump_fast; _bump3 = g_heap_bump_fast; }
      if (_bump3 > 0x08000000u && RD8(g, 0x0076E650u) == 0u) {
          static unsigned _rf = 0;
          WR8(g, 0x0076E650u, 1u);
          if (_rf < 4) { _rf++;
              fprintf(stderr, "[runflag] 强制 0x76E650=1 (insn=0x%08X)\n", g_x86_insn); }
      } }
    /* RENDKEEP2: [r32b40] shows the real render function 0x432B40 sees
     * [0x76E7D4] == 0 every time, so it bails before any device call.
     * Yet [vtcheck] proved the object exists (0x2FE10000). So the game
     * zeroes it after creation. Remember the last non-zero value and
     * restore it, exactly like RENDKEEP does for 0x767448. */
    /* KEEPS_DISABLED: 0x76E7D4 is a SHARED scratch slot reused by many
     * subsystems (observed values: 0x2FE10000, 0x76E7F4, 0x1854F530, 3,
     * 0x413EEB, 0x10000130). Forcing a value here corrupts other users and
     * produced 49k calls into a data address. Disabled. */
    /* RENDKEEP2_BACK: re-enabled now that the late interface object exists;
     * the vtable guard keeps us from resurrecting a reused pointer. */
    /* DEVICE_GLOBAL_FIX: MeltyLib 的 Address.h 明确标注
     *   ADDR_D3DX9_DEVICE = 0x76E7D4
     * 即这是【D3D9 设备指针】的全局槽，不是"共享暂存"。
     * 之前我们把它当成复用槽而放弃，导致 0x432B40 每次都因设备为空直接返回。
     * 这里：为空时填入我们的假设备对象。 */
    { static unsigned _dg = 0;
      /* VITA_GUARD: 必须确认客体内存已经映射到该地址，否则 X86PTR2 返回 NULL，
       * 解引用会直接崩（Vita 上表现为启动 C2-12828-1）。 */
      /* DEVOFF：0x4BEFC0 一开头就 `cmp [0x76E7D4],0 / jne 返回0`，
       * 我们抢先填了假设备，游戏就认为"已创建过"，CreateDevice 直接失败。
       * 关掉它，让游戏自己走真正的创建流程。*/
      if (0 && g && g->mem_size > 0x00780000u &&
          !RD32(g, 0x0076E7D4u)) {
          uint32_t _dev = HLE_COM_OBJ_BASE + 0x100u;
          if (_dev < g->mem_size) {
              WR32(g, 0x0076E7D4u, _dev);
              if (_dg < 4) { _dg++;
                  fprintf(stderr, "[devglobal] 0x76E7D4 为空 -> 填入假设备 0x%08X (insn=0x%08X)\n",
                          _dev, g_x86_insn); }
          }
      } }
    { static uint32_t _rk2 = 0; static unsigned _rn2 = 0; {
      uint32_t _v2 = RD32(g, 0x0076E7D4u);
      /* RENDKEEP2_HARDEN: only remember values that really look like our
       * COM object (first word == our vtable), otherwise we would keep
       * restoring a stale pointer that the game has since reused for a
       * string, which is exactly what produced 49k calls into 0x51B60C. */
      if (_v2 > 0x1000u && _v2 < g->mem_size && RD32(g, _v2) == 0x2FE01400u) _rk2 = _v2;
      else if (0 && !_v2 && _rk2) {   /* DEVOFF：同样关掉 */
          WR32(g, 0x0076E7D4u, _rk2);
          if (_rn2 < 4) { _rn2++;
              fprintf(stderr, "[rendkeep2] 恢复 0x76E7D4 = 0x%08X (insn=0x%08X)\n",
                      _rk2, g_x86_insn); }
      } } }
    /* RENDKEEP：实测渲染器初始化对象 0x767448 被创建后又被清成 0，
     * 导致 0x432B40 每次因「渲染器为空」直接返回、永不出帧。
     * 这里记住它最后一次的非零值，一旦被清零就恢复——
     * 用来验证「只要该对象非空，渲染就能继续」这一假设。*/
    /* KEEPS_DISABLED: 0x767448 is likewise a reused slot; forcing it is unsafe. */
    { static uint32_t _keep = 0; static unsigned _kn = 0; {
      uint32_t _cur = RD32(g, 0x00767448u);
      if (_cur > 0x1000u && _cur < g->mem_size) _keep = _cur;
      else if (!_cur && _keep) {
          WR32(g, 0x00767448u, _keep);
          if (_kn < 6) { _kn++;
              fprintf(stderr, "[rendkeep] 恢复 0x767448 = 0x%08X (insn=0x%08X)\n",
                      _keep, g_x86_insn); }
      } } }
    /* GLOB_WATCH_767448：0x4BEFC0 要求 [0x767448] 非空才继续创建渲染器；
     * 0x4BDAC0 还看它的 [+4] 字段。这里一并监视。*/
    { static uint32_t _g7 = 0xFFFFFFFFu; static unsigned _gn = 0;
      uint32_t _gv = RD32(g, 0x00767448u);
      if (_gv != _g7) {
          if (_gn < 12) { _gn++;
              fprintf(stderr, "[rendinit] 0x767448: 0x%08X -> 0x%08X insn=0x%08X cur=0x%08X\n",
                      _g7, _gv, g_x86_insn, g_x86_cur); }
          _g7 = _gv;
          if (_gv > 0x1000u && _gv < g->mem_size)
              fprintf(stderr, "[rendinit]   [+4]=0x%08X [+0]=0x%08X [+0x184]=0x%08X\n",
                      RD32(g, _gv + 4u), RD32(g, _gv), RD32(g, _gv + 0x184u));
      } }
    /* GLOB_WATCH_76E7D4：0x432B40 开头 `MOV EAX,[0x76E7D4]; TEST; JZ 退出`，
     * 即渲染器对象为空时直接返回、不产生任何 D3D 调用。
     * 这里监视它是否被赋值。*/
    { static uint32_t _r7 = 0xFFFFFFFFu; static unsigned _rn = 0;
      uint32_t _v7 = RD32(g, 0x0076E7D4u);
      if (_v7 != _r7) {
          if (_rn < 12) { _rn++;
              fprintf(stderr, "[rendobj] 0x76E7D4: 0x%08X -> 0x%08X insn=0x%08X cur=0x%08X\n",
                      _r7, _v7, g_x86_insn, g_x86_cur); }
          _r7 = _v7;
      } }
    { static int _fv = -1; static unsigned _fn = 0;
      int _v = (int)RD8(g, 0x0076E652u);
      if (_v != _fv) {
          if (_fn < 20) { _fn++;
              fprintf(stderr, "[flagwatch] 0x76E652: %d -> %d  insn=0x%08X cur=0x%08X\n",
                      _fv, _v, g_x86_insn, g_x86_cur); }
          _fv = _v;
      } }
    /* IATFAST_HOT：实测 0x51B030(GetLastError) / 0x51B038 会被写成堆指针
     * （例如 0x0A5F2054），导致 CRT 每秒几十次 CALL 0。
     * 在每次调用前顺手修复这两个槽，把污染窗口压到零。*/
    /* IATFAST_ALL6：实测被写坏的是 IAT 开头连续几个槽
     * （0x51B02C/030/034/038/03C/040），只修两个不够，
     * 而且修复时机依赖看门狗 → 行为不可重现。
     * 这里每次调用前把前 8 个槽全部对齐回跳板地址。*/
    /* SHOWCURSOR_SLOT：0x40DAC2 是反调试循环 `while (ShowCursor(FALSE) >= 0);`
     * 它把 IAT 槽 0x51B2A8（ShowCursor）读进 EDI 后反复 CALL。
     * 该槽被清成 0 → 每轮都 CALL 0，实测 120 秒内 2.16 亿次。
     * 它的期望值是跳板 0x10000930（索引 147）。*/
    { uint32_t _sc = RD32(g, 0x0051B2A8u);
      if (_sc != 0x10000930u) {
          static unsigned _scn = 0;
          if (_scn < 4) { _scn++; fprintf(stderr, "[showcursor] 0x51B2A8: 0x%08X -> 0x10000930\n", _sc); }
          WR32(g, 0x0051B2A8u, 0x10000930u);
      } }
    { extern uint32_t g_iat_slot_expect[8];
      int _ii;
      for (_ii = 0; _ii < 8; _ii++) {
          uint32_t _want = g_iat_slot_expect[_ii];
          uint32_t _addr = 0x0051B02Cu + (uint32_t)_ii * 4u;
          uint32_t _got = RD32(g, _addr);
          if (_got != _want) WR32(g, _addr, _want);
      } }
    { static unsigned _fx = 0;
      uint32_t _a = RD32(g, 0x0051B030u);
      uint32_t _b = RD32(g, 0x0051B038u);
      if (_a != 0x10000010u) {
          WR32(g, 0x0051B030u, 0x10000010u);
          if (_fx < 6) { _fx++; fprintf(stderr, "[iatfast] 修复 0x51B030: 0x%08X\n", _a); }
      }
      if (_b != 0x10000030u) {
          WR32(g, 0x0051B038u, 0x10000030u);
          if (_fx < 6) { _fx++; fprintf(stderr, "[iatfast] 修复 0x51B038: 0x%08X\n", _b); }
      } }
    static uint32_t saved_168 = 0, saved_16c = 0;
    g_texprobe_g = g;
    /* WATCH_GOBJ28：监视「游戏对象[+0x28]」（渲染器 blit 用的纹理指针）。
     * 这个 API 入口调用极其频繁，所以等于一个廉价的写观察点：
     * 一旦它的值发生变化，g_x86_insn 就指向刚刚写入它的那段代码。*/
    { static uint32_t _last = 0xFFFFFFFFu; static unsigned _n = 0;
      uint32_t _go = RD32(g, 0x767448u);
      uint32_t _v = _go ? RD32(g, _go + 0x28u) : 0u;
      if (_v != _last) {
          _last = _v;
          if (_n < 12) { _n++;
              fprintf(stderr, "[watch+28] gobj=0x%08X f28=0x%08X  at insn 0x%08X fn 0x%08X\n",
                      _go, _v, g_x86_insn, g_x86_cur); } } }
    /* WATCH_SCENEFLAG：0x76E652 决定 0x432C6B 走「只清屏」还是「真实场景渲染」。
     * 它若从未改变，说明游戏一直停在"屏幕关闭/加载中"状态。*/
    { static uint32_t _lb = 0xFFFFFFFFu; static unsigned _nb = 0;
      uint32_t _b = RD8(g, 0x0076E652u);
      if (_b != _lb) {
          _lb = _b;
          if (_nb < 12) { _nb++;
              fprintf(stderr, "[watchflag] 0x76E652 -> %u at insn 0x%08X fn 0x%08X\n",
                      _b, g_x86_insn, g_x86_cur); } } }
    /* WATCH_PKG：包容器 0x76E9C4 的 vector（+4 = begin，+8 = end）。
     * 条数 = (end-begin)/4。条数为 0 说明索引解析没成功；为 9 说明包挂载完成，
     * 问题就转移到"按名查询"环节。*/
    { static uint32_t _lp = 0xFFFFFFFFu; static unsigned _np = 0;
      uint32_t _b = RD32(g, 0x0076E9C8u);
      uint32_t _e = RD32(g, 0x0076E9CCu);
      uint32_t _c = (_e > _b) ? ((_e - _b) / 4u) : 0u;
      if (_c != _lp) {
          _lp = _c;
          if (_np < 12) { _np++;
              fprintf(stderr, "[watchpkg] pkgs=%u begin=0x%08X end=0x%08X at insn 0x%08X\n",
                      _c, _b, _e, g_x86_insn); } } }
      /* FORCE_APPINIT：用 MB_FORCEINIT 强制某些就绪位，
       * 用来验证「初始化完成」这个条件是否是主循环推进状态机的唯一前提。*/
    { static int _forced = -1, _forced_once = 0;
      if (_forced < 0) {
          const char *_e = getenv("MB_FORCEINIT");
          _forced = (_e && _e[0] == '1') ? 1 : ((_e && _e[0] == '2') ? 2 : 0);
          if (_forced) fprintf(stderr, "[forceinit] mode=%d\n", _forced);
      }
      /* 模式 2：只置 0x554536 bit7(0x80)。
       * 注意不能同时置 0x5545A7 bit7(0x40)——那会让主循环走"state=1"分支，
       * 永远到不了 0x40E3E2 的就绪判定（实测状态停在 0x100→0 循环）。
       * 0x40E3E2 成立时 0x40E3F8 会把主状态机置 2（初始化完成）。*/
      if (_forced == 2) {
          WR8(g, 0x00554536u, (unsigned char)(RD8(g, 0x00554536u) | 0x80u));
      }
      else if (_forced == 1 && !_forced_once) {
          _forced_once = 1;
          WR8(g, 0x005545A7u, (unsigned char)(RD8(g, 0x005545A7u) | 0x40u));
          fprintf(stderr, "[forceinit] 0x5545A7 |= 0x40 (once)\n");
      } }
    /* WATCH_APPFLAGS：0x5545A7 的 bit7(0x40) 是「初始化完成」类标志，
     * 主循环 0x40E3D1 用它决定是否把 0x76E690 推进到 1。
     * 这个字节在整个 TSV 里没有任何写入点 —— 若它也从不变化，
     * 就说明那个初始化步骤根本没被触发。*/
    { static uint32_t _lf = 0xFFFFFFFFu; static unsigned _nf = 0;
      uint32_t _f = RD8(g, 0x005545A7u);
      if (_f != _lf) {
          _lf = _f;
          if (_nf < 12) { _nf++;
              fprintf(stderr, "[watchapp] 0x5545A7 -> 0x%02X at insn 0x%08X fn 0x%08X\n",
                      _f, g_x86_insn, g_x86_cur); } } }
    { static uint32_t _ls = 0xFFFFFFFFu; static unsigned _ns = 0;
      uint32_t _s = RD32(g, 0x0076E690u);
      if (_s != _ls) {
          _ls = _s;
          if (_ns < 12) { _ns++;
              fprintf(stderr, "[watchstate] 0x76E690 -> 0x%X at insn 0x%08X fn 0x%08X\n",
                      _s, g_x86_insn, g_x86_cur); } } }
    /* ESPWATCH: 栈应该在 0x800000..0xA00000（启动时 0x009FFFEC）。
     * 一旦离开这个窗口，说明某处的 mov esp,ebp / SEH 还原写坏了 ESP，
     * 后续局部变量会落进 .data（0x76Exxx）覆盖游戏全局。 */
    { static int _logged = 0;
      uint32_t _sp = g->r[4];
      if (!_logged && (_sp < 0x00800000u || _sp > 0x00A00000u)) {
          _logged = 1;
          fprintf(stderr, "[esp-bad] esp=0x%08X insn=0x%08X fn=0x%08X\n",
                  _sp, g_x86_insn, g_x86_cur);
      } }
    if (!saved_168) { saved_168 = RD32(g, 0x51B168u); saved_16c = RD32(g, 0x51B16Cu);
        if (!saved_168) { saved_168 = 0x100004F0u; saved_16c = 0x10000500u; } }
    if (RD32(g, 0x51B168u) != saved_168) WR32(g, 0x51B168u, saved_168);
    if (RD32(g, 0x51B16Cu) != saved_16c) WR32(g, 0x51B16Cu, saved_16c);
    { static uint32_t s54 = 0, s58 = 0, s5c = 0;
      if (!s54) { s54 = RD32(g, 0x51B054u); s58 = RD32(g, 0x51B058u); s5c = RD32(g, 0x51B05Cu); }
      if (s54 && RD32(g, 0x51B054u) != s54) WR32(g, 0x51B054u, s54);
      if (s58 && RD32(g, 0x51B058u) != s58) WR32(g, 0x51B058u, s58);
      if (s5c && RD32(g, 0x51B05Cu) != s5c) WR32(g, 0x51B05Cu, s5c);
      { static unsigned _n = 0; if (_n < 4) { _n++;
          fprintf(stderr, "[iat54] 0x51B054=0x%08X 0x51B058=0x%08X 0x51B05C=0x%08X\n",
                  RD32(g, 0x51B054u), RD32(g, 0x51B058u), RD32(g, 0x51B05Cu)); } } }
}
void hle_dump_stats(void);
/* IMPSAMPLE */
static unsigned g_imp_recent[256];
static unsigned g_imp_calls = 0u;
void hle_dump_recent_imports(void)
{
    int _r, _i, _k, _n = 0;
    unsigned _used[256];
    for (_i = 0; _i < 256; _i++) if (g_imp_recent[_i]) _used[_n++] = (unsigned)_i;
    for (_r = 0; _r < 8 && _r < _n; _r++) {
        int _best = -1; unsigned _bc = 0;
        for (_k = 0; _k < _n; _k++) {
            unsigned _ix = _used[_k];
            if (g_imp_recent[_ix] > _bc) { _bc = g_imp_recent[_ix]; _best = (int)_ix; } }
        if (_best < 0) break;
        fprintf(stderr, "[impsample] %6u 次  %s\n", _bc, g_hle_name[_best]);
        g_imp_recent[_best] = 0;
    }
}

/* Fallback Win32 key queries use the same confirm/back and MBAC actions
 * as the P1 pad. Do not inject these into the shared DirectInput keyboard. */
static unsigned mb_virtual_buttons40(X86Guest *g){
    unsigned b=pf_buttons();
    if(RD32(g,0x55d1d0)!=1){
#ifdef MB_VITA
        extern unsigned mb_ui_pf109(unsigned);
        b=mb_ui_pf109(b);
#endif
        unsigned out=b&~(PF_BTN_CIRCLE|PF_BTN_CROSS|PF_BTN_TRIANGLE);
        if(b&PF_BTN_CIRCLE)out|=PF_BTN_CROSS;
        if(b&PF_BTN_CROSS)out|=PF_BTN_CIRCLE;
        return out;
    }
    unsigned out=b&~(PF_BTN_CIRCLE|PF_BTN_CROSS|PF_BTN_SQUARE|PF_BTN_TRIANGLE);
    if(b&(PF_BTN_SQUARE|PF_BTN_LTRIG|PF_BTN_RTRIG))out|=PF_BTN_CROSS; /* Z */
    if(b&(PF_BTN_CROSS|PF_BTN_LTRIG))out|=PF_BTN_CIRCLE; /* X */
    if(b&(PF_BTN_CIRCLE|PF_BTN_LTRIG))out|=PF_BTN_SQUARE; /* A */
    if(b&(PF_BTN_TRIANGLE|PF_BTN_RTRIG))out|=PF_BTN_TRIANGLE; /* S */
    return out;
}

static int hle_impl(X86Guest *g, uint32_t id) {
    { /* ESPDRIFT：返回地址看起来不像代码地址就报出当前导入 */
      static unsigned _ed = 0;
      uint32_t _ra = RD32(g, g->r[4]);
      if (_ed < 12u && !(_ra >= 0x00401000u && _ra < 0x00540000u)) {
          _ed++;
          fprintf(stderr, "[espdrift] id=%u name=%s esp=0x%08X ret=0x%08X insn=0x%08X\n",
                  id, g_hle_name[id], g->r[4], _ra, g_x86_insn); } }

    /* IMPSAMPLE：滚动窗口统计导入调用，每 20 万次清零一次，
     * 用来回答"游戏空转时到底在调什么"。*/
    g_imp_recent[id & 255u]++;
    /* IMPSAMPLE_SELF：每 200 万次导入调用自触发一次采样输出 */
    if ((++g_imp_calls % 10000u) == 0u) {
        hle_dump_recent_imports();
        memset(g_imp_recent, 0, sizeof(g_imp_recent));
    }
    { /* ESCCLEAR：0x40D310 主循环用 [0x5544F1]&0x80（ESC）判断是否退出；
         * 该位一旦被置上，帧循环就永久停止。这里持续清掉它做验证。*/
      extern uint32_t g_x86_insn;
      if (RD8(g, 0x005544F1u) & 0x80u) {
          static unsigned _ec = 0;
          if (_ec < 8u) { _ec++;
              fprintf(stderr, "[escclear] 清掉 ESC 位 insn=0x%08X\n", g_x86_insn); }
          WR8(g, 0x005544F1u, 0u);
      } }
    { /* G55413C：观察 DAT_0055413C（play data 缓冲指针）是否被赋值 */
      static unsigned _t = 0;
      if (_t < 8u) { _t++;
          { uint32_t _o = RD32(g, 0x0076E6B0u);
            uint32_t _vt = (_o > 0x1000u && _o + 4u < g->mem_size) ? RD32(g, _o) : 0u;
            fprintf(stderr, "[g55413c] #%u play=0x%08X e6b0=0x%08X vt=0x%08X flag=0x%02X "
                    "p7715ac=0x%08X vt53a01c=0x%08X\n",
                    _t, RD32(g, 0x0055413Cu), _o, _vt, RD8(g, 0x0076E650u),
                    RD32(g, 0x007715ACu), RD32(g, 0x0053A01Cu)); } } }
    { /* MGRCLR：0x4DE160 的管理器表首项是垃圾值 1，
         * 会让帧更新分发器对假对象循环数十亿次。这里清掉。*/
      if (RD32(g, 0x0076C6F8u) == 1u) WR32(g, 0x0076C6F8u, 0u); }
#ifdef __vita__
    if(id>=193u && id<=214u){
        int answer=socket46(g,id);
        static unsigned logs46;
        if((id==213 || id==214 || id==196 || id==195 || id==204 || id==199 || id==203) && logs46++<32){
            extern void mb_measure40(const char*,int);
            char line46[128];
            int n46=snprintf(line46,sizeof line46,"[r65-net] import=%u result=%d error=%d\n",id,answer,answer<0?last46:0);
            if(n46>0 && n46<(int)sizeof line46)mb_measure40(line46,n46);
        }
        g->r[0]=(uint32_t)answer;
        return 1;
    }
#endif
    const char *nm = g_hle_name[id];
    const char *name = strrchr(nm, '!');
    uint32_t a1, a2, a3, a4, a5, a6;
    /* TIMER_WM: 定时器表。*/
    static uint32_t g_tmr_id[8], g_tmr_el[8], g_tmr_next[8];
    static int g_tmr_n = 0;
    if (!name) name = nm; else name++;
    a1 = RD32(g, g->r[4] + 4);   /* 第一个栈参数 */
    /* ATTR_FIRST：把 GetFileAttributesA 的处理提到最前面。
     * 之前的实现放在后面却从未被执行（探针一次都没打印），说明有更早的分支
     * 把它吞掉了。放在这里可以保证一定生效。*/
    if (!strcmp(name, "GetFileAttributesA")) {
        /* ATTR_LOOPFIX：0x4166A7 的枚举循环只在结果为 -1 或 0x10(DIRECTORY) 时退出。
         * 返回其它值（含 0x20）会让它无限重试同一路径（实测 178,551 次）。
         * 这里加一个计数，确认处理器确实被调用、返回值确实是 -1。*/
        { static unsigned _gc = 0;
          _gc++;
          /* 诊断结论：路径确实在变（sh_chara.txt → ko_ef0100.dds → ScreenShot\00007363.bmp
           * → 00097363.bmp），所以这是**按数字递增的资源名枚举**，范围上亿。
           * 曾试过对 ScreenShot 返回 0x20 让其停止——无效，因为该枚举点同样把
           * 非 -1 的返回值当作"继续下一个"。正确做法是让包查找（0x4DB9B0）命中，
           * 而不是在文件属性层做文章。*/
          if (_gc == 1u || _gc == 2u || _gc == 100u ||
              _gc == 1000u || _gc == 10000u || _gc == 100000u) {
              char _nb[300]; int _k;
              _nb[0] = 0;
              if (a1 > 0x1000u && a1 < g->mem_size - 300u) {
                  for (_k = 0; _k < 299; _k++) {
                      char _c = (char)g->mem[(a1 - g->mem_base) + (uint32_t)_k];
                      _nb[_k] = _c;
                      if (!_c) break;
                  }
                  _nb[299] = 0;
              }
              fprintf(stderr, "[attrtry %u] '%s'\n", _gc, _nb);
          } }
        g->r[0] = 0xFFFFFFFFu;
        return 1;
    }
    a2 = RD32(g, g->r[4] + 8);
    a3 = RD32(g, g->r[4] + 12);
    a4 = RD32(g, g->r[4] + 16);
    a5 = RD32(g, g->r[4] + 20);
    a6 = RD32(g, g->r[4] + 24);
    (void)a2; (void)a3; (void)a4;

    if (!strcmp(name, "GetVersion")) { g->r[0] = 0x0A280105u; return 1; }
    if (!strcmp(name, "GetCurrentProcessId")) { g->r[0] = 0x1234; return 1; }
    /* CoInitializeEx(pvReserved, dwCoInit) = stdcall 2 参数，必须弹 8 字节 */
    if (!strcmp(name, "CoInitializeEx")) { g->r[0] = 0; /* caller stack handled by hle_dispatch */ return 1; }
    if (!strcmp(name, "GetCurrentThreadId")) { g->r[0] = 0x5678; return 1; }
    if (!strcmp(name, "GetLastError")) { g->r[0] = g_last_error; return 1; }
    if (!strcmp(name, "SetLastError")) {
        static int _n = 0;
        if ((++_n % 3000) == 0) {   /* LEAKLOOP */
            int _k; fprintf(stderr, "[leak] stack:");
            for (_k = 1; _k <= 6; _k++)
                fprintf(stderr, " 0x%08X", g_x86_hist[(g_x86_hist_i - _k) & 63]);
            fputc(10, stderr); }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetProcessHeap")) { g->r[0] = 0x00000500u; return 1; }
    if (!strcmp(name, "HeapCreate")) { g->r[0] = 0x00000500u; return 1; }
    /* FREE_LIST：简单空闲链表，避免堆单调增长导致 bad_alloc */
    if (!strcmp(name, "HeapFree")) {
        extern void hle_heap_free(uint32_t p);
        hle_heap_free(a3);
        g->r[0] = ((a4 & 0xFu) == 4u) ? 7u : 1u; return 1; }
    if (!strcmp(name, "HeapAlloc")) {
        extern uint32_t hle_heap_alloc(uint32_t n);
        g->r[0] = hle_heap_alloc(a3);
        return 1; }
    if (!strcmp(name, "HeapSize")) {
        extern uint32_t hle_heap_size(uint32_t);
        g->r[0] = hle_heap_size(a3); return 1; }
    if (!strcmp(name, "HeapReAlloc")) {
        { static unsigned _ra = 0; if (++_ra <= 20u)
            fprintf(stderr, "[realloc] #%u a1=0x%08X a2=0x%08X a3=0x%08X a4=0x%08X a5=0x%08X esp=0x%08X\n",
                    _ra, a1, a2, a3, a4, a5, g->r[4]); }
        /* REALLOC_FIX：原实现直接调用 hle_alloc（**另一个分配器**），
         * 与 HeapAlloc/HeapFree 用的 hle_heap_* 完全不相容——
         * 释放时会因指针不在堆区间被判非法，内存也无法复用。
         * 正确做法：按 HeapReAlloc(hHeap, flags, lpMem, dwBytes) 的语义
         * 重新分配、拷贝旧内容、释放旧块。*/
        extern uint32_t hle_heap_alloc(uint32_t n);
        extern void hle_heap_free(uint32_t p);
        extern uint32_t hle_heap_size(uint32_t p);
        uint32_t _old = a3;               /* lpMem */
        /* REALLOC_UNKNOWN: 指针不在本堆区间时原样返回。
         * 游戏会传进非堆指针（实测 0x004E09F3），原实现每轮都新分配
         * 一块 -> 泄漏 0xE0 字节 + HeapReAlloc 死循环。 */
        if (_old && hle_heap_size(_old) == 0u) { g->r[0] = _old; return 1; }
        uint32_t _want = a4;              /* dwBytes */
        if (_old) {
            extern uint32_t hle_heap_extend(uint32_t,uint32_t);
            if (_want<=hle_heap_size(_old) || hle_heap_extend(_old,_want)) {
                g->r[0]=_old; return 1;
            }
        }
        uint32_t _nw = hle_heap_alloc_noreuse(_want ? _want : 1u);
        if (_nw) {
            uint32_t _oldsz = hle_heap_size(_old);
            uint32_t _cp = _oldsz < _want ? _oldsz : _want;
            if (_cp && mb_span(g,_old,_cp) && mb_span(g,_nw,_cp))
                memmove(mb_span(g,_nw,_cp),mb_span(g,_old,_cp),_cp);
            if (_old) hle_heap_free(_old);
            { static unsigned _ra = 0;
              if (_ra < 6) { _ra++;
                  fprintf(stderr, "[realloc] old=0x%08X oldsz=%u want=%u new=0x%08X copy=%u\n",
                          _old, _oldsz, _want, _nw, _cp); } }
        }
        g->r[0] = _nw; return 1; }
    if (!strcmp(name, "VirtualAlloc")) {
        /* VALOG: 游戏卡 logo 的根因链（§11.9-§11.16）追到"0x2444xxxx 上的虚调用"。
         * 怀疑游戏用 VirtualAlloc 请求特定 PC 地址（lpAddress=0x2444xxxx），
         * 而我们忽略 lpAddress 返回低地址。这里记录请求地址验证。*/
        { static unsigned _va = 0;
          if (_va < 40u) { _va++;
              fprintf(stderr, "[valog] lpAddr=0x%08X size=0x%08X insn=0x%08X -> 0x%08X\n",
                      a1, a2, g_x86_insn, 0u);
              fflush(stderr); } }
        /* VALLOC_FIX：原实现用 hle_alloc（另一个分配器），
         * 客体 CRT 之后会用 HeapFree/HeapSize 操作这些指针，导致判非法、
         * 内存无法复用，进而不断向系统要新的 5MB 段（实测启动膨胀到 289MB）。
         * 统一改走 hle_heap_*，与 HeapAlloc 同一地址空间。*/
        extern uint32_t hle_heap_alloc(uint32_t n);
        g->r[0] = hle_heap_alloc(a2 ? a2 : 4096u); return 1; }
    if (!strcmp(name, "VirtualFree")) {
        extern void hle_heap_free(uint32_t p);
        if (a1) hle_heap_free(a1);
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetModuleHandleA")) { g->r[0] = 0x00400000u; return 1; }
    if (!strcmp(name, "GetTickCount")) {
        /* REALTIME_DEFAULT: 原来是 (g_tick += 16)，每次调用只前进 16ms。
         * 移植版跑得极慢（一帧实际约 10 秒），游戏内时间比现实慢几百倍，
         * 于是"logo 停留 N 秒"这类等待在游戏时间里几乎永远等不到，
         * 画面死锁在 logo 上（帧函数跑了 971 次，Present 只有 60 次）。
         * 改成返回真实流逝毫秒。*/
        extern uint32_t pf_ticks_ms(void);
        g->r[0] = pf_ticks_ms(); return 1; }
    if (!strcmp(name, "Sleep")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "timeGetTime")) {   /* TIMEGETTIME */
        /* REALTIME 实验：默认用虚拟时钟（每次 +16ms，完全确定）。
         * 若加载逻辑依赖"真实经过的时间"，虚拟时钟会让超时永不触发，
         * 因此提供 MB_REALTIME=1 切换到宿主真实时钟做对照。*/
        { static int _rt = -1;
          if (_rt < 0) { const char *_e = getenv("MB_REALTIME"); _rt = (_e && _e[0] == '1') ? 1 : 0; }
          if (_rt) { extern uint32_t pf_ticks_ms(void); g->r[0] = pf_ticks_ms(); return 1; } }
        g_time_ms = pf_ticks_ms();   /* REALTIME_DEFAULT */   /* 模拟 60fps 的毫秒递增 */
        g->r[0] = g_time_ms; return 1; }
    if (!strcmp(name, "QueryPerformanceCounter")) {
        /* QPC64：QueryPerformanceCounter 写的是 64 位 LARGE_INTEGER。
         * 之前只写低 32 位，高 32 位留着栈上的垃圾，
         * 调用方做 64 位减法后得到天文数字，再当指针用 → 崩溃（实测 0xA910A1C9）。*/
        /* QPC_REALTIME: 之前每次调用 +1000（虚拟计数）→ 游戏内时间比现实
         * 慢千倍（每帧只前进 1ms 游戏时间），logo 淡入淡出不推进、
         * 帧计时停摆导致 Present 停在第 60 帧。改成真实时间：
         * 频率上报 1MHz → 值 = 真实毫秒 × 1000。*/
        { extern uint32_t pf_ticks_ms(void);
          g_qpc = (uint64_t)pf_ticks_ms() * 1000u; }
        if (a1) { WR32(g, a1, (uint32_t)(g_qpc & 0xFFFFFFFFu)); WR32(g, a1 + 4u, (uint32_t)(g_qpc >> 32)); }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "QueryPerformanceFrequency")) { if (a1) WR32(g, a1, 1000000u); g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetSystemTimeAsFileTime")) {
        /* FILETIME_REALTIME: 之前恒返回 0 —— 游戏用它做动画计时（差值）时，
         * 起止都是 0 → 差值 0 → logo 淡入淡出永远不动。
         * 改成单调真实时间（100ns 单位），游戏只用差值，无需真实日历。*/
        if (a1) {
            extern uint32_t pf_ticks_ms(void);
            uint64_t _ft = (uint64_t)pf_ticks_ms() * 10000u;
            WR32(g, a1, (uint32_t)(_ft & 0xFFFFFFFFu));
            WR32(g, a1 + 4, (uint32_t)(_ft >> 32));
        }
        g->r[0] = 0; return 1; }
    /* SHLWAPI 的路径处理三兄弟：0x4DBF40 在包内比较前会依次调用，
     * 之前都落到默认分支（什么都没做），导致路径字符串没有按预期裁剪。*/
    if (!strcmp(name, "PathRemoveFileSpecA")) {
        /* 去掉最后的 \\文件名，保留目录（含结尾反斜杠）*/
        uint32_t _p5 = a1, _q5, _last = 0, _len = 0;
        if (_p5 > 0x1000u && _p5 < g->mem_size) {
            for (_q5 = _p5; _q5 < g->mem_size && g->mem[_q5]; _q5++) {
                char _ch = (char)g->mem[_q5];
                if (_ch == 92 || _ch == 47) _last = _q5;
                _len = _q5 - _p5 + 1u;
            }
            if (_last) g->mem[_last] = 0;
            else if (_len) g->mem[_p5] = 0;
        }
        g->r[0] = 0; /* caller stack handled by hle_dispatch */ return 1; }
    if (!strcmp(name, "PathRemoveExtensionA")) {
        /* 去掉最后一个 . 及其后的扩展名 */
        uint32_t _p6 = a1, _q6, _dot = 0, _slash = 0;
        if (_p6 > 0x1000u && _p6 < g->mem_size) {
            for (_q6 = _p6; _q6 < g->mem_size && g->mem[_q6]; _q6++) {
                char _ch = (char)g->mem[_q6];
                if (_ch == 92 || _ch == 47) { _slash = _q6; _dot = 0; }
                else if (_ch == 46) _dot = _q6;
            }
            if (_dot > _slash) g->mem[_dot] = 0;
        }
        g->r[0] = 0; /* caller stack handled by hle_dispatch */ return 1; }
    if (!strcmp(name, "PathFileExistsA")) {
        /* 我们的资源来自包或 memfs，这里统一认为存在 */
        g->r[0] = 1; /* caller stack handled by hle_dispatch */ return 1; }
    if (!strcmp(name, "PathFindFileNameA")) {
        /* PATHFIND：返回路径中最后一个斜杠之后的部分。
         * 0x4DBF40 用它处理 '.\Shader\sh_chara.txt'；此前未实现，
         * 默认返回 0 会让后续逻辑走错分支。*/
        uint32_t _p4 = a1, _best4 = a1, _q4;
        if (_p4 > 0x1000u && _p4 < g->mem_size) {
            for (_q4 = _p4; _q4 < g->mem_size && g->mem[_q4]; _q4++) {
                char _ch = (char)g->mem[_q4];
                if (_ch == 92 || _ch == 47) _best4 = _q4 + 1u;
            }
        }
        g->r[0] = _best4; return 1; }
    if (!strcmp(name, "GetStartupInfoA")) { if (a1) memset(g->mem + a1 - g->mem_base, 0, 68); g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetCommandLineA")) {
        static const char cl[] = "\"mbaa.exe\"";
        uint32_t p = 0x00FF0000u;
        memcpy(g->mem + p - g->mem_base, cl, sizeof(cl));
        g->r[0] = p; return 1; }
    if (!strcmp(name, "GetModuleFileNameA")) {
        if (a2) { static const char mn[] = "mbaa.exe";
            memcpy(g->mem + a2 - g->mem_base, mn, sizeof(mn)); }
        g->r[0] = 8; return 1; }
    if (!strcmp(name, "LoadLibraryA")) { g->r[0] = 0x00400000u; return 1; }
    if (!strcmp(name, "FreeLibrary")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetProcAddress")) {
        uint32_t np = a2;
        char buf[64]; int k = 0;
        if (np && np >= g->mem_base && np < g->mem_base + g->mem_size) {
            const char *nm2 = (const char *)(g->mem + np - g->mem_base);
            while (k < 63 && nm2[k]) { buf[k] = nm2[k]; k++; }
        }
        buf[k] = 0;
        if (g_hle_log_budget > 0) fprintf(stderr, "[hle]   GetProcAddress(\"%s\")\n", buf);
        /* XP 无 Encode/DecodePointer：返回 0，让 CRT 用内部编码器（自洽）*/
        /* 同上 */
        /* 未实现：返回 0 = "找不到"，让 CRT 走兼容路径 */ g->r[0] = 0; return 1; }
    if (!strcmp(name, "InitializeCriticalSection")) { uint8_t *section=a1?X86PTR(g,a1,24):NULL; if(section) memset(section,0,24); g->r[0] = 0; return 1; }
    if (!strcmp(name, "EnterCriticalSection")) {
        /* SEPROBE: 0x416C40（音效格式门）第一件事就是 CALL 0x416E30，
         * 后者 PUSH 0x76E9D4 / CALL [0x51B078]。此刻 EBP 是 0x416E30 的帧，
         * [EBP] = 0x416C40 的 EBP = 它的入参指针（格式结构）。
         * 把结构头 16 字节打出来，确认是不是 "OggS\0"。*/
        if (a1 == 0x0076E9D4u) {
            static unsigned _n = 0;
            if (_n < 8) {
                uint32_t ebp = g->r[5], up = 0;
                int k;
                _n++;
                if (ebp > 0x1000 && ebp < g->mem_size - 4) up = RD32(g, ebp);
                fprintf(stderr, "[seprobe] a1=0x%08X ebp=0x%08X struct=0x%08X bytes=", a1, ebp, up);
                if (up > 0x1000 && up < g->mem_size - 16)
                    for (k = 0; k < 16; k++) fprintf(stderr, " %02X", RD8(g, up + (uint32_t)k));
                fprintf(stderr, "\n");
            }
        }
        /* CSPUMP：客体常在临界区里"自旋等标记"，而标记由挂起的工作线程设置。
         * 我们只在 WaitForSingleObject 里排空线程队列，临界区这条路径不会推进线程，
         * 于是无限自旋（实测主循环计数停在 80，栈顶正是 EnterCriticalSection）。
         * 这里顺带排空一次队列。*/
        { extern void hle_thread_pump(X86Guest *);
          int _g2 = 0;
          while (g_q_running == 0 && g_q_head < g_q_n && _g2++ < 64)
              hle_thread_pump(g); }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "LeaveCriticalSection")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "DeleteCriticalSection")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetVersionExA")) {
        if (a1) { uint32_t p = a1; memset(g->mem + p - g->mem_base, 0, 276);
            WR32(g, p, 276); WR32(g, p + 4, 5); WR32(g, p + 8, 1);
            WR32(g, p + 12, 2600); WR32(g, p + 16, 2);
            memcpy(g->mem + p + 20 - g->mem_base, "Service Pack 3", 15); }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetVersionExW")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetSystemInfo")) { if (a1) memset(g->mem + a1 - g->mem_base, 0, 36); g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetSystemTime")) { if (a1) memset(g->mem + a1 - g->mem_base, 0, 16); g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetLocalTime")) { if (a1) memset(g->mem + a1 - g->mem_base, 0, 16); g->r[0] = 0; return 1; }
    if (!strcmp(name, "RtlUnwind")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "IsDebuggerPresent")) { g->r[0] = 0; return 1; }
        /* RAISEEXC_LOG */
    if (!strcmp(name, "RaiseException")) {
        uint32_t _code = RD32(g, g->r[4] + 4u);
        uint32_t _narg = RD32(g, g->r[4] + 12u);
        uint32_t _parg = RD32(g, g->r[4] + 16u);
        static unsigned _rc = 0;
        _rc++;
        if (_rc <= 8u) {
            fprintf(stderr, "[raise] #%u code=0x%08X nargs=%u args=0x%08X insn=0x%08X cur=0x%08X\n",
                    _rc, _code, _narg, _parg, g_x86_insn, g_x86_cur);
            if (_narg && _parg > 0x1000u && _parg + 16u < g->mem_size) {
                fprintf(stderr, "        argv: %08X %08X %08X\n",
                        RD32(g, _parg), RD32(g, _parg + 4u), RD32(g, _parg + 8u));
            }
        }
        g->r[0] = 0u;
        /* caller stack handled by hle_dispatch */
        return 1;
    }
if (!strcmp(name, "SetUnhandledExceptionFilter")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "UnhandledExceptionFilter")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetACP")) { g->r[0] = 932; return 1; }
    if (!strcmp(name, "GetOEMCP")) { g->r[0] = 932; return 1; }
    if (!strcmp(name, "GetCPInfo")) { if (a2) memset(g->mem + a2 - g->mem_base, 0, 20); g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetStringTypeA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetStringTypeW")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "LCMapStringA")) { g->r[0] = (int32_t)a3; return 1; }
    if (!strcmp(name, "LCMapStringW")) { g->r[0] = (int32_t)a3; return 1; }
    if (!strcmp(name, "MultiByteToWideChar")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "WideCharToMultiByte")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetEnvironmentStrings")) { g->r[0] = 0x00FF1000u; return 1; }
    if (!strcmp(name, "GetEnvironmentStringsW")) { g->r[0] = 0x00FF1000u; return 1; }
    if (!strcmp(name, "FreeEnvironmentStringsA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetEnvironmentVariableA")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetStdHandle")) {
        /* 按请求返回不同的伪句柄（STD_INPUT=-10/OUTPUT=-11/ERROR=-12）；
           一律返回同一个值会让 CRT 的 _ioinit 判定句柄无效（已踩）*/
        if (a1 == 0xFFFFFFF6u)      g->r[0] = 0x00000100u;
        else if (a1 == 0xFFFFFFF5u) g->r[0] = 0x00000104u;
        else if (a1 == 0xFFFFFFF4u) g->r[0] = 0x00000108u;
        else                        g->r[0] = 0x00000100u;
        return 1; }
    if (!strcmp(name, "SetStdHandle")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetFileType")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "SetHandleCount")) { g->r[0] = a1; return 1; }
    if (!strcmp(name, "FlushFileBuffers")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "TerminateProcess")) { fprintf(stderr, "[hle] TerminateProcess\n"); /* VITA_NO_EXIT：游戏内部有 _exit(0) 的主动退出路径。
         * Vita 上只记录不退出，否则就是应用瞬间关闭。*/
#ifdef __vita__
        fprintf(stderr, "[hle] ExitProcess 被调用（Vita 不退出）\n");
        return 1;
#else
        hle_dump_stats(); _Exit(0);
#endif
    }
    if (!strcmp(name, "ExitThread")) { fprintf(stderr, "[hle] ExitThread\n"); return 1; }
    if (!strcmp(name, "DestroyWindow")) {   /* OBJ766E6B0 + RUNFLAG */
        WR8(g, 0x5544F1u, 0x80u);   /* 置"运行中"标志，避免退出循环 */
        static int _dc = 0;
        if ((_dc++ % 2000) == 0) {
            uint32_t _o = RD32(g, 0x76E6B0u);
            uint32_t _v = _o ? RD32(g, _o) : 0;
            uint32_t _f = _v ? RD32(g, _v + 0xCu) : 0;
            uint32_t _g2 = _v ? RD32(g, _v + 0x10u) : 0;
            fprintf(stderr, "[obj] vt=0x%08X [+C]=0x%08X [+10]=0x%08X\n", _v, _f, _g2);
        }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "ShowWindow")) { g->r[0] = 1; return 1; }
    /* SHOWCURSOR：游戏用经典写法 `while (ShowCursor(FALSE) >= 0);` 隐藏光标。
     * 桩若返回 0（>=0），这个循环永不退出——实测游戏在 0x40DAC0 处死转。
     * 真实 Windows 在显示计数小于 0 时返回负数，所以这里返回 -1。*/
    /* SHOWCURSOR_COUNTER: 真实 Windows 返回"显示计数"。
     * 常数返回值会让 `while (ShowCursor(TRUE) < 0)` 这类写法死循环
     * （实测被调用 85,500 次）。改成计数器：TRUE 递增、FALSE 递减。 */
    if (!strcmp(name, "ShowCursor")) {
        static int _sc = 0;
        _sc += (a1 ? 1 : -1);
        { static unsigned _sl = 0;
          if (_sl < 6u) { _sl++;
              fprintf(stderr, "[showcursor] arg=%u -> %d\n", a1, _sc); } }
        g->r[0] = (uint32_t)_sc;
        return 1;
    }
    if (!strcmp(name, "SetWindowPos")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "UpdateWindow")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "InvalidateRect")) { g->r[0] = 1; return 1; }
    /* DIALOGOK: 配置对话框直接返回 IDOK(1)，否则游戏判定初始化失败、不再加载资源 */
    if (!strcmp(name, "DialogBoxParamA") || !strcmp(name, "DialogBoxParamW")) {
        fprintf(stderr, "[dlg] DialogBoxParamA -> IDOK\n");
        g->r[0] = 1u; return 1; }
    if (!strcmp(name, "CreateDialogParamA") || !strcmp(name, "CreateDialogParamW")) {
        g->r[0] = 0x00010001u; return 1; }
    if (!strcmp(name, "EndDialog")) { g->r[0] = 1u; return 1; }
    /* DSOUND11: DirectSoundCreate8(pcGuid, ppDS8, pUnkOuter)。
     * 缺失会让音频初始化失败（DirectSoundApp.cpp:460 断言），游戏无限重试。*/
    if (!strcmp(name, "#11")) {
        uint32_t _pp = a2;
        if (_pp) WR32(g, _pp, HLE_COM_OBJ_BASE + 0x500u);
        { static unsigned _n = 0; if (_n < 3) { _n++; fprintf(stderr, "[dsound] DirectSoundCreate8 -> obj 0x%08X\n", HLE_COM_OBJ_BASE + 0x500u); } }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "CreateThread")) {   /* THREADQ: 协作式线程队列 */
        uint32_t _st = RD32(g, g->r[4] + 4 + 2 * 4);
        uint32_t _pm = RD32(g, g->r[4] + 4 + 3 * 4);
        if (_st==0x0049ee00u) {
            extern uint32_t mb_queue38(X86Guest *,uint32_t,uint32_t);
            g->r[0]=mb_queue38(g,_pm,RD32(g,g->r[4]+24u));
            return 1;
        }
        if (_st==0x00489b80u) {
            extern uint32_t mb_select_start(X86Guest *,uint32_t);
            g->r[0]=mb_select_start(g,RD32(g,g->r[4]+24u));
            return 1;
        }
        { static unsigned _n = 0; if (_n < 20) { _n++;
            fprintf(stderr, "[ct] start=0x%08X param=0x%08X\n", _st, _pm); } }
        /* THREAD_SYNC：0x414180 已有专门的同步读处理；其余客体线程体
         * 之前完全没执行（CreateThread 只返回假句柄），导致异步加载的
         * 完成标志永远不会被设置，游戏在资源加载中途永久等待。
         * 这里对任意合法线程体做一次"同步执行"：压参数 → x86_call → 恢复栈。*/
        if (_st != 0x00414180u && _st >= 0x00401000u && _st < 0x0054B000u) {
            uint32_t _sp0 = g->r[4];
            g->r[4] -= 4; WR32(g, g->r[4], 0xDEADBEEFu);   /* 假返回地址 */
            g->r[4] -= 4; WR32(g, g->r[4], _pm);           /* 线程参数 */
            x86_call(g, _st);
            g->r[4] = _sp0;                                 /* 无条件恢复栈 */
            { static unsigned _ts = 0;
              if (_ts < 10u) { _ts++;
                  fprintf(stderr, "[thsync] start=0x%08X param=0x%08X 已同步执行\n", _st, _pm); } }
        }
        /* ASYNCREAD: 0x414180 是"异步读整个文件"的线程体入口。Ghidra 没有把
         * 它识别成函数（只作为常量参数出现），所以它从未被翻译，线程体永远
         * 不执行 —— 文件对象 [+0x30] 的缓冲区一直是空的，文本解析器于是在
         * 空缓冲区上空转（0x4E0706 <-> 0x41E730 死循环）。
         * 这里按对象布局直接同步读：
         *   [+0x00]=句柄 [+0x1c]=模式 [+0x24]=本次长度 [+0x28]=文件大小
         *   [+0x30]=缓冲区 [+0x20]=已读字节数 */
        if (_st == 0x00414180u) {
            if (!mb_span(g,_pm,0x34u)) { g->r[0] = 0; return 1; }
            uint32_t _h = RD32(g,_pm);
            uint32_t _len = RD32(g,_pm+0x24u);
            uint32_t _buf = RD32(g,_pm+0x30u);
            if (!_len) _len = RD32(g,_pm+0x28u);
            uint32_t _got = mb_async_read(g,_pm,&_buf,_len);
            /* LOADRATE: 每 50 个文件报一次吞吐，判断"10 分钟黑屏"是否只是加载太慢。*/
            { static unsigned _lr_n = 0; static unsigned _lr_b = 0;
              static int _lr_t0 = 0; static unsigned _lr_rep = 0;
#ifdef __vita__
              extern unsigned int sceKernelGetProcessTimeLow(void);
#endif
              _lr_n++; _lr_b += _got;
              if ((_lr_n % 50u) == 0u) {
#ifdef __vita__
                  int _now = sceKernelGetProcessTimeLow();
#else
                  int _now = (int)(clock() * 1000000 / CLOCKS_PER_SEC);
#endif
                  if (_lr_t0 && _lr_rep < 60u) { _lr_rep++;
                      int _dt = _now - _lr_t0;
                      fprintf(stderr, "[loadrate] %u files, %u bytes, last 50 took %d ms\n",
                              _lr_n, _lr_b, _dt / 1000);
                      fflush(stderr); }
                  _lr_t0 = _now;
              } }
            /* IMGREC: 记住最近一次读进 guest 的图片缓冲区。
             * D3DX 贴图 API 的实参里找不到数据指针（实测全是 D3DFMT/尺寸之类的值），
             * 但数据一定是先经这里读进来的，所以用这个缓冲算尺寸最可靠。*/
            if (_got >= 32u && mb_span(g,_buf,_got)) {
                const unsigned char *_q = mb_span(g,_buf,_got);
#ifdef __vita__
                if(_q[0]=='O' && RD32(g,0x55d1d0u)==5u && _got==_len){
                    extern void mb_victory35(const unsigned char*,unsigned);
                    mb_victory35(_q,_got);
                }
#endif
                if ((_q[0] == 'D' && _q[1] == 'D' && _q[2] == 'S' && _q[3] == ' ') ||
                    (_q[0] == 'B' && _q[1] == 'M') ||
                    (_q[0] == 0x89 && _q[1] == 'P' && _q[2] == 'N' && _q[3] == 'G')) {
                    g_last_img = _buf; g_last_img_len = _got;
                }
            }
            { static unsigned _n = 0;
              if (_n < 300 || _len == 8627u) { _n++;
                  char _m[5] = {0,0,0,0,0};
                  if (_got >= 4 && _buf >= g->mem_base)
                      memcpy(_m, X86PTR2(g, _buf), 4);
                  fprintf(stderr, "[asyncread] obj=0x%08X h=0x%X buf=0x%08X len=%u got=%u magic=%02X%02X%02X%02X(%c%c%c%c)\n",
                          _pm, _h, _buf, _len, _got,
                          (unsigned char)_m[0], (unsigned char)_m[1], (unsigned char)_m[2], (unsigned char)_m[3],
                          _m[0] ? _m[0] : '.', _m[1] ? _m[1] : '.', _m[2] ? _m[2] : '.', _m[3] ? _m[3] : '.');
                  /* HEADERDUMP：包头的 52 字节原样打印，用于和真实 0006.p 逐字节对比。
                   * 目的是判断「表区大小读到 51」是内容错位还是偏移算错。*/
                  if (_len == 52u && _got == 52u && mb_span(g,_buf,52u)) {
                      const unsigned char *_hx = mb_span(g,_buf,52u);
                      int _r2, _c2;
                      fprintf(stderr, "[hdr] buf=0x%08X\n", _buf);
                      for (_r2 = 0; _r2 < 4; _r2++) {
                          fprintf(stderr, "[hdr] %02X:", _r2 * 16);
                          for (_c2 = 0; _c2 < 16 && _r2 * 16 + _c2 < 52; _c2++)
                              fprintf(stderr, " %02X", _hx[_r2 * 16 + _c2]);
                          fprintf(stderr, "\n");
                      }
                  } } }
            g->r[0] = 0x00000680u;
            return 1;
        }
        g->r[0] = 0x00000600u + (uint32_t)g_q_n;
        { static unsigned _n = 0;
          if (_n < 6) { _n++; fprintf(stderr, "[thread] CREATETH start=0x%08X param=0x%08X qn=%d\n", _st, _pm, g_q_n); } }
        if (_st >= 0x00400000u && _st < 0x00800000u && g_q_n < 256) {
            g_q_start[g_q_n] = _st;
            g_q_param[g_q_n] = _pm;
            g_q_n++;
            /* SYNC_THREAD: 入队后立刻泵一次，让线程体在当前上下文执行完。
             * 真实 Windows 是并发的，但并发交错会让同一份二进制有时进主循环、
             * 有时卡在资源循环。同步执行保证顺序可复现。*/
            { extern void hle_thread_pump(X86Guest *); hle_thread_pump(g); }
        }
        return 1; }
    if (!strcmp(name, "CreateMutexA")) {
        /* MUTEX_LASTERR：WinMain 的第一件事就是
         *     hMutex = CreateMutexA(NULL, 1, "MELTY BLOOD ...");
         *     if (GetLastError() == 0xB7) return 0;   // 认为已有实例，直接退出
         * 我们原来不设 g_last_error，残留值正好是 0xB7 时就"瞬间退出"、
         * 且没有任何错误提示。新建互斥锁成功必须把 last_error 清 0。*/
        extern uint32_t g_last_error;
        g_last_error = 0u;
        g->r[0] = 0x00000601u;
        { static unsigned _mx = 0;
          if (_mx < 3u) { _mx++; fprintf(stderr, "[mutex] CreateMutexA -> last_error=0\n"); } }
        return 1; }
    if (!strcmp(name, "ReleaseMutex")) { g->r[0] = 1; return 1; }

    if (!strcmp(name, "WaitForSingleObject") || !strcmp(name, "WaitForSingleObjectEx")) {
        extern int mb_wait38(uint32_t,uint32_t);
        int status38=mb_wait38(a1,a2);
        if(status38>=0){g->r[0]=status38;return 1;}
        /* THREADWAIT: 排空线程队列，让挂起的读线程真正执行完，
         * 否则 0x413FB0 会在数据到达前就认为读取完成（返回空缓冲区）。
         * 注意 Ex 变体也必须走这里——实测它是调用次数最多的导入（51 次），
         * 之前落到默认分支直接返回 0，等于谎报「已完成」而没跑线程。*/
        extern void hle_thread_pump(X86Guest *);
        int _guard = 0;
        /* THREADPUMP_OFF: default skip the pump; it blocks (CPU goes to 0 at 0x413FE1). */
        /* PUMP_ALWAYS: 渲染是多线程的，线程体不跑主线程就永远等下去。
         * 这里默认执行队列（每轮最多 32 个切片，避免长阻塞）。 */
        while (g_q_running == 0 && g_q_head < g_q_n && _guard++ < 32)
            hle_thread_pump(g);
        { static unsigned _pz = 0;
          if (_pz < 8u) { _pz++;
              fprintf(stderr, "[pump] head=%u n=%u running=%d guard=%d\n",
                      g_q_head, g_q_n, g_q_running, _guard); } }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "WaitForMultipleObjects")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "CreateEventA")) { g->r[0] = 0x00000602u; return 1; }
    if (!strcmp(name, "SetEvent")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "ResetEvent")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "TlsAlloc")) { g->r[0] = g_tls_next < 63 ? g_tls_next++ : 0; if (g_hle_tls_log > 0) { g_hle_tls_log--; fprintf(stderr, "[tls] Alloc -> %u\n", g->r[0]); } return 1; }
    if (!strcmp(name, "TlsFree")) { if (a1 < 64) g_tls_val[a1] = 0; g->r[0] = 1; return 1; }
    if (!strcmp(name, "TlsGetValue")) {
        uint32_t v;
        /* 不要自动分配：CRT 期望 NULL，然后自己分配 ptd（已踩 R6016）*/
        v = (a1 < 64) ? g_tls_val[a1] : 0;
        if (g_hle_tls_log > 0) { g_hle_tls_log--; fprintf(stderr, "[tls] Get(%u) -> 0x%08X\n", a1, v); }
        g->r[0] = v; return 1; }
    if (!strcmp(name, "TlsSetValue")) {
        if (a1 < 64) g_tls_val[a1] = a2;
        if (g_hle_tls_log > 0) { g_hle_tls_log--; fprintf(stderr, "[tls] Set(%u, 0x%08X)\n", a1, a2); }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "CloseHandle")) {
        /* CLOSEHANDLE_FIX: 原实现直接 return 1，从不释放句柄。
         * 而 hle_file_close（fclose + 清槽）早就写好了却从来没被调用过。
         * 后果：游戏每帧重写 System\_AAPlayData.dat，每次 CreateFileA
         * 泄漏一个 CRT stdio 槽位，2048 个用完后 fopen 返回 EMFILE(errno=24)，
         * 存档写不入 -> 游戏无限重试 -> 画面停在 logo 不动。
         * 这里真正调用关闭；hle_file_close 对非文件句柄返回 0 且无副作用。*/
        extern int hle_file_close(uint32_t);
        hle_file_close(a1);
        g->r[0] = 1; return 1; }
    /* WINHANDLES_ADDED：窗口/绘图句柄必须非零，否则游戏会把 0 当对象去调虚表 */
    if (!strcmp(name, "CreateWindowExA") || !strcmp(name, "CreateWindowExW")) {
        fprintf(stderr, "[win] CreateWindowExA -> HWND 0x00010001\n");
        g->r[0] = 0x00010001u; return 1; }
    if (!strcmp(name, "RegisterClassExA") || !strcmp(name, "RegisterClassExW")) {
        if (a1) { g_wndproc = RD32(g, a1 + 8);
                  fprintf(stderr, "[win] RegisterClassExA wndproc=0x%08X\n", g_wndproc); }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "LoadIconA") || !strcmp(name, "LoadIconW")) { g->r[0] = 0x00030001u; return 1; }
    if (!strcmp(name, "LoadCursorA") || !strcmp(name, "LoadCursorW")) { g->r[0] = 0x00030002u; return 1; }
    if (!strcmp(name, "GetDC")) { g->r[0] = 0x00020001u; return 1; }
    if (!strcmp(name, "GetWindowDC")) { g->r[0] = 0x00020002u; return 1; }
    if (!strcmp(name, "BeginPaint")) { g->r[0] = 0x00020003u; return 1; }
    if (!strcmp(name, "GetDesktopWindow")) { g->r[0] = 0x00010000u; return 1; }
    if (!strcmp(name, "GetForegroundWindow")) { g->r[0] = 0x00010001u; return 1; }
    if (!strcmp(name, "SetCapture") || !strcmp(name, "ReleaseCapture")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "ShowWindow")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "UpdateWindow")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "SetWindowPos")) { g->r[0] = 1; return 1; }
    /* TIMER_WM: 游戏 0x4a13d0 调 SetTimer(id=0xFF, 100ms) 驱动模式/场景更新。
     * 之前 SetTimer 没实现 → 定时器从未创建 → WM_TIMER 永不投递
     * → 模式处理器 0x439750 永不执行 → logo 永不推进（§12.31）。*/
    if (!strcmp(name, "SetTimer")) {
        /* SetTimer(hwnd, id, elapse, proc): a2=id, a3=elapse(ms) */
        { extern uint32_t pf_ticks_ms(void);
          uint32_t _id = a2, _el = a3 ? a3 : 100u;
          if (g_tmr_n < 8) {
              g_tmr_id[g_tmr_n] = _id; g_tmr_el[g_tmr_n] = _el;
              g_tmr_next[g_tmr_n] = pf_ticks_ms() + _el;
              g_tmr_n++;
          }
          { static unsigned _st = 0;
            if (_st < 4u) { _st++;
                fprintf(stderr, "[settimer] id=%u elapse=%u n=%d\n", _id, _el, g_tmr_n);
                fflush(stderr); } } }
        g->r[0] = a2; return 1; }
    if (!strcmp(name, "KillTimer")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "PeekMessageA") || !strcmp(name, "PeekMessageW")) {
#ifdef __vita__
        if(poll46(g,a1,a2,a3,a4,a5)){g->r[0]=1;return 1;}
#endif
        g_peek_n++;   /* MSGCOUNT */
        if (g_peek_n <= 6)
            fprintf(stderr, "[peekcount] #%lu flag=0x%02X disp=%lu\n", g_peek_n, RD8(g, 0x0076E650u), g_disp_n);
        /* TIMER_WM: 定时器到期 → 投递 WM_TIMER（优先于按键分支）。*/
        { extern uint32_t pf_ticks_ms(void);
          uint32_t _now = pf_ticks_ms();
          int _ti;
          for (_ti = 0; _ti < g_tmr_n; _ti++) {
              if (_now >= g_tmr_next[_ti]) {
                  g_tmr_next[_ti] = _now + g_tmr_el[_ti];
                  if (a1) { memset(g->mem + a1 - g->mem_base, 0, 28);
                            WR32(g, a1, 0x00010001u);        /* hwnd */
                            WR32(g, a1 + 4u, 0x0113u);       /* WM_TIMER */
                            WR32(g, a1 + 8u, g_tmr_id[_ti]); /* wParam */
                            WR32(g, a1 + 0xCu, 0u); }
                  g->r[0] = 1u;   /* 有消息 */
                  return 1;
              }
          } }
        /* DirectInput handles held keys. Never starve Frame with WM_KEYDOWN. */
        /* MSGZERO：PeekMessage 返回 0（无消息）时必须把 MSG 清零。
         * 主循环 0x40D370 用 `CMP dword [msg+0xC],0x12`（WM_QUIT）判断退出，
         * 未初始化时栈上残留值一旦等于 0x12，循环立刻结束 ——
         * 实测正是 Frame 只被调用一次的原因。*/
        if (a1 && a1 + 28u < g->mem_size)
            memset(g->mem + a1 - g->mem_base, 0, 28);
        g->r[0] = 0;
        return 1; }
    if (!strcmp(name, "GetAsyncKeyState")) {   /* KEYPOLL: 从平台层取按键状态 */
        /* KEYPOLLLOG: 游戏到底走不走这条路？统计前若干次调用。*/
        { static unsigned _kl = 0;
          if (_kl < 10u) { _kl++;
              fprintf(stderr, "[keypoll] GetAsyncKeyState a1=0x%02X buttons=0x%X insn=0x%08X\n",
                      a1, 0u, g_x86_insn);
              fflush(stderr); } }
        extern unsigned pf_buttons(void);
        unsigned _b = mb_virtual_buttons40(g);
        int _down = 0;
        if (a1 == 0x0Du)      _down = (_b & PF_BTN_START) != 0;
        else if (a1 == 0x20u) _down = (_b & PF_BTN_SELECT) != 0;
        else if (a1 == 'Z')   _down = (_b & PF_BTN_CROSS) != 0;
        else if (a1 == 'X')   _down = (_b & PF_BTN_CIRCLE) != 0;
        else if (a1 == 'A')   _down = (_b & PF_BTN_SQUARE) != 0;
        else if (a1 == 'S')   _down = (_b & PF_BTN_TRIANGLE) != 0;
        else if (a1 == 0x26u) _down = (_b & PF_BTN_UP) != 0;
        else if (a1 == 0x28u) _down = (_b & PF_BTN_DOWN) != 0;
        else if (a1 == 0x25u) _down = (_b & PF_BTN_LEFT) != 0;
        else if (a1 == 0x27u) _down = (_b & PF_BTN_RIGHT) != 0;
        g->r[0] = _down ? 0x8000u : 0u; return 1; }
    if (!strcmp(name, "GetKeyboardState")) {   /* KEYPOLL: 从平台层填按键状态表 */
        extern unsigned pf_buttons(void);
        unsigned _b = mb_virtual_buttons40(g);
        if (a1) {
            unsigned char *_ks = X86PTR2(g, a1);
            memset(_ks, 0, 256);
            if (_b & PF_BTN_START)       _ks[0x0D] = 0x80;
            if (_b & PF_BTN_SELECT)      _ks[0x20] = 0x80;
            if (_b & PF_BTN_CROSS)       _ks['Z'] = 0x80;
            if (_b & PF_BTN_CIRCLE)      _ks['X'] = 0x80;
            if (_b & PF_BTN_SQUARE)      _ks['A'] = 0x80;
            if (_b & PF_BTN_TRIANGLE)    _ks['S'] = 0x80;
            if (_b & PF_BTN_UP)          _ks[0x26] = 0x80;
            if (_b & PF_BTN_DOWN)        _ks[0x28] = 0x80;
            if (_b & PF_BTN_LEFT)        _ks[0x25] = 0x80;
            if (_b & PF_BTN_RIGHT)       _ks[0x27] = 0x80;
        }
        g->r[0] = 1; return 1; }
    /* MSGLOOP_ADDED：消息泵语义 —— GetMessage 返回 0 = WM_QUIT，让循环正常退出；
       DispatchMessage/TranslateMessage 绝不能回调窗口过程（会造成无限递归）。*/
    if (!strcmp(name, "GetMessageA") || !strcmp(name, "GetMessageW")) {
        if (a1) { memset(g->mem + a1 - g->mem_base, 0, 28);
                  WR32(g, a1, 0x00010001u); WR32(g, a1, 0x00010001u); WR32(g, a1 + 4, 0x0100u); WR32(g, a1 + 8, 0x000Du);   /* KEYMSG: WM_KEYDOWN + VK_RETURN */   /* PAINTMSG */
                      WR32(g, a1 + 0xCu, 0x0100u);   /* KEYDOWN: 投递按键而不是 WM_QUIT，否则消息循环立即退出 */ }  /* WM_QUIT */
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "PeekMessageA") || !strcmp(name, "PeekMessageW")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "DispatchMessageA") || !strcmp(name, "DispatchMessageW")) {
        g_disp_n++;   /* MSGCOUNT */
        /* MSGLOG：打印派发的消息类型，确认是否有 WM_QUIT/WM_CLOSE 让循环退出。*/
        { static unsigned _ml = 0;
          uint32_t _mp = RD32(g, g->r[4] + 4u);
          if (_ml < 40) { _ml++;
              fprintf(stderr, "[msg] hwnd=0x%08X msg=0x%04X w=0x%08X l=0x%08X\n",
                      RD32(g, _mp), RD32(g, _mp + 4u), RD32(g, _mp + 8u), RD32(g, _mp + 12u)); } }

        { static int _dc = 0; if (_dc++ == 0)   /* WNDPROCLOG */
            fprintf(stderr, "[wnd] g_wndproc=0x%08X\n", g_wndproc); }
        if (g_wndproc && a1) {
            uint32_t hwnd = RD32(g, a1), msg = RD32(g, a1 + 4);
            uint32_t wp = RD32(g, a1 + 8), lp = RD32(g, a1 + 12);
            uint32_t sp = g->r[4];
            g->r[4] -= 16; WR32(g, g->r[4] + 0, hwnd); WR32(g, g->r[4] + 4, msg);
            WR32(g, g->r[4] + 8, wp);   WR32(g, g->r[4] + 12, lp);
            g->r[4] -= 4; WR32(g, g->r[4], g_x86_insn);
            x86_call(g, g_wndproc);
            g->r[4] = sp;
        }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "TranslateMessage")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "PostQuitMessage")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "WaitMessage")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "MsgWaitForMultipleObjects")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "Sleep")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetMessagePos")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetMessageTime")) { g->r[0] = 0; return 1; }
    { extern int hle_file_dispatch(X86Guest *, const char *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
      if (hle_file_dispatch(g, name, a1, a2, a3, a4, a5, a6)) return 1; }
    if (!strcmp(name, "CreateFileA") || !strcmp(name, "CreateFileW")) {
        /* CREATEFILE_DELEGATE：原来这里是"永远返回失败"的桩，
         * 挡住了 hle_file.c 里真正的实现 —— 游戏因此读不到任何文件。*/
        extern int hle_file_dispatch(X86Guest *g, const char *name,
                                     uint32_t a1, uint32_t a2, uint32_t a3,
                                     uint32_t a4, uint32_t a5, uint32_t a6);
        g_cnt_createfile++;
        return hle_file_dispatch(g, name, a1, a2, a3, a4, a5, a6); }
    /* READFILE_IMPL: 原实现是空桩 —— 只返回成功、一个字节都不读。
     * 游戏靠 ReadFile 读包，于是拿到空数据后无限重试（实测 8MB 分配循环）。
     * ReadFile(hFile, lpBuffer, nBytes, lpBytesRead, lpOverlapped) */
    if (!strcmp(name, "ReadFile")) {
        extern uint32_t hle_file_read(uint32_t h, unsigned char *dst, uint32_t len);
        uint32_t _h = a1, _buf = a2, _n = a3;
        uint32_t _got = 0;
        if (mb_span(g,_buf,_n)) {
            _got = hle_file_read(_h,mb_span(g,_buf,_n),_n);
        }
        if (a4) WR32(g, a4, _got);
        { static unsigned _rl = 0;   /* READLOG：记录读文件结果 */
          if (_rl < 40u) { _rl++;
              fprintf(stderr, "[readlog] h=0x%08X 请求=%u 实际=%u insn=0x%08X\n",
                      _h, _n, _got, g_x86_insn); } }
        /* READFILE_EOF: Windows 语义 —— 读到末尾时返回失败并置
         * ERROR_HANDLE_EOF(38)。原来总是返回"成功但 0 字节"，
         * 游戏的读取循环以为还没读完，不停追加数据 ->
         * 容器以 8 倍速度膨胀到 512MB（实测 [resize] 涨到 16.7M 元素）。 */
        if (_got == 0u && _n > 0u) {
            extern uint32_t g_last_error;
            { static unsigned _ef = 0; if (++_ef <= 6u)
                fprintf(stderr, "[readfile] EOF h=0x%X（返回失败）\n", _h); }
            g_last_error = 38;   /* ERROR_HANDLE_EOF */
            g->r[0] = 0u;
            return 1;
        }
        { static unsigned _rf = 0; if (++_rf <= 6u)
            fprintf(stderr, "[readfile] #%u h=0x%X buf=0x%08X want=%u got=%u\n",
                    _rf, _h, _buf, _n, _got); }
        g->r[0] = 1;
        return 1;
    }
    /* WRITEFILE_IMPL: 原来是空桩 —— 返回成功但写入 0 字节，
     * 流式写入方（0x4C200F 的循环）永远等不到"写满"，实测空转一千万次。
     * WriteFile(hFile, lpBuf, nBytes, lpWritten, lpOverlapped)
     * 这里报告"全部写入"，让调用方的偏移/剩余量能正常推进。 */
    if (!strcmp(name, "WriteFile")) {
        uint32_t _n = a3;
        if (a4) WR32(g, a4, _n);
        { static unsigned _wf = 0; if (++_wf <= 8u)
            fprintf(stderr, "[writefile] #%u h=0x%X buf=0x%08X n=%u (报告全部写入)\n",
                    _wf, a1, a2, _n); }
        g->r[0] = 1;
        return 1;
    }
    /* GetFileSize 由 hle_file.c 实现（返回真实文件大小）。此处原本无条件返回 0，
     * 会让游戏认为包文件是空的而反复重试（实测主循环卡在包挂载阶段）。*/
    /* (GetFileSize stub removed) */
    /* SETFILEPOINTER_IMPL: 原来是空桩（返回成功但不移动位置）。
     * 游戏靠它 seek 到包末尾读索引，seek 无效就全乱。
     * SetFilePointer(hFile, lDistLow, lpDistHigh, dwMethod) */
    if (!strcmp(name, "SetFilePointer")) {
        extern int hle_file_seek(uint32_t, int64_t, int);
        int64_t _dist = (int32_t)a2;      /* 低 32 位（有符号） */
        if (a3) {
            uint32_t _hi = RD32(g, a3);
            _dist = (int64_t)(((uint64_t)_hi << 32) | (uint32_t)a2);
        }
        { int _r = hle_file_seek(a1, _dist, (int)a4);
          static unsigned _sf = 0;
          if (_sf < 10u) { _sf++;
              fprintf(stderr, "[seek] h=0x%X dist=%lld whence=%u -> %d\n",
                      a1, (long long)_dist, (unsigned)a4, _r); }
          g->r[0] = (_r < 0) ? 0xFFFFFFFFu : (uint32_t)_r;
          return 1; }
    }
    if (!strcmp(name, "IsProcessorFeaturePresent")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "InitializeCriticalSectionAndSpinCount")) {
        uint8_t *section=a1?X86PTR(g,a1,24):NULL; if(section) memset(section,0,24); g->r[0] = 1; return 1; }
    if (!strcmp(name, "InitializeCriticalSectionEx")) {
        uint8_t *section=a1?X86PTR(g,a1,24):NULL; if(section) memset(section,0,24); g->r[0] = 1; return 1; }
    if (!strcmp(name, "HeapSetInformation")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetNativeSystemInfo")) { if (a1) memset(g->mem + a1 - g->mem_base, 0, 36); g->r[0] = 0; return 1; }
    if (!strcmp(name, "SetErrorMode")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetCurrentDirectoryA")) {
        if (a2) { memcpy(g->mem + a2 - g->mem_base, "C:\\", 4); }
        g->r[0] = 3; return 1; }
    if (!strcmp(name, "SetCurrentDirectoryA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetFullPathNameA")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetFileAttributesA")) {
        /* ATTR_REAL：游戏初始化时会逐个探测文件是否存在（0x416620 的循环）。
         * 之前一律返回 -1，导致它认为所有资源都缺失、初始化推不下去。
         * 这里按名去 extract 树里实际查一次，找到返回 FILE_ATTRIBUTE_ARCHIVE。*/
        { extern int hle_extract_exists(const char *);
          uint32_t _p = a1;
          int _hasexists = 0;
          if (_p > 0x1000u && _p < g->mem_size - 96u) {
              char _nb[300]; int _k;
              for (_k = 0; _k < 299; _k++) {
                  char _c = (char)g->mem[_p - g->mem_base + (uint32_t)_k];
                  _nb[_k] = _c;
                  if (!_c) break;
              }
              _nb[299] = 0;
              _hasexists = hle_extract_exists(_nb);
              { static unsigned _an = 0;
                if (_an < 12) { _an++;
                    fprintf(stderr, "[attr] '%s' -> %s\n", _nb, _hasexists ? "EXISTS" : "missing"); } }
          }
          g->r[0] = _hasexists ? 0x00000020u : 0xFFFFFFFFu;
          return 1; } }
    /* FINDFILE_IMPL: returning INVALID_HANDLE_VALUE made the game see an empty
     * directory, so only ONE .p package got registered (the container at
     * 0x76E9C4 had a single entry). Every later name lookup then produced an
     * empty string, files failed to open and nothing could be rendered.
     * Implement real directory enumeration. */
    if (!strcmp(name, "FindFirstFileA") || !strcmp(name, "FindFirstFileW")) {
        static void *g_find[16];
        static int g_find_used[16];
        char pat[520];
        uint32_t p = a1, i = 0;
        pat[0] = 0;
        while (i < sizeof(pat) - 1u) {
            uint8_t c = RD8(g, p + i);
            pat[i] = (char)c;
            if (!c) break;
            i++;
        }
        { static unsigned _ff = 0;
          if (_ff < 8) { _ff++;
              fprintf(stderr, "[findfirst] pattern='%s'\n", pat); } }
        { char full[600];
          if (strchr(pat, ':')) {
              strncpy(full, pat, sizeof(full) - 1); full[sizeof(full)-1] = 0;
          } else {
              _snprintf(full, sizeof(full), "%s/%s", g_data_root, pat);
          }
          { int k;
            for (k = 0; k < 16; k++) if (!g_find_used[k]) break;
            if (k < 16) {
                char fd[320];
                void *h = FindFirstFileA(full, fd);
                if (h && h != (void *)0xFFFFFFFFu) {
                    g_find[k] = h; g_find_used[k] = 1;
                    if (a2) {
                        /* copy the 320-byte WIN32_FIND_DATAA into guest memory */
                        uint32_t o = a2, q;
                        for (q = 0; q < 320u; q++) WR8(g, o + q, (uint8_t)fd[q]);
                    }
                    g->r[0] = 0x5000u + (uint32_t)k;
                    return 1;
                } } }
          g->r[0] = 0xFFFFFFFFu;
          return 1; } }

    if (!strcmp(name, "FindNextFileA") || !strcmp(name, "FindNextFileW")) {
        extern void *g_find_next(uint32_t, void *);
        { char fd[320];
          if (g_find_next(a1, fd)) {
              if (a2) { uint32_t q; for (q = 0; q < 320u; q++) WR8(g, a2 + q, (uint8_t)fd[q]); }
              g->r[0] = 1; return 1;
          }
          g->r[0] = 0; return 1; } }

    if (!strcmp(name, "FindClose")) {
        extern int g_find_close(uint32_t);
        g_find_close(a1);
        g->r[0] = 1; return 1;
    }
    if (!strcmp(name, "FindClose")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "DeleteFileA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "MoveFileA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "CopyFileA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "CreateDirectoryA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetSystemDirectoryA")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetWindowsDirectoryA")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetTempPathA")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetLocaleInfoA")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetUserDefaultLCID")) { g->r[0] = 0x0411; return 1; }
    if (!strcmp(name, "GetSystemDefaultLCID")) { g->r[0] = 0x0411; return 1; }
    if (!strcmp(name, "GetThreadLocale")) { g->r[0] = 0x0411; return 1; }
    if (!strcmp(name, "GetUserDefaultUILanguage")) { g->r[0] = 0x0411; return 1; }
    if (!strcmp(name, "IsValidCodePage")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "IsValidLocale")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "EnumSystemLocalesA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetModuleHandleW")) { g->r[0] = 0x00400000u; return 1; }
    if (!strcmp(name, "GetModuleFileNameW")) { g->r[0] = 8; return 1; }
    if (!strcmp(name, "GetEnvironmentStringsW")) { g->r[0] = 0x00FF1000u; return 1; }
    if (!strcmp(name, "FreeEnvironmentStringsW")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "CreateSemaphoreA")) { g->r[0] = 0x00000603u; return 1; }
    if (!strcmp(name, "ReleaseSemaphore")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "DuplicateHandle")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetCurrentProcess")) { g->r[0] = 0xFFFFFFFFu; return 1; }
    if (!strcmp(name, "GetCurrentThread")) { g->r[0] = 0xFFFFFFFEu; return 1; }
    if (!strcmp(name, "SetThreadPriority")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetThreadPriority")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "SwitchToThread")) { g->r[0] = 0; return 1; }
    if (!strcmp(name, "GetSystemTimeAsFileTime2")) { g->r[0] = 0; return 1; }
    /* EXCPROBE：捕获 C++ 异常，打印异常码与 guest 调用栈 */
    if (!strcmp(name, "RaiseException")) {
        int _k;
        fprintf(stderr, "[exc] code=0x%08X flags=%u nargs=%u info=0x%08X\n", a1, a2, a3, a4);
        /* EXCDETAIL: 解出 C++ 异常记录（magic / 对象 / 类型名）*/
        if (a4) {
            uint32_t magic = RD32(g, a4);
            uint32_t pobj  = RD32(g, a4 + 4);
            uint32_t pinfo = RD32(g, a4 + 8);
            fprintf(stderr, "[exc] magic=0x%08X obj=0x%08X info=0x%08X\n",
                    magic, pobj, pinfo);
            /* ThrowInfo { attrs, pmfnUnwind, pForwardCompat, pCatchableTypeArray } */
            if (pinfo) {
                uint32_t pcta = RD32(g, pinfo + 12);
                if (pcta) {
                    uint32_t cnt = RD32(g, pcta);
                    uint32_t first = RD32(g, pcta + 4);
                    uint32_t ptype = first ? RD32(g, first + 4) : 0;
                    uint32_t namep = ptype ? (ptype + 8) : 0;   /* pVFTable+spare 之后是内联字符串 */
                    fprintf(stderr, "[exc] cattable=%u ptype=0x%08X name=0x%08X\n",
                            cnt, ptype, namep);
                    if (namep >= g->mem_base && namep < g->mem_base + g->mem_size)
                        fprintf(stderr, "[exc] TYPE=%s\n", (char*)(X86PTR2(g, namep)));
                }
            }
        }
        fprintf(stderr, "[exc] stack:");
        for (_k = 1; _k <= 12; _k++)
            fprintf(stderr, " 0x%08X", g_x86_hist[(g_x86_hist_i - _k) & 63]);
        fputc(10, stderr);
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "D3DXCreateFontA") || !strcmp(name, "D3DXCreateFontW") ||
        !strcmp(name, "D3DXCreateFontIndirectA") || !strcmp(name, "D3DXCreateFontIndirectW")) {
        /* 试过按"13 参数、ppFont 在第 13 个"写回对象：实参其实是代码地址
         * 0x004C8258，写进去直接把流程打崩（只剩 font 一行、零帧）。已回退为纯计数。*/
        { static unsigned _n = 0; if (_n < 2) { _n++;
            fprintf(stderr, "[font] CreateFont (args not matched, no-op)\n"); } }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "D3DXCreateSprite")) {   /* 2 个参数 */
        uint32_t _pp = RD32(g, g->r[4] + 4 + 1 * 4);
        if (_pp && _pp >= 0x00800000u && _pp <= 0x00B00000u) {
            WR32(g, _pp, tex_obj_alloc(g));
            { static unsigned _n = 0; if (_n < 4) { _n++;
                fprintf(stderr, "[sprite] CreateSprite -> obj (pp=0x%08X)\n", _pp); } }
        }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "D3DXCreateTexture")) {   /* 8 参数，ppTexture 是第 8 个 */
        uint32_t _w = a2, _h = a3;
        uint32_t _pp = RD32(g, g->r[4] + 4 + 7 * 4);
        /* 尺寸非法时不要沿用上一张贴图的全局值，否则这张纹理会被记录成别人的尺寸 */
        uint32_t _ow = (_w && _w <= 4096u) ? _w : 64u;
        uint32_t _oh = (_h && _h <= 4096u) ? _h : 64u;
        g_tex_w = _ow; g_tex_h = _oh;
        if (!mb_span(g,_pp,4u)) { g->r[0]=0x8876086cu; return 1; }
        uint32_t _ob=d9_tex_create(g,_ow,_oh);
        WR32(g,_pp,_ob);
        if (!_ob) { g->r[0]=0x8007000Eu; return 1; }
        { static unsigned _n = 0; if (_n < 8) { _n++;
            fprintf(stderr, "[tex] D3DXCreateTexture %ux%u (pp=0x%08X)\n", _ow, _oh, _pp); } }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "D3DXCreateTextureFromFileInMemory")) {   /* 4 参数 */
        uint32_t _pp = RD32(g, g->r[4] + 4 + 3 * 4);
        if (!img_find(g, 1, 3, &g_tex_w, &g_tex_h)) {
            /* 参数里找不到图片头时，退回"最近装载资源"的真实尺寸 */
            if (g_res_w) { g_tex_w = g_res_w; g_tex_h = g_res_h; }
            else { g_tex_w = 64u; g_tex_h = 64u; }
        }
        if (!mb_span(g,_pp,4u)) { g->r[0]=0x8876086cu; return 1; }
        uint32_t _obj=d9_tex_create(g,g_tex_w,g_tex_h);
        WR32(g,_pp,_obj);
        if (!_obj) { g->r[0]=0x8007000Eu; return 1; }
        mb_upload(g,_obj,a2,a3);
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "D3DXCreateTextureFromFileInMemoryEx")) { /* 15 参数 */
        uint32_t _pp  = RD32(g, g->r[4] + 4 + 14 * 4);
        uint32_t _psi = RD32(g, g->r[4] + 4 + 12 * 4);
        if (a3>=32 && mb_span(g,a2,32u)) {
            img_parse(g,a2,a3,&g_tex_w,&g_tex_h);
        } else if (!img_find(g, 1, 14, &g_tex_w, &g_tex_h)) {
            /* 同样退回最近装载资源的真实尺寸，而不是一律 64x64 */
            if (g_res_w) { g_tex_w = g_res_w; g_tex_h = g_res_h; }
            else { g_tex_w = 64u; g_tex_h = 64u; }
        }
        if (mb_span(g,_psi,28u)) {
            memset(X86PTR2(g, _psi), 0, 28);
            WR32(g, _psi + 0u, g_tex_w);
            WR32(g, _psi + 4u, g_tex_h);
            WR32(g, _psi + 12u, 1u);
            WR32(g, _psi + 16u, 21u);
            WR32(g, _psi + 20u, 5u);
        }
        if (mb_span(g,_pp,4u)) {
            uint32_t _ob=d9_tex_create(g,g_tex_w,g_tex_h);
            WR32(g,_pp,_ob);
            if (!_ob) { g->r[0]=0x8007000Eu; return 1; }
            if(g_tex_w==640u && g_tex_h==256u) {
            static unsigned trace_title;
            if(trace_title++<6u)
                fprintf(stderr,"[r65-title] src=%08X len=%u info=%08X dest=%08X\n",a2,a3,_psi,_ob);
        }
        mb_upload(g,_ob,a2,a3);
            { static unsigned _n = 0; if (_n < 10) { _n++;
                fprintf(stderr, "[texobj] Ex pp=0x%08X -> obj=0x%08X %ux%u\n",
                        _pp, _ob, g_tex_w, g_tex_h); } } }
        else { static unsigned _np = 0; if (_np < 4) { _np++;
            fprintf(stderr, "[texobj] Ex pp=NULL（输出参数为空！）\n"); } }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "D3DXGetImageInfoFromFileInMemory")) {    /* 3 参数 */
        { extern uint32_t g_x86_insn; static unsigned _gn = 0; if (_gn < 12) { _gn++;
            fprintf(stderr, "[imginfo] site=0x%08X data=0x%08X size=%u info=0x%08X\n",
                    g_x86_insn, a1, a2, a3); } }
        uint32_t _pi = a3;
        img_parse(g, a1, a2, &g_tex_w, &g_tex_h);
        if (mb_span(g,_pi,28u)) {
            memset(X86PTR2(g, _pi), 0, 28);
            WR32(g, _pi + 0u, g_tex_w);   /* Width */
            WR32(g, _pi + 4u, g_tex_h);   /* Height */
            WR32(g, _pi + 8u, 0u);        /* Depth */
            WR32(g, _pi + 12u, 1u);       /* MipLevels */
            WR32(g, _pi + 16u, 21u);      /* D3DFMT_A8R8G8B8 */
            WR32(g, _pi + 20u, 5u);       /* D3DRTYPE_TEXTURE */
            WR32(g, _pi + 24u, 0u);       /* ImageFileFormat */
        }
        g->r[0] = 0; return 1; }

    if (!strcmp(name,"D3DXLoadSurfaceFromSurface")) {
        extern int d9_load_surface_from_surface(X86Guest *,uint32_t,uint32_t,uint32_t,uint32_t);
        g->r[0]=(uint32_t)d9_load_surface_from_surface(g,a1,a3,a4,a6);
        return 1;
    }
    /* ================= D3DX_MATH_IMPL is in d3dx_math.c. */

    if (!strcmp(name, "D3DXCreateEffect")) {
        g_cnt_d3dxeffect++;   /* EFFECT_OBJ */
        uint32_t _pp = RD32(g, g->r[4] + 4 + 7 * 4);   /* 第 8 个参数 ppEffect */
        if (_pp) WR32(g, _pp, HLE_COM_OBJ_BASE + 0x600u);
        { static unsigned _n = 0; if (_n < 8) { _n++;
            fprintf(stderr, "[d3dx] D3DXCreateEffect -> obj 0x%08X (pp=0x%08X) S_OK\n",
                    HLE_COM_OBJ_BASE + 0x600u, _pp); } }
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "DirectInput8Create")) {   /* DINPUT_OBJ */
        /* DIPP_FIX：DirectInput8Create(hinst, ver, riid, ppvOut, outer)
         * ppvOut 是第 4 个参数 → r4+4+3*4 = r4+16。原来写成 r4+24（越过参数区），
         * 导致游戏拿不到 DirectInput 对象，后续初始化全部失败。*/
        uint32_t _pp = RD32(g, g->r[4] + 4u + 3u * 4u);
        com_make(g, HLE_COM_OBJ_BASE + 0x400u, HLE_COM_VT_BASE + 0x800u, 32, 0x3000u);
        /* CREATEDEV_IMPL：CreateDevice 返回的设备对象（base 0x5000 → idx 1280）*/
        com_make(g, HLE_COM_OBJ_BASE + 0x480u, HLE_COM_VT_BASE + 0x1400u, 64, 0x5000u);
        if (_pp) WR32(g, _pp, HLE_COM_OBJ_BASE + 0x400u);
        fprintf(stderr, "[dinput] DirectInput8Create -> obj 0x%08X (pp=0x%08X)\n",
                HLE_COM_OBJ_BASE + 0x400u, _pp);
        g->r[0] = 0; return 1; }
    if (!strcmp(name, "Direct3DCreate9")) {
        fprintf(stderr, "[d3d] Direct3DCreate9(sdk=%u) -> 0x%08X\n", a1, HLE_COM_OBJ_BASE);
        g->r[0] = HLE_COM_OBJ_BASE; return 1; }
    if (!strcmp(name, "MessageBoxA") || !strcmp(name, "MessageBoxW")) {
        { extern uint32_t g_bt[64]; extern int g_bt_n;
          int _k, _n = g_bt_n < 14 ? g_bt_n : 14;
          fprintf(stderr, "[mbstack] callers:");
          for (_k = 0; _k < _n; _k++) fprintf(stderr, " 0x%08X", g_bt[_k]);
          fprintf(stderr, "\n"); }
        fprintf(stderr, "[hle] MessageBoxA text=0x%08X type=0x%X\n", a2, a4);   /* MSGBOX_NO */
        if (a2 && a2 < g->mem_size) {   /* MSGBOX_WIDE */
            const unsigned char *_p = g->mem + a2;
            fprintf(stderr, "[msgbox] ansi='%s'\n", (const char*)_p);
            fprintf(stderr, "[msgbox] wide=%lc%lc%lc%lc%lc%lc%lc%lc\n",
                _p[0]|(_p[1]<<8), _p[2]|(_p[3]<<8), _p[4]|(_p[5]<<8), _p[6]|(_p[7]<<8),
                _p[8]|(_p[9]<<8), _p[10]|(_p[11]<<8), _p[12]|(_p[13]<<8), _p[14]|(_p[15]<<8));
            fprintf(stderr, "[msgbox] bytes=%02X %02X %02X %02X %02X %02X\n",
                _p[0],_p[1],_p[2],_p[3],_p[4],_p[5]); }
        if (a2 && a2 < g->mem_size) fprintf(stderr, "[msgbox] TEXT=%s\n", (char*)(g->mem + a2));
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "GetStockObject")) { g->r[0] = 0x00000200u; return 1; }
    if (!strcmp(name, "GetTextMetricsA")) {
        /* TEXTMETRICS_HLE：0x40D2B0 一带在取字体度量；此前未实现，
         * 返回 0 且不填结构，调用方会反复重试（实测主循环计数停在 80）。
         * 这里填入一组合理值（16px 字体）。*/
        uint32_t _tm = a2;
        if (_tm > 0x1000u && _tm + 64u < g->mem_size) {
            WR32(g, _tm + 0x00u, 16);   /* tmHeight */
            WR32(g, _tm + 0x04u, 12);   /* tmAscent */
            WR32(g, _tm + 0x08u, 4);    /* tmDescent */
            WR32(g, _tm + 0x0Cu, 2);    /* tmInternalLeading */
            WR32(g, _tm + 0x10u, 0);    /* tmExternalLeading */
            WR32(g, _tm + 0x14u, 8);    /* tmAveCharWidth */
            WR32(g, _tm + 0x18u, 8);    /* tmMaxCharWidth */
            WR32(g, _tm + 0x1Cu, 400);  /* tmWeight */
            WR32(g, _tm + 0x20u, 0);    /* tmOverhang */
            WR32(g, _tm + 0x24u, 96);   /* tmDigitizedAspectX */
            WR32(g, _tm + 0x28u, 96);   /* tmDigitizedAspectY */
            g->mem[_tm + 0x2Cu] = 0x20; /* tmFirstChar */
            g->mem[_tm + 0x2Du] = 0x7E; /* tmLastChar */
            g->mem[_tm + 0x2Eu] = 0x3F; /* tmDefaultChar */
            g->mem[_tm + 0x2Fu] = 0x20; /* tmBreakChar */
            g->mem[_tm + 0x30u] = 0;    /* tmItalic */
            g->mem[_tm + 0x31u] = 0;    /* tmUnderlined */
            g->mem[_tm + 0x32u] = 0;    /* tmStruckOut */
            g->mem[_tm + 0x33u] = 0x30; /* tmPitchAndFamily */
            g->mem[_tm + 0x34u] = 0;    /* tmCharSet */
            { static unsigned _gmt = 0;
              if (_gmt < 4) { _gmt++;
                  fprintf(stderr, "[textmetrics] lptm=0x%08X filled\n", _tm); } }
        }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "PathFileExistsA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "PathIsDirectoryA")) { g->r[0] = 1; return 1; }
    if (!strcmp(name, "ExitProcess")) {
        fprintf(stderr, "[hle] ExitProcess(code=0x%08X) —— CRT 请求退出\n", a1);
        fprintf(stderr, "[hle] 说明 CRT 初始化判定失败（旧版 Windows 或缺少 API）\n");
        /* VITA_NO_EXIT：游戏内部有 _exit(0) 的主动退出路径。
         * Vita 上只记录不退出，否则就是应用瞬间关闭。*/
#ifdef __vita__
        fprintf(stderr, "[hle] ExitProcess 被调用（Vita 不退出）\n");
        return 1;
#else
        hle_dump_stats(); _Exit(0);
#endif
    }
    return 0;
}

static int com_dispatch(X86Guest *g, uint32_t stub);
/* ARGN_FIX: 修正 argn 表中已知错误的导入（否则 ESP 漂移）*/
static unsigned short argn_of(unsigned id) { return g_hle_argn[id]; }

int g_memscan_pending = 0;
uint32_t g_memscan_hint = 0;

/* MEMSCAN_IMPL: 在客体内存里搜索提示值，打印其附近的 DWORD，
   用于定位游戏解析 .p 索引后建成的条目表。 */
static void memscan_run(X86Guest *g)
{
    uint32_t hit = 0, addr;
    uint32_t lo = 0x00800000u, hi;
    if (!g->mem || g->mem_size < lo + 16u) return;
    hi = g->mem_size - 64u;
    /* MEMSCAN_V2: 搜索 "FilePacHeaderA" 字符串，找到每个包的头部副本，
       再把它附近的 DWORD 打出来（解析后的表通常紧邻或在指针链上）。 */
    fprintf(stderr, "[memscan] 搜索 \"FilePacHeader\" ... hint=0x%08X\n", g_memscan_hint);
    for (addr = lo; addr < hi; addr += 4u) {
        if (g->mem[addr] != 'F' || g->mem[addr + 1] != 'i' ||
            g->mem[addr + 2] != 'l' || g->mem[addr + 3] != 'e' ||
            g->mem[addr + 4] != 'P' || g->mem[addr + 5] != 'a' ||
            g->mem[addr + 6] != 'c') continue;
        {
            int k;
            fprintf(stderr, "[memscan] 头部副本 @0x%08X\n   前:", addr);
            for (k = -8; k < 0; k++)
                fprintf(stderr, " %08X", RD32(g, addr + (uint32_t)(k * 4)));
            fprintf(stderr, "\n   头:");
            for (k = 0; k < 13; k++)
                fprintf(stderr, " %08X", RD32(g, addr + (uint32_t)(k * 4)));
            fprintf(stderr, "\n");
        }
        if (++hit >= 3u) break;
    }
    if (!hit) fprintf(stderr, "[memscan] 没有命中\n");
    /* MEMSCAN3: dump 包容器与包对象（解析后的结构在这里） */
    {
        uint32_t cb = RD32(g, 0x0076E9C4u + 8u);
        uint32_t ce = RD32(g, 0x0076E9C4u + 12u);
        int n = 0, k;
        fprintf(stderr, "[pkgvec] 0x76E9C4: %08X %08X %08X %08X  (begin=0x%08X end=0x%08X)\n",
                RD32(g, 0x0076E9C4u), cb, ce, RD32(g, 0x0076E9C4u + 16u), cb, ce);
        for (addr = cb; addr + 4u <= ce && n < 10; addr += 4u) {
            uint32_t obj = RD32(g, addr);
            if (obj < 0x1000u || obj + 128u >= g->mem_size) continue;
            fprintf(stderr, "[pkgobj] #%d ptr=0x%08X:\n    ", n, obj);
            for (k = 0; k < 24; k++)
                fprintf(stderr, " %08X", RD32(g, obj + (uint32_t)(k * 4)));
            fprintf(stderr, "\n");
            n++;
        }
        if (!n) fprintf(stderr, "[pkgobj] 容器为空或未初始化\n");
    }
    fprintf(stderr, "[memscan] 结束\n");
}

/* SURF767: 游戏的光栅化从 [0x767448] 取目标表面，再读 [+0x28] 作为像素指针。
 * 实测该全局恒为 0 → 画到空指针 → 屏幕永远黑。
 * 这里造一个假表面对象（指向一块 640x480 BGRA 缓冲）并填进去。 */
static uint32_t g_surf767_buf = 0;
static void surf767_setup(X86Guest *g)
{
    uint32_t obj;
    extern uint32_t hle_heap_alloc(uint32_t);
    if (RD32(g, 0x00767448u) != 0u && g_surf767_buf) return;
    if (!g_surf767_buf)
        g_surf767_buf = hle_heap_alloc(640u * 480u * 4u);
    if (!g_surf767_buf) return;
    obj = HLE_COM_OBJ_BASE + 0x8000u;                 /* 专用表面对象 */
    if (obj + 0x40u >= g->mem_size) return;
    memset(X86PTR2(g, obj), 0, 0x40);
    WR32(g, obj + 0x28u, g_surf767_buf);              /* 像素指针 */
    WR32(g, obj + 0x20u, 640u);
    WR32(g, obj + 0x24u, 480u);
    WR32(g, 0x00767448u, obj);
    fprintf(stderr, "[surf767] 目标表面 obj=0x%08X buf=0x%08X\n", obj, g_surf767_buf);
}
uint32_t hle_surf767_buf(void) { return g_surf767_buf; }

int hle_dispatch(X86Guest *g, uint32_t stub) {
    /* Same uncontended critical-section semantics as hle_impl. The
       asynchronous pump must still run when any work is pending. */
    if ((stub==HLE_BASE+17u*HLE_STEP || stub==HLE_BASE+19u*HLE_STEP) &&
        RD32(g,0x55d1d0u)==1u && g_q_head>=g_q_n && RD32(g,g->r[4]+4)!=0x76e9d4u) {
        g->r[0]=0;g->r[4]+=8u;return 1;
    }   /* HOTSTACK */
    extern int mb_d3dx_math(X86Guest *,uint32_t);
    if(stub-0x10000da0u<=320u && mb_d3dx_math(g,stub))return 1;
    { static int _s767 = 0;
      if (!_s767) { _s767 = 1; surf767_setup(g); } }
    if (g_memscan_pending > 0) {
        if (--g_memscan_pending == 0) memscan_run(g);
    }
    { static int _hc = 0; if ((++_hc % 30000) == 0 && _hc <= 90000) {
        int _k; fprintf(stderr, "[hot] ");
        for (_k = 1; _k <= 4; _k++)
            fprintf(stderr, "0x%08X ", g_x86_hist[(g_x86_hist_i - _k) & 63]);
        fprintf(stderr, "| state=0x%X", RD32(g, 0x562A74u));
        fputc(10, stderr); } }
    if (com_dispatch(g, stub)) return 1;   /* COM 拦截层 */
    /* IAT204：包查找内部（0x4DBF73）通过 0x51B204 调用，若它没有实际效果，
     * 后续 strlen/比较可能陷入循环。这里查明它到底是哪个导入。*/
    if (stub == 0x0051B204u) {
        static unsigned _i204 = 0;
        if (_i204 < 6) { _i204++;
            fprintf(stderr, "[iat204] called from insn=0x%08X ecx=0x%08X edx=0x%08X a1=0x%08X\n",
                    g_x86_insn, g->r[1], g->r[2], RD32(g, g->r[4] + 4u)); } }
    uint32_t id;
    unsigned n;
    int r;
    if (stub == HLE_DECODE_PTR || stub == HLE_ENCODE_PTR) {
        uint32_t inv = RD32(g, g->r[4] + 4);
        /* 用恒等映射：游戏只做 encode/decode 往返，XOR 会把指针写坏（已踩：0x55DF18=0x8D00FE13）*/
        uint32_t out = inv;
        if (g_hle_ptr_log > 0) { g_hle_ptr_log--; fprintf(stderr, "[ptr] %s(0x%08X) -> 0x%08X\n", stub == HLE_ENCODE_PTR ? "Encode" : "Decode", inv, out); }
        g->r[0] = out; g->r[4] += 8u; return 1; }
    /* D3DMARK：无条件标记 Direct3DCreate9 的调用 */
    if (stub == HLE_BASE + 217u * HLE_STEP) {
        /* 设备创建紧接在此调用之后，这里重建游戏对象（它在初始化过程中被清零了）*/
        { uint32_t _o = g->mem_size - 0x00020000u, _s = g->mem_size - 0x00011000u;   /* ADDR_FIX */
          memset(X86PTR2(g, _o), 0, 0x1000);
          WR32(g, _o + 0x00u, HLE_COM_OBJ_BASE);
          WR32(g, _o + 0x24u, _s);
          WR32(g, _s + 0x00u, 0x0F001000u);
          WR32(g, _s + 0x04u, 0x0F000100u);
          /* 不再覆盖 [0x767448]：游戏自己管理对象指针 */
          fprintf(stderr, "[D3DMARK] obj rebuilt, [0x767448]=0x%08X\n", RD32(g, 0x767448u));
          fprintf(stderr, "[D3DMARK] readback [0x07F10000]=0x%08X base=0x%08X size=0x%08X\n",
                  RD32(g, _o), g->mem_base, g->mem_size); }
        fprintf(stderr, "[D3DMARK] Direct3DCreate9 -> fake IDirect3D9 0x%08X\n", HLE_COM_OBJ_BASE);
        g->r[0] = HLE_COM_OBJ_BASE;
        g->r[4] += 4u + 4u;   /* pop return address + 1 arg */
        return 1; }
    if (stub == HLE_MSGBOX) { g->r[4] += 4u + 16u; g->r[0] = 1; return 1; }
    if (stub == HLE_NULL_FN) { g->r[4] += 4u; g->r[0] = 0; return 1; }
    if (stub < HLE_BASE || stub >= HLE_BASE + HLE_COUNT * HLE_STEP) return 0;
    id = (stub - HLE_BASE) / HLE_STEP;
    if (id >= HLE_COUNT) return 0;
    g_hle_calls[id]++;
    if (g_hle_log_budget > 0) {
        uint32_t sp0 = RD32(g, g->r[4]);
        g_hle_log_budget--;
        if (g_hle_log_budget > 0) { g_hle_log_budget--;
        fprintf(stderr, "[hle] %-30s site=0x%08X esp=0x%08X [sp]=0x%08X a1=0x%08X%s\n",
                g_hle_name[id], g_x86_insn, g->r[4], sp0, RD32(g, g->r[4] + 4),
                (sp0 == 0xDEADBEEFu) ? "" : " <-t");
        }
    }
    /* CALLEE_SAVED：Windows x86 ABI 要求 EBX/ESI/EDI/EBP 在函数返回时保持不变。
     * 我们的 HLE 桩是普通 C 函数，会随意使用这些寄存器；而翻译后的客体代码
     * 默认"被调用者已保存"，于是被调函数返回后寄存器里全是垃圾。
     * 实测后果：0x4DB640 打开 .p 文件后返回 EDI，调用 0x413FB0（读）之后
     * EDI 变成 0，下一句 `CMP [EDI+0x20],0x34` 判失败 → 包挂载全部失败。
     * 这里在调用前后保存/恢复这四个寄存器。*/
    { uint32_t _sv3 = g->r[3], _sv5 = g->r[5], _sv6 = g->r[6], _sv7 = g->r[7];
      /* SLOWHLE: 实测每个文件加载约 500ms（38 KB/s），
       * 但 9,695 行日志只对应不到 1MB 缓冲，说明不是日志 IO。
       * 这里测每个 API 的真实耗时，找出吃时间的那个。*/
#ifdef __vita__
      { extern unsigned int sceKernelGetProcessTimeLow(void);
        int _t0 = sceKernelGetProcessTimeLow();
        r = hle_impl(g, id);
        { int _dt = sceKernelGetProcessTimeLow() - _t0;
          if (_dt > 20000) {
              static unsigned _sl = 0;
              if (_sl < 80u) { _sl++;
                  fprintf(stderr, "[slowhle] %s took %d ms\n",
                          g_hle_name[id], _dt / 1000);
                  fflush(stderr); } } } }
#else
      r = hle_impl(g, id);
#endif
      /* REGSAVE_SW：可用 MB_NOREGSAVE=1 关闭，用于 A/B 定位——
       * 若客体代码故意依赖被调函数改写 ESI/EDI（例如用它们传出结果），
       * 这里的恢复反而会破坏它。*/
      { static int _rs = -1;
        if (_rs < 0) { const char *_e = getenv("MB_NOREGSAVE"); _rs = (_e && _e[0] == '1') ? 0 : 1; }
        if (_rs) { g->r[3] = _sv3; g->r[5] = _sv5; g->r[6] = _sv6; g->r[7] = _sv7; } } }
    if (r == 2) { fprintf(stderr, "[hle] 程序退出\n"); return 1; }
    if (r == 0) { g->r[0] = 0; }
    /* Do not infer stdcall arity from nearby pushes or a previous
       port's stack address range. Both the main and worker stacks use
       the same import ABI. wsprintfA is caller-cleaned. */
    n = argn_of(id);
    g->r[4] += 4u + (uint32_t)n * 4u;
    return 1;
}

void hle_dump_stats(void) {
    int i;
    fprintf(stderr, "[hle] 调用统计：\n");
    for (i = 0; i < HLE_COUNT; i++)
        if (g_hle_calls[i])
            fprintf(stderr, "   %-40s %u\n", g_hle_name[i], g_hle_calls[i]);
}

/* DUMPOBJ: 打印 guest 对象的前 n 个 dword */
void dump_obj_fields(X86Guest *g, uint32_t base, int n) {
    int k;
    if (!base) { fprintf(stderr, "[dump] null\n"); return; }
    fprintf(stderr, "[dump] obj=0x%08X\n", base);
    for (k = 0; k < n; k++)
        fprintf(stderr, "[dump]  +%02X = 0x%08X\n", k * 4, RD32(g, base + (uint32_t)k * 4u));
}

/* DBGX: 无格式串调试（避免生成器里的转义问题）*/
void dbgx(const char *tag, unsigned a, unsigned b) {
    static unsigned samples;
    if(samples<12){++samples;fprintf(stderr, "[dbg] %s a=%08X b=%08X\n", tag, a, b);}
}

/* TSTAT：导出线程队列状态，供看门狗观察是否在线程泵上打转。*/
int hle_thread_stat(void)
{
    return g_q_head * 1000 + g_q_n;
}

/* DUMP_ALL_IMPORTS：列出所有调用次数 > 100 的导入 */
void hle_dump_all_imports(void)
{
    int i;
    fprintf(stderr, "[imports] ");
    for (i = 0; i < HLE_COUNT; i++) {
        if (g_hle_calls[i] > 100u) {
            const char *p2 = strrchr(g_hle_name[i], '!');
            fprintf(stderr, "%s=%u ", p2 ? p2 + 1 : g_hle_name[i], (unsigned)g_hle_calls[i]);
        }
    }
    fprintf(stderr, "\n");
}

/* HLEDUMPTOP：打印导入调用次数最高的前 6 个，用于定位"疯狂空转"的那个 API。*/
void hle_dump_top(void)
{
    int i, k;
    unsigned long best[6] = {0,0,0,0,0,0};
    int bi[6] = {-1,-1,-1,-1,-1,-1};
    for (k = 0; k < 6; k++) {
        for (i = 0; i < HLE_COUNT; i++) {
            if (g_hle_calls[i] > best[k]) { best[k] = g_hle_calls[i]; bi[k] = i; }
        }
        if (bi[k] >= 0) g_hle_calls[bi[k]] = 0;   /* 取走清零，下次看增量 */
    }
    fprintf(stderr, "[hletop] ");
    for (k = 0; k < 6; k++) {
        if (bi[k] >= 0 && best[k]) fprintf(stderr, "%s=%lu ", g_hle_name[bi[k]], best[k]);
    }
    fprintf(stderr, "\n");
}


/* SUPER_TEX: 光栅化器从纹理对象的哪个偏移读像素，我们此前一直没确定。
 * 这里造一个对象：所有可能的"像素指针"偏移都指向同一块真实渐变缓冲，
 * 宽高/跨度等常见偏移也都填好。如果画面出现渐变，就说明命中。 */
uint32_t hle_super_tex(void)
{
    static uint32_t obj = 0;
    static uint32_t buf = 0;
    X86Guest *g = g_valid_guest;
    if (!g) return 0;
    if (obj) return obj;

    { extern uint32_t hle_heap_alloc(uint32_t);
      uint32_t need = 1024u * 512u * 4u;          /* 足够大，兼容各种尺寸 */
      buf = hle_heap_alloc(need);
      if (!buf) return 0;
      { unsigned y, x;
        unsigned char *d = X86PTR(g, buf, need);
        if (!d) return 0;
        for (y = 0; y < 512u; y++)
            for (x = 0; x < 1024u; x++) {
                unsigned char *p = d + ((size_t)y * 1024u + x) * 4u;
                p[0] = (unsigned char)(x & 0xFF);        /* B */
                p[1] = (unsigned char)(y & 0xFF);        /* G */
                p[2] = (unsigned char)(255u - (x & 0xFF)); /* R */
                p[3] = 0xFF;
            } }

      obj = HLE_COM_OBJ_BASE + 0x30000u;         /* 专用对象区 */
      if (obj + 0x200u < g->mem_size) {
          memset(X86PTR(g, obj, 0x200u), 0, 0x200u);
          WR32(g, obj + 0x00u, HLE_COM_VT_BASE + 0x400u);  /* vtable */
          WR32(g, obj + 0x04u, buf);   /* 常见: +4 = 像素 */
          WR32(g, obj + 0x08u, buf);   /* 常见: +8 */
          WR32(g, obj + 0x0Cu, buf);
          WR32(g, obj + 0x10u, buf);
          WR32(g, obj + 0x20u, 1024u);
          WR32(g, obj + 0x24u, 512u);
          WR32(g, obj + 0x28u, buf);   /* 最可能: +0x28 = 像素 */
          WR32(g, obj + 0x2Cu, 1024u * 4u);
          WR32(g, obj + 0x30u, 1024u);
          WR32(g, obj + 0x34u, buf);   /* 我们自己 LockRect 用的 */
          WR32(g, obj + 0x38u, 1024u);
          WR32(g, obj + 0x3Cu, 512u);
          WR32(g, obj + 0x40u, buf);
          WR32(g, obj + 0x44u, 1024u * 4u);
          WR32(g, obj + 0x48u, buf);
          fprintf(stderr, "[supertex] obj=0x%08X buf=0x%08X（所有偏移都指向渐变）\n", obj, buf);
      } }
    return obj;
}
