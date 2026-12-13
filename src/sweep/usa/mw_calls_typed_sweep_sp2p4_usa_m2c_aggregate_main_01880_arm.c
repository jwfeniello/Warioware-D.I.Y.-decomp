/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideCaseOut main_02042710_usa_m2c_sweep_sp2p4_aggregate
#define StartWidgetMotionDefault target_0200d75c
#define gCaseCallbacks target_020c1ff8
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK StartWidgetMotionDefault();
M2C_UNK UpdateAnimationTimer();
extern M2C_UNK gCaseCallbacks;

void SlideCaseOut(void *arg0) {
    UpdateAnimationTimer(arg0 + 0x24);
    StartWidgetMotionDefault(arg0 + 0x24, 0, -1, M2C_FIELD(arg0, s16 *, 0x38), 0, 2);
    StartWidgetMotionDefault(arg0 + 0x24, 8, -1, 0xFF, 0, 0);
    M2C_FIELD(arg0, Copy2 *, 0x5c) = M2C_FIELD(&gCaseCallbacks, const Copy2 *, 0x10);
    M2C_FIELD(arg0, Copy2 *, 0xb4) = M2C_FIELD(&gCaseCallbacks, const Copy2 *, 0x18);
}

