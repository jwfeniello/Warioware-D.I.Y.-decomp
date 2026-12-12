/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsStorageFlag2Clear main_02039df4_usa_m2c
#define DestructWidget_0203a420 main_0203a420_usa_m2c
#define GetScenePromptConfig main_0203a2dc_usa_m2c
#define IsSceneEnabled main_02039dbc_usa_m2c
#define DestroySoundHandle target_02005b70
#define DoNothing_02009ec8 target_02009ec8
#define DestroyMemberAt20 target_0200cd04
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


 DestroySoundHandle();
 DoNothing_02009ec8();
 DestroyMemberAt20();
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a4d24;
extern s32 target_021a2c24;

s32 IsStorageFlag2Clear(void) {
    if (!(M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 2)) {
        return 1;
    }
    return 0;
}

s32 DestructWidget_0203a420(s32 arg0) {
    DoNothing_02009ec8(arg0 + 0xC8);
    DestroySoundHandle(arg0 + 0xC0);
    DestroyMemberAt20(arg0 + 0x24);
    return arg0;
}

void GetScenePromptConfig(void *arg0, u32 arg1) {
    u32 temp_r1;

    M2C_FIELD(arg0, u32 *, 0x170) = arg1;
    M2C_FIELD(arg0, s32 *, 0x178) = 0;
    M2C_FIELD(arg0, s8 *, 0x188) = 0;
    temp_r1 = M2C_FIELD(arg0, u32 *, 0x170);
    switch (temp_r1) {
    default:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        M2C_FIELD(arg0, s32 *, 0x18C) = 0;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        M2C_FIELD(arg0, s32 *, 0x18C) = 1;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        M2C_FIELD(arg0, s32 *, 0x18C) = 2;
        break;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(&target_021a2b3c, u8 *, 5) = (u8) (M2C_FIELD(&target_021a2b3c, u8 *, 5) & ~4);
}

s32 IsSceneEnabled(void) {
    if (!(M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 2) || (target_021a2c24 != 0)) {
        return 1;
    }
    return 0;
}

