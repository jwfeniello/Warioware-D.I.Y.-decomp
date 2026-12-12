/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeSceneMode2 ov019_021e8250_usa_m2c
#define SetStageWidgetActive ov019_021e920c_usa_m2c
#define ChangeSceneMode1 ov019_021e809c_usa_m2c
#define ClampInt_021e93b8 ov019_021e93b8_usa_m2c
#define CheckLessonObjectivesOnExit ov019_021e93d4_usa_m2c
#define SetStageWidgetInactive ov019_021e921c_usa_m2c
#define RequestSceneMode target_02002298
#define SetEditorPlaybackSpeedWidget target_021e9a38
#define SetSceneDirtyFlag target_020022b0
#define CheckEditorLessonObjectives target_02206ca4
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


 RequestSceneMode();
 SetSceneDirtyFlag();
 SetEditorPlaybackSpeedWidget();
extern s32 target_021a2c24;
extern s8 target_021a2b62;
extern s8 target_021a2b70;
extern s8 target_021a2b72;
s32 target_02206b60();
s32 CheckEditorLessonObjectives();

void ChangeSceneMode2(void *arg0) {
    target_021a2b72 = 2;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 6);
}

void SetStageWidgetActive(void *arg0) {
    SetEditorPlaybackSpeedWidget(arg0, 1);
}

void ChangeSceneMode1(void *arg0) {
    target_021a2b72 = 1;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 6);
}

void ClampInt_021e93b8(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void CheckLessonObjectivesOnExit(void *arg0) {
    s8 var_r1;

    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
    if (target_021a2c24 != 4) {
        return;
    }
    target_021a2b70 = 0;
    if (target_02206b60(arg0) == 0) {
        return;
    }
    if (CheckEditorLessonObjectives(arg0) != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_021a2b62 = var_r1;
}

void SetStageWidgetInactive(void *arg0) {
    SetEditorPlaybackSpeedWidget(arg0, 0);
}

