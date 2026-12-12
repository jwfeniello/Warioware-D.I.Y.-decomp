/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestSceneModeChange_021dfbe4 ov001_021dfbe4_usa_m2c_composed
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK RequestSceneMode();
M2C_UNK SetSceneDirtyFlag();
extern M2C_UNK gNoCallback;
extern s32 target_021a2b88;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2c60;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;

void RequestSceneModeChange_021dfbe4(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x40f8) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    switch (target_021a2b88) {
    case 0:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 5U);
        return;
    case 1:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 4U);
        target_021a2c60 = 0;
        target_021a2b94 = 0;
        target_021a2b98 = 0;
        target_020c0b55 = 1;
        target_021a2b67 = 0;
        target_020c0b56 = 1;
        target_021a2b68 = 0;
        return;
    case 2:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 7U);
        return;
    case 3:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 6U);
        return;
    case 4:
        RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 9U);
        return;
    default:
        SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
        return;
    }
}

