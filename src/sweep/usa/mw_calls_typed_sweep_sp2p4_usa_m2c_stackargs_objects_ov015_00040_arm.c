/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleFrameDescription ov015_021e1304_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define StartAnimationAndSetFrame_021e136c ov015_021e136c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSpriteText_020375f0 target_020375f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern s32 target_020c0b68;
extern s32 gMessageBank;
extern s32 target_021a2c30;
s8 * GetMessageString();
void SetSpriteAnimationIndex();
void SetAnimationCallback();
void DrawSpriteText_020375f0();

void DrawRuleFrameDescription(void *arg0) {
    SetAnimationCallback(arg0 + 0x13A6C, 1, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    DrawSpriteText_020375f0(arg0 + 0x13CB4, (s32 *) GetMessageString(&gMessageBank, target_020c0b68 + ((M2C_FIELD(arg0, s32 *, 0x21AA0) * 5) + 0x340006)));
}

void StartAnimationAndSetFrame_021e136c(s32 arg0) {
    SetAnimationCallback(arg0 + 0x133D4, 1, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    SetSpriteAnimationIndex(arg0 + 0x1349C, (s16) (target_021a2c30 + 0x5E));
}

