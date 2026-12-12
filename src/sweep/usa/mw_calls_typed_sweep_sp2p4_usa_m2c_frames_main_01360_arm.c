/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCurrentDayNumber main_0202d37c_usa_m2c_sweep_sp2p4_frame_10
#define WaitRtcCommand_c518 target_0209c588
#define RTC_ConvertDateToDay target_0209cd70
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 WaitRtcCommand_c518();
s32 RTC_ConvertDateToDay();

u16 GetCurrentDayNumber(void) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[12];
    } frame;

    s32 var_r4;

    var_r4 = 0;
    if (WaitRtcCommand_c518(&frame.sp0) == 0) {
        var_r4 = RTC_ConvertDateToDay(&frame.sp0);
        if (var_r4 > 0xFFFF) {
            var_r4 = 0xFFFF;
        }
    }
    return (u16) var_r4;
}

