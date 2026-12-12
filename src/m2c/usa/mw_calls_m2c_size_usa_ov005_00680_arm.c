/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferModeValid ov005_021ff718_usa_m2c
#define IsTransferModeNot1Or2 target_021e8a3c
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


s32 IsTransferModeNot1Or2();

s32 CheckTransferModeValid(void *arg0) {
    if (IsTransferModeNot1Or2(M2C_FIELD(arg0, s32 *, 0x28E7C)) == 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 0;
    }
    return 1;
}

