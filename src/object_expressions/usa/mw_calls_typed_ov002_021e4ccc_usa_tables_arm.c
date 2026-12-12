/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuBadgeSelection ov002_021e4ccc_usa_tables
#define RequestSceneMode target_02002298
#define gPlayMode target_021a2c38
#define GetMenuBadgeIndex target_021ec6dc
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define ResetScriptSceneGlobals target_021ec758
#define gSaveManager target_021a2d24
#define gEditLock target_021a2c24
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK RequestSceneMode();
M2C_UNK CloseSceneFileAndWaitDevice();
M2C_UNK ResetScriptSceneGlobals();
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021a57bc;
extern M2C_UNK target_021a5a97;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cc990;
extern s32 target_021a2c04;
extern s32 gEditLock;
extern s32 gPlayMode;
extern s32 gPlayHighScores;
extern s32 gPlayHighScoreCount;
extern u32 gPlaySet;
extern u32 gPlayRoundRule;
extern u32 target_021a2cc4;
s32 GetMenuBadgeIndex();

void HandleMenuBadgeSelection(void *arg0) {
    M2C_UNK var_r4;
    s32 var_r0;
    u32 var_r5;
    u8 temp_r0;

    CloseSceneFileAndWaitDevice(&gSaveManager, &target_021a5d24);
    if ((target_021a2c04 == 0) || (target_021a2c04 != 1)) {
        var_r5 = target_021a2cc4;
        var_r4 = 0x13;
        if (GetMenuBadgeIndex(arg0, var_r5) != -1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            temp_r0 = ((u8 *)&target_021a5a97)[GetMenuBadgeIndex(arg0, target_021a2cc4)];
            switch (temp_r0) {
            default:
                break;
            case 1:
                var_r5 = 0;
                break;
            case 2:
                var_r5 = 2;
                break;
            case 3:
                var_r5 = 3;
                break;
            case 4:
                var_r5 = 4;
                break;
            }
        }
        switch (var_r5) {
        default:
            break;
        case 0:
            var_r4 = 0x14;
            break;
        case 1:
            var_r4 = 0x15;
            break;
        case 2:
            var_r4 = 0x16;
            break;
        case 3:
            var_r4 = 0x17;
            break;
        case 4:
            var_r4 = 0x18;
            break;
        }
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), var_r4);
        ResetScriptSceneGlobals(arg0);
        gPlayMode = 2;
        gPlayHighScores = (target_021a2cc4 * 6) + (s32) &target_021a57bc;
        gPlayHighScoreCount = 3;
        gPlaySet = target_021a2cc4;
        gPlayRoundRule = var_r5;
        if (M2C_FIELD(&target_021cc990, s32 *, 0xD0) == 0x42) {
            gPlayMode = 0xA;
        }
    } else {
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x1A);
    }
    gEditLock = 1;
}

