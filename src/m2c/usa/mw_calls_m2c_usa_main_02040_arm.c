/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetScriptSceneActionGlobals main_0204c464_usa_m2c
#define ScriptCmdSetBooleanFlag main_0204bff0_usa_m2c
#define ReadScriptBoolean target_0204c52c
#define gKeyInput target_020c975c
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
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ReadScriptBoolean();
extern M2C_UNK gKeyInput;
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
extern u32 target_021cc99c;

void ResetScriptSceneActionGlobals(void) {
    gPlayMode = 0;
    gPlayMaxLives = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayTempo = 0x78;
    gPlayList = 0;
    gPlayListLength = 0;
}

s32 ScriptCmdSetBooleanFlag(void **arg0) {
    u8 sp0;
    s8 var_r2;

    sp0 = 0;
    ReadScriptBoolean(arg0, &sp0, &target_021cc99c);
    if (sp0 == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(&gKeyInput, s8 *, 0x78) = var_r2;
    return 1;
}

