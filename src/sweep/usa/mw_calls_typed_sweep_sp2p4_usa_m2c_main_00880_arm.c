/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetChannelBuffer main_0201eb90_usa_m2c_sweep_sp2p4_byte
#define ResetChannelBuffers main_0201f6f8_usa_m2c_sweep_sp2p4_natural
#define MemCopyWrapper target_0201856c
#define ResetChannelPacketState target_0201e9c0
#define ResetChannelState target_0201eb10
#define RequestChannelState target_0201ef74
#define MemCopyAsm target_020956d8
#define SendWirelessTouchCommand target_0201f3d4
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define WM_GetDispersionBeaconPeriod target_0209eb6c
#define WM_GetNextTgid target_0209ede8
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 MemCopyWrapper();
 ResetChannelPacketState();
 ResetChannelState();
 RequestChannelState();
 MemCopyAsm();
extern s32 SendWirelessTouchCommand();
s16 GetReceiveBufferSize();
s16 GetSendBufferSize();
s16 WM_GetDispersionBeaconPeriod();
s16 WM_GetNextTgid();

void * GetChannelBuffer(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xC) != 0) {
        MemCopyWrapper(0x1A8F);
    }
    return ((void *)arg0) + 0x20;
}

s32 ResetChannelBuffers(void *arg0) {
    u16 sp0;
    void *temp_r4;

    sp0 = 1;
    ResetChannelPacketState();
    ResetChannelState(arg0);
    temp_r4 = M2C_FIELD(arg0, void **, 0x1A5C);
    MemCopyAsm(arg0 + 0x1758, arg0 + 0x1A64, 0x70);
    M2C_FIELD(temp_r4, void **, 0) = (void *) (arg0 + 0x1A64);
    M2C_FIELD(temp_r4, s16 *, 4) = 0x70;
    M2C_FIELD(temp_r4, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(temp_r4, s16 *, 0xC) = WM_GetNextTgid();
    M2C_FIELD(temp_r4, s16 *, 0xE) = (s16) M2C_FIELD(arg0, u8 *, 0x1A60);
    M2C_FIELD(temp_r4, s16 *, 0x10) = (s16) M2C_FIELD(arg0, u8 *, 0x24);
    M2C_FIELD(temp_r4, s16 *, 0x12) = 0;
    M2C_FIELD(temp_r4, s16 *, 0x14) = 0;
    M2C_FIELD(temp_r4, s16 *, 0x18) = WM_GetDispersionBeaconPeriod();
    M2C_FIELD(temp_r4, s16 *, 0x32) = 0;
    M2C_FIELD(temp_r4, s16 *, 0x34) = GetReceiveBufferSize(M2C_FIELD(arg0, s32 *, 0x1750));
    M2C_FIELD(temp_r4, s16 *, 0x36) = GetSendBufferSize(M2C_FIELD(arg0, s32 *, 0x1750));
    M2C_FIELD(arg0, s8 *, 0x17C9) = 0;
    M2C_FIELD(arg0, s16 *, 0x1B48) = 0x65;
    M2C_FIELD(arg0, s16 *, 0x1B4A) = 0;
    if (SendWirelessTouchCommand(arg0, &sp0) == 0) {
        if ((u32) sp0 > 0x10U) {
            MemCopyWrapper(0x1ECC);
        }
        RequestChannelState(arg0, 5);
        return 2;
    }
    return 1;
}

