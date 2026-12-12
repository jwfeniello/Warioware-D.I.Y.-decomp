/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckScriptSceneReady main_02046d6c_usa_context
#define AdvanceScriptCommand target_02034ec0
#define ResetScriptSceneState target_02046dc0
#define IsMenuStateIdle target_02034e88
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


 AdvanceScriptCommand();
 ResetScriptSceneState();
extern M2C_UNK target_021cc990;
extern s32 IsMenuStateIdle();

s32 CheckScriptSceneReady(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD5) = 0;
    if (M2C_FIELD(&target_021cc990, s32 *, 8) == 0x36) {
        AdvanceScriptCommand(&target_021cc990);
    }
    if (IsMenuStateIdle(&target_021cc990) == 0) {
        M2C_FIELD(arg0, s16 *, 0xDA) = 0;
        return 1;
    }
    ResetScriptSceneState(arg0);
    return 0;
}

