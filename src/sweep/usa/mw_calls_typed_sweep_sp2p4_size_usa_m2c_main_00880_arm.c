/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartChannelReceiveRequest main_0201f680_usa_m2c_sweep_sp2p4_byte_s
#define MemCopyWrapper target_0201856c
#define ResetChannelState target_0201eb10
#define RequestChannelState target_0201ef74
#define Wireless_HandleConnectEvent target_02020334
#define WM_StartConnectEx target_0209f4e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyWrapper();
 ResetChannelState();
 RequestChannelState();
extern M2C_UNK Wireless_HandleConnectEvent;
s32 WM_StartConnectEx();

s32 StartChannelReceiveRequest(void *arg0) {
    ResetChannelState();
    if (M2C_FIELD(arg0, u16 *, 0x2374) == 0) {
        MemCopyWrapper(0x1E82);
    }
    if (WM_StartConnectEx(&Wireless_HandleConnectEvent, ((void *)arg0) + 0x22B4, ((void *)arg0) + 0x1C78, 1, 0) == 2) {
        return 1;
    }
    RequestChannelState(arg0, 5);
    return 2;
}

