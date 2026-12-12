/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShutdownCalendarScene ov003_021de7cc_usa_m2c
#define CallInitializeCalendarScene ov003_021de7d8_usa_m2c
#define FreeField10_021df3b0 ov003_021df3b0_usa_m2c
#define RequestSceneModeForSelection ov003_021df2cc_usa_m2c
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define InitializeCalendarScene target_021de7e4
#define ShutdownCalendarScene target_021def6c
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
 InitializeCalendarScene();
 ShutdownCalendarScene();
extern s32 target_021a2c24;
extern s32 target_021a2cbc;

void CallShutdownCalendarScene(void) {
    ShutdownCalendarScene();
}

void CallInitializeCalendarScene(void) {
    InitializeCalendarScene();
}

void FreeField10_021df3b0(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void RequestSceneModeForSelection(void *arg0) {
    switch (target_021a2cbc) {
    case 0:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 3);
        target_021a2c24 = 0;
        return;
    case 1:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x1F);
        return;
    case 2:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x1E);
        return;
    }
}

