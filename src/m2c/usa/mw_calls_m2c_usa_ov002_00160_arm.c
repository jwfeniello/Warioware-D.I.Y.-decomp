/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRankedRecordValue2E315 ov002_021eb57c_usa_m2c
#define GetRankedRecordValue2DD75 ov002_021eb5b0_usa_m2c
#define ClampInt_021eaaec ov002_021eaaec_usa_m2c
#define SetMenuZoomScale ov002_021eb3fc_usa_m2c
#define ResetScriptSceneGlobals ov002_021ec758_usa_m2c
#define MathOp208f764ThenConvert target_0208f6e8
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


extern M2C_UNK target_020c94f4;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2cac;
s32 MathOp208f764ThenConvert();

s32 GetRankedRecordValue2E315(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_ip;

    temp_ip = (arg2 * 0x30) + ((arg1 * 0x1E0) + arg0);
    if (M2C_FIELD(temp_ip, s8 *, 0x2E315) != -1) {
        return (s32) M2C_FIELD(temp_ip, u16 *, 0x2E316);
    }
    return -1;
}

s32 GetRankedRecordValue2DD75(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_ip;

    temp_ip = (arg2 * 0x30) + ((arg1 * 0x1E0) + arg0);
    if (M2C_FIELD(temp_ip, s8 *, 0x2DD75) != -1) {
        return (s32) M2C_FIELD(temp_ip, u16 *, 0x2DD76);
    }
    return -1;
}

void ClampInt_021eaaec(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void SetMenuZoomScale(void *arg0) {
    s32 temp_r0;

    temp_r0 = MathOp208f764ThenConvert(M2C_FIELD(arg0, s32 *, 0x2DC7C));
    M2C_FIELD(&target_020c94f4, s32 *, 0x94) = temp_r0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x98) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x9C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xA0) = temp_r0;
}

void ResetScriptSceneGlobals(void) {
    target_021a2c38 = 0;
    target_021a2c54 = 0;
    target_021a2c6c = 0;
    target_021a2c70 = 0;
    target_021a2c78 = 0;
    target_021a2c80 = 0;
    target_020c0b70 = 0x78;
    target_020c0b74 = 0;
    target_021a2cac = 0;
    target_021a2c44 = 4;
}

