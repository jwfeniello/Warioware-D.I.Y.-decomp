/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsChildWidgetTouchable main_0200df5c_usa_m2c_consensus_sweep_sp2p4_volatile
#define UpdateWidgetIfVisible main_0200dfd4_usa_m2c_consensus_sweep_sp2p4_natural
#define UpdateWidgetTouchButtonState target_0200e56c
#define InvokeWidgetCallback target_0200e814
#define UpdateWidgetAndPlaySound target_0200e854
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
s32 UpdateWidgetTouchButtonState(void *, s32, s32);
void InvokeWidgetCallback(void *);
void UpdateWidgetAndPlaySound(void *);

s32 IsChildWidgetTouchable(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_ip;
    u8 temp_lr;

    if (((u32) (VOL_FIELD(arg0, u8 *, 0x20) << 0x1A) >> 0x1F) == 0) {
        return 0;
    }
    if (VOL_FIELD(arg0, s32 *, 0x58) == 0) {
        return 0;
    }
    temp_lr = VOL_FIELD(arg0, u8 *, 0x20);
    if ((((u32) (temp_lr << 0x1C) >> 0x1F) == 0) || (temp_ip = VOL_FIELD(arg0, u8 *, 0x40), (((u32) (temp_ip << 0x1F) >> 0x1F) == 0))) {
        return 0;
    }
    if ((((u32) (temp_lr << 0x18) >> 0x1F) != 0) || (((u32) (temp_ip << 0x1E) >> 0x1F) != 0)) {
        return 0;
    }
    return UpdateWidgetTouchButtonState(arg0, arg1, arg2);
}

void UpdateWidgetIfVisible(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x20) << 0x1A) >> 0x1F) == 0) {
        return;
    }
    UpdateWidgetAndPlaySound(arg0);
    InvokeWidgetCallback(arg0);
}

