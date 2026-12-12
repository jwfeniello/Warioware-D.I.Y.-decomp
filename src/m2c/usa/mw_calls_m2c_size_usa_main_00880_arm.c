/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlagChannelEventPending main_0201ef1c_usa_m2c
#define SendChannelStateRequest main_0201f980_usa_m2c
#define MemCopyWrapper target_0201856c
#define RequestChannelState target_0201ef74
#define Wireless_HandleDisconnectEvent target_020204d8
#define WM_StartMP target_0209f8ac
#define WM_GetMPSendBufferSize target_0209e8a8
#define WM_GetMPReceiveBufferSize target_0209e914
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 MemCopyWrapper();
 RequestChannelState();
extern M2C_UNK Wireless_HandleDisconnectEvent;
s32 WM_StartMP();
u32 WM_GetMPSendBufferSize();
u32 WM_GetMPReceiveBufferSize();

void FlagChannelEventPending(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x23BC) == 0) {
        return;
    }
    if ((arg1 != 0xB) && (arg1 != M2C_FIELD(arg0, s32 *, 0x237C))) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x23BD) = 1;
    M2C_FIELD(arg0, s8 *, 0x23BE) = 1;
}

s32 SendChannelStateRequest(void *arg0) {
    if (WM_GetMPReceiveBufferSize() > (u32) M2C_FIELD(arg0, u32 *, 0x14)) {
        MemCopyWrapper(0x1FB2);
    }
    if (WM_GetMPSendBufferSize() > (u32) M2C_FIELD(arg0, u32 *, 0x1C)) {
        MemCopyWrapper(0x1FB3);
    }
    if ((u32) M2C_FIELD(arg0, u8 *, 0x34) > 0xAU) {
        MemCopyWrapper(0x1FB5);
    }
    if (WM_StartMP(&Wireless_HandleDisconnectEvent, M2C_FIELD(arg0, s32 *, 0x10), (u16) M2C_FIELD(arg0, u32 *, 0x14), M2C_FIELD(arg0, s32 *, 0x18), (s32) (u16) M2C_FIELD(arg0, u32 *, 0x1C), (s32) M2C_FIELD(arg0, u8 *, 0x34)) == 2) {
        return 1;
    }
    RequestChannelState(arg0, 3);
    return 2;
}

