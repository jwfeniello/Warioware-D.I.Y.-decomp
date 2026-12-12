/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneExitAnimation_021e0050 ov012_021e0050_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void SetAnimationCallback();

void StartSceneExitAnimation_021e0050(void *arg0) {
    SetAnimationCallback(arg0 + 0x9734, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    M2C_FIELD(arg0, s8 *, 0x24C5) = 1;
}

