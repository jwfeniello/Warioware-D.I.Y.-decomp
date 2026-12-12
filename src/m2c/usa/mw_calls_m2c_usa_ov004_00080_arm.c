/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitMenuSceneAndUpdateState ov004_021e85d8_usa_m2c
#define SetSceneDirtyFlag target_020022b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSceneDirtyFlag();
extern s8 target_021a2b72;
extern u8 target_021a2b5d;

void ExitMenuSceneAndUpdateState(void *arg0) {
    target_021a2b72 = 0;
    if ((target_021a2b5d != 6) && (target_021a2b5d != 7)) {

    } else {
        target_021a2b5d = 8;
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

