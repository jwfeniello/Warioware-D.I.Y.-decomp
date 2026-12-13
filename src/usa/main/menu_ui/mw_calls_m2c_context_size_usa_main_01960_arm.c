/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckScriptSceneReady main_02046d6c_usa_context
#define gTutorialScript target_021cc990
#define AdvanceScriptCommand target_02034ec0
#define EndTutorialScript target_02046dc0
#define IsTutorialScriptDone target_02034e88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 AdvanceScriptCommand();
 EndTutorialScript();
extern M2C_UNK gTutorialScript;
extern s32 IsTutorialScriptDone();

s32 CheckScriptSceneReady(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD5) = 0;
    if (M2C_FIELD(&gTutorialScript, s32 *, 8) == 0x36) {
        AdvanceScriptCommand(&gTutorialScript);
    }
    if (IsTutorialScriptDone(&gTutorialScript) == 0) {
        M2C_FIELD(arg0, s16 *, 0xDA) = 0;
        return 1;
    }
    EndTutorialScript(arg0);
    return 0;
}

