/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strcmp target_020ab570
#define gsifree target_0205122c
#define OperatorDelete_020b1754 target_020b1754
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


 gsifree();
 target_02072db8();
 target_02073340();
 target_020734d4();
 target_02073564();
 target_02073ec0();
 OperatorDelete_020b1754();
extern M2C_UNK target_020c6b8c;
s32 strcmp();

void main_02073634_usa_m2c(s32 *arg0, s32 *arg1) {
    OperatorDelete_020b1754(*arg0, *arg1);
}

s32 main_020729d0_usa_m2c(s32 arg0) {
    if ((strcmp(arg0, M2C_FIELD(&target_020c6b8c, s32 *, 0x7C)) == 0) || (strcmp(arg0, M2C_FIELD(&target_020c6b8c, s32 *, 0x80)) == 0)) {
        return 1;
    }
    return 0;
}

void main_02073648_usa_m2c(s32 *arg0) {
    gsifree(*arg0);
}

void main_02073624_usa_m2c(s32 *arg0) {
    target_02073ec0(*arg0);
}

void main_020735a4_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        return;
    }
    target_02073340(arg0, 0);
    target_020734d4(arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) > 0) {
        target_02073564(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) != 0) {
        return;
    }
    M2C_FIELD(arg0, M2C_UNK (**)(void *, M2C_UNK, M2C_UNK, s32), 0x44)(arg0, 2, 0, M2C_FIELD(arg0, s32 *, 0x48));
}

void main_02073094_usa_m2c(s32 arg0) {
    target_02072db8(arg0 + 0x14);
    target_02072db8(arg0 + 8);
}

