/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02244c20();
extern void *target_02255668;
void target_02229988();
void target_02229b14();

void ov030_02229764_usa_m2c(void) {
    M2C_FIELD(target_02255668, s8 *, 0x19) = 1;
    target_02244c20(M2C_FIELD(target_02255668, s32 *, 0xC), target_02229b14);
}

void ov030_022297a8_usa_m2c(s8 arg0) {
    if (M2C_FIELD(target_02255668, s8 *, 0x16) == -1) {
        M2C_FIELD(target_02255668, s8 *, 0x16) = arg0;
    }
}

void ov030_02229938_usa_m2c(s32 arg0) {
    M2C_FIELD(target_02255668, s8 *, 0x16) = -1;
    M2C_FIELD(target_02255668, u16 *, 0x14) = (u16) (M2C_FIELD(target_02255668, u16 *, 0x14) + 1);
    if ((u32) M2C_FIELD(target_02255668, u16 *, 0x14) < 4U) {
        return;
    }
    M2C_FIELD(target_02255668, u16 *, 0x14) = 0U;
    target_02244c20(arg0, target_02229988);
}

