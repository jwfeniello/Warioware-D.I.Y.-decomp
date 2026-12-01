/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


 target_0200d75c();
 target_0200ef44();
 target_02039324();

void main_02039948_usa_context(s32 arg0) {
    target_0200ef44((void *) arg0, 0x1E, 0xC0);
    target_0200d75c(arg0 + 0x24, 0U, -1, 0, 0x58, 0);
    target_0200d75c(arg0 + 0x24, 0xCU, -1, 0, 0x58, 7);
    target_0200d75c(arg0 + 0x24, 0x18U, -1, 0, 0, 0);
}

void main_02039534_usa_context(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x23D0) = arg1;
    target_02039324(arg0, arg1);
}

