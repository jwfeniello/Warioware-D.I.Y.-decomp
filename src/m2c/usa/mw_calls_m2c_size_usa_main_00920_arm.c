/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartChannelSendRequest main_0201fb20_usa_m2c
#define MemCopyWrapper target_0201856c
#define RequestChannelState target_0201ef74
#define Wireless_HandleChannelStateResponse target_020207e4
#define WM_StartMP target_0209f8ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyWrapper();
 RequestChannelState();
extern M2C_UNK Wireless_HandleChannelStateResponse;
s32 WM_StartMP();

s32 StartChannelSendRequest(void *arg0) {
    if ((u32) M2C_FIELD(arg0, u8 *, 0x34) > 0xAU) {
        MemCopyWrapper(0x2063);
    }
    if (WM_StartMP(&Wireless_HandleChannelStateResponse, M2C_FIELD(arg0, s32 *, 0x10), (u16) M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, s32 *, 0x18), (s32) (u16) M2C_FIELD(arg0, s32 *, 0x1C), (s32) M2C_FIELD(arg0, u8 *, 0x34)) == 2) {
        return 1;
    }
    RequestChannelState(arg0, 5);
    return 2;
}

