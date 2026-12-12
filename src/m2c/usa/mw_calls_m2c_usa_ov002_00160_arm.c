/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRankedRecordValue2E315 ov002_021eb57c_usa_m2c
#define GetRankedRecordValue2DD75 ov002_021eb5b0_usa_m2c
#define ClampInt_021eaaec ov002_021eaaec_usa_m2c
#define SetMenuZoomScale ov002_021eb3fc_usa_m2c
#define ResetScriptSceneGlobals ov002_021ec758_usa_m2c
#define gScreens target_020c94f4
#define gPlayTempo target_020c0b70
#define gPlayList target_020c0b74
#define gPlayMode target_021a2c38
#define gPlayMaxLives target_021a2c44
#define gPlayGame target_021a2c54
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define gPlayListLength target_021a2cac
#define MathOp208f764ThenConvert target_0208f6e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gScreens;
extern s32 gPlayTempo;
extern s32 gPlayList;
extern s32 gPlayMode;
extern s32 gPlayMaxLives;
extern s32 gPlayGame;
extern s32 gPlayHighScores;
extern s32 gPlayHighScoreCount;
extern s32 gPlaySet;
extern s32 gPlayRoundRule;
extern s32 gPlayListLength;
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
    M2C_FIELD(&gScreens, s32 *, 0x94) = temp_r0;
    M2C_FIELD(&gScreens, s32 *, 0x98) = 0;
    M2C_FIELD(&gScreens, s32 *, 0x9C) = 0;
    M2C_FIELD(&gScreens, s32 *, 0xA0) = temp_r0;
}

void ResetScriptSceneGlobals(void) {
    gPlayMode = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayTempo = 0x78;
    gPlayList = 0;
    gPlayListLength = 0;
    gPlayMaxLives = 4;
}

