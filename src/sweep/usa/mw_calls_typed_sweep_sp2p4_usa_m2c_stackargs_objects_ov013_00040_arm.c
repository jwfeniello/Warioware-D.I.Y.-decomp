/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartAnimationAndSetFrame_021e1d04 ov013_021e1d04_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void SetSpriteAnimationIndex();
void SetAnimationCallback();

void StartAnimationAndSetFrame_021e1d04(void *arg0) {
    SetAnimationCallback(arg0 + 0x6470, 1, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    SetSpriteAnimationIndex(arg0 + 0x6538, (s16) (M2C_FIELD(arg0, s32 *, 0x18624) + 0x4A));
}

