/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataB target_02091b44
#define LoadSubBg0ScreenData target_02091ae4
#define LoadBgCharDataC target_02091d84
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


 LoadBgScreenDataB();
 target_02229e60();
 target_0224312c();
 target_022432e8();
 target_02243454();
 target_022438d8();
M2C_UNK LoadSubBg0ScreenData();
M2C_UNK LoadBgCharDataC();
M2C_UNK target_02250ac4();
M2C_UNK target_02250cf8();
extern M2C_UNK target_02250ca8;
extern s32 target_022556f8;
extern u8 target_0225566c;
extern void *target_022556b4;
s32 target_0222a058();
s32 target_0222dec0();
s32 target_02242ec8();
u16 * target_0222e034();
void * target_022438b4();

s32 ov030_02229dc8_usa_m2c(void) {
    if (target_0225566c == 0) {
        return 0;
    }
    target_0224312c(1);
    target_0225566c = 0;
    return 1;
}

void ov030_0222a30c_usa_m2c(void) {
    target_022438d8(&target_022556b4);
}

void ov030_0222a294_usa_m2c(void) {
    s32 temp_r0;

    target_022556b4 = target_022438b4(0xC0, 4);
    target_02229e60(target_02250cf8, LoadBgCharDataC);
    temp_r0 = target_0222dec0();
    switch (temp_r0) {
    case 0:
        target_02229e60(M2C_FIELD(&target_02250ca8, M2C_UNK (**)(void *, M2C_UNK, s32), 0), LoadBgScreenDataB);
        return;
    case 1:
        target_02229e60(M2C_FIELD(&target_02250ca8, M2C_UNK (**)(void *, M2C_UNK, s32), 4), LoadBgScreenDataB);
        return;
    }
}

s32 ov030_02229cf4_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s32 temp_r4;
    u16 *temp_r5;

    if (target_0225566c != 0) {
        return 0;
    }
    target_02229e60(target_02250ac4, LoadSubBg0ScreenData);
    *(s32 *)0x04001010 = 0x01920000;
    temp_r4 = target_02242ec8(1, 0);
    temp_r5 = target_0222e034(target_022556f8, arg0, arg1, arg2);
    target_022432e8(temp_r4, 0x14U, 0U, 0xD8U, 0x40, 2, target_0222a058(), temp_r5);
    target_02243454(temp_r4);
    target_0225566c = 1;
    return 1;
}

