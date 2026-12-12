/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelRecordQueue_0201bb20 main_0201bb20_usa_unsigned_bounds
#define EnqueueChannelRecord target_0201b9c4
#define GetChannelSlotValue target_0201a64c
#define GetActiveChannelMask_0201996c target_0201996c
#define ClearChannelRecord target_0201b554
#define SetRecordBlockField30 target_02018c00
#define ContainsMessage target_0201b97c
#define CountActiveChannelSlots target_020199c0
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
M2C_UNK SetRecordBlockField30();
extern s32 ContainsMessage();
extern s32 EnqueueChannelRecord();
s16 GetChannelSlotValue();
s32 GetActiveChannelMask_0201996c();
u32 CountActiveChannelSlots();
void ClearChannelRecord();
void target_0201bb20();

void UpdateChannelRecordQueue_0201bb20(s32 *arg0, u8 arg1, s8 arg2) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        u8 sp4;
        s8 sp5;
        s16 sp6;
        u8 pad_8[8];
        u8 sp10;
        u8 pad_11[7];
    } frame;





    s32 var_r0;
    s32 var_r8;
    u8 var_r7;

    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 3;
    frame.sp4 = arg1;
    frame.sp5 = arg2;
    frame.sp6 = GetChannelSlotValue(arg0, arg1);
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 <= 0U) {
        var_r8 = 1;
    } else {
        var_r8 = GetActiveChannelMask_0201996c(arg0, 0);
    }
    var_r7 = 0;
    do {
        if (var_r8 & (1 << var_r7)) {
            frame.sp10 = var_r7;
            EnqueueChannelRecord((s32) arg0, &frame.sp0);
        }
        var_r7 += 1;
    } while ((u32) var_r7 < 0x10U);
}
