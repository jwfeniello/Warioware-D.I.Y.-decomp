/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenPromptWithModeFlag_021e77bc ov018_021e77bc_usa_m2c
#define MarkField10Dirty_021e9708 ov018_021e9708_usa_m2c
#define ChangeSceneAndSetFlag ov018_021e9718_usa_m2c
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define AnimatePromptTextFromTable target_02037cf8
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
 AnimatePromptTextFromTable();
extern s32 target_021a2c48;
extern s8 target_021a2b75;

void OpenPromptWithModeFlag_021e77bc(void *arg0, void *arg1) {
    M2C_UNK var_r2;

    if (target_021a2c48 == 4) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    AnimatePromptTextFromTable(arg0, arg1, var_r2, 0);
}

void MarkField10Dirty_021e9708(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void ChangeSceneAndSetFlag(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x11);
    target_021a2b75 = 1;
}

