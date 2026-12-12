/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define strcmp target_020ab570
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


 FreeEntryListWithCallbacks();
 target_02060b9c();
 target_02060bcc();
 target_02061350();
 target_0206a23c();
 strcmp();
extern M2C_UNK target_020c503c;
extern u8 target_020c51d8;
extern u8 target_020c51f0;
extern u8 target_020c51fc;
extern u8 target_020c5204;
s32 target_0206a028();

void main_02064d18_usa_m2c(s32 *arg0, s32 *arg1) {
    strcmp(*arg0, *arg1);
}

s32 main_02063a80_usa_m2c(M2C_UNK **arg0, void *arg1) {
    M2C_UNK *temp_r4;

    temp_r4 = *arg0;
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x5E8) > 0) {
        target_02060b9c(arg0, arg1, &target_020c51d8);
        target_02060bcc(arg0, arg1, M2C_FIELD(temp_r4, s32 *, 0x198));
        target_02060b9c(arg0, arg1, M2C_FIELD(temp_r4, u8 **, 0x5E0));
        target_02060b9c(arg0, arg1, &target_020c51f0);
        target_02060bcc(arg0, arg1, M2C_FIELD(temp_r4, s32 *, 0x1A4));
        target_02060b9c(arg0, arg1, &target_020c51fc);
        M2C_FIELD(temp_r4, s32 *, 0x5E8) = 0;
    }
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x5F8) > 0) {
        target_02060b9c(arg0, arg1, &target_020c5204);
        target_02060bcc(arg0, arg1, M2C_FIELD(temp_r4, s32 *, 0x198));
        target_02060b9c(arg0, arg1, M2C_FIELD(temp_r4, u8 **, 0x5F0));
        target_02060b9c(arg0, arg1, &target_020c51fc);
        M2C_FIELD(temp_r4, s32 *, 0x5F8) = 0;
    }
    return 0;
}

void main_02064cf4_usa_m2c(void **arg0) {
    void *temp_r4;

    temp_r4 = *arg0;
    if (M2C_FIELD(temp_r4, s32 *, 0x3B4) == 0) {
        return;
    }
    FreeEntryListWithCallbacks();
    M2C_FIELD(temp_r4, s32 *, 0x3B4) = 0;
}

s32 main_02062b18_usa_m2c(M2C_UNK **arg0) {
    s32 sp0;
    M2C_UNK *temp_r4;
    s32 temp_r0;

    temp_r4 = *arg0;
    temp_r0 = target_0206a028(arg0, M2C_FIELD(temp_r4, s32 *, 0x1F0), &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (sp0 == 4) {
        target_0206a23c(arg0, 0x107, &target_020c503c);
        target_02061350(arg0, 4, 1);
        return 4;
    }
    if (sp0 == 0) {
        return 0;
    }
    M2C_FIELD(temp_r4, s32 *, 0x1F4) = 2;
    return 0;
}

