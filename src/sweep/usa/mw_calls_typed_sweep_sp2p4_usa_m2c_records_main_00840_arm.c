/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChannelTransitionIfIdle main_0201dba4_usa_m2c_records_sweep_sp2p4_natural
#define RequestChannelDrain main_0201dbf8_usa_m2c_records_sweep_sp2p4_natural
#define QueueChannelTransition target_0201e300
#define MemCopyWrapper target_0201856c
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

struct Data_RequestChannelTransitionIfIdle_arg0 {
    u8 padding_0[9080];
    u32 field_2378;
    u8 padding_237c[67];
    u8 field_23bf;
};
struct Data_RequestChannelDrain_arg0 {
    u8 padding_0[9080];
    u32 field_2378;
    u8 padding_237c[67];
    u8 field_23bf;
    u8 field_23c0;
};
struct Data_QueueChannelTransition_arg0 {
    u8 padding_0[9164];
    u32 field_23cc;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 QueueChannelTransition(struct Data_QueueChannelTransition_arg0 *, s32);
void MemCopyWrapper(s32);

void RequestChannelTransitionIfIdle(struct Data_RequestChannelTransitionIfIdle_arg0 *arg0) {
    if ((arg0->field_23bf == 0) && (arg0->field_2378 == 0)) {

    } else {
        MemCopyWrapper(0x1556);
    }
    if ((arg0->field_23bf == 0) && (arg0->field_2378 == 0)) {
        QueueChannelTransition((struct Data_QueueChannelTransition_arg0 *) arg0, 3);
    }
}

void RequestChannelDrain(struct Data_RequestChannelDrain_arg0 *arg0) {
    if ((arg0->field_23bf == 0) && (arg0->field_2378 == 0)) {
        return;
    }
    if (arg0->field_23c0 == 0) {
        arg0->field_23c0 = 1;
    }
}

