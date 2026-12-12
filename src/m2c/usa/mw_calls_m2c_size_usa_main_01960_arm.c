/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeMenuWindowCoordinates main_02046830_usa_m2c
#define ProcessTextBuffer target_02046980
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


 ProcessTextBuffer();

void ComputeMenuWindowCoordinates(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    if (arg1 & 0x10) {
        M2C_FIELD(arg0, u8 *, 0xC8) = (u8) ((M2C_FIELD(arg0, u8 *, 0xC8) & ~1) | 1);
        if (arg2 & 1) {
            M2C_FIELD(arg0, u8 *, 0xC8) = (u8) (M2C_FIELD(arg0, u8 *, 0xC8) | 2);
            M2C_FIELD(arg0, s32 *, 0xD4) = 0x04000040;
        } else if (arg2 & 2) {
            M2C_FIELD(arg0, u8 *, 0xC8) = (u8) (M2C_FIELD(arg0, u8 *, 0xC8) & ~2);
            M2C_FIELD(arg0, s32 *, 0xD4) = 0x04000042;
        }
    } else if (arg1 & 0x20) {
        M2C_FIELD(arg0, u8 *, 0xC8) = (u8) (M2C_FIELD(arg0, u8 *, 0xC8) & ~1);
        if (arg2 & 1) {
            M2C_FIELD(arg0, u8 *, 0xC8) = (u8) (M2C_FIELD(arg0, u8 *, 0xC8) | 2);
            M2C_FIELD(arg0, s32 *, 0xD4) = 0x04001040;
        } else if (arg2 & 2) {
            M2C_FIELD(arg0, u8 *, 0xC8) = (u8) (M2C_FIELD(arg0, u8 *, 0xC8) & ~2);
            M2C_FIELD(arg0, s32 *, 0xD4) = 0x04001042;
        }
    }
    ProcessTextBuffer();
}

