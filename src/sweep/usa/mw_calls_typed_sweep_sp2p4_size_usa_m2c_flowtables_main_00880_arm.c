/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyChannelDataAndRequestState main_0201f498_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define RequestChannelState target_0201ef74
#define MemCopyWrapper target_0201856c
#define Wireless_HandleLinkEvent target_0201fea0
#define WM_Init target_0209dde0
#define WM_SetPortCallback target_0209e784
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK MemCopyWrapper();
extern M2C_UNK Wireless_HandleLinkEvent;
s32 WM_Init();
s32 WM_SetPortCallback();
void RequestChannelState();

s32 CopyChannelDataAndRequestState(void *arg0) {
    u32 var_r6;

    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {
        MemCopyWrapper(0x1DBA);
    }
    if (WM_Init(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, u8 *, 0x35)) != 0) {
        RequestChannelState(arg0, 1);
        return 2;
    }
    var_r6 = 0;
    while (var_r6 < 0x10U) {
        if ((var_r6 == 0xC) && (WM_SetPortCallback((u16) var_r6, &Wireless_HandleLinkEvent, 0) != 0)) {
            RequestChannelState(arg0, 1);
            return 2;
        }
        var_r6 += 1;
    }
    return 0;
}

