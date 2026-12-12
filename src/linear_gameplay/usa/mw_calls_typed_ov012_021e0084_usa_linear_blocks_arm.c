/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneAnimCallbackPos_021e0084 ov012_021e0084_usa_linear_blocks
#define SetAnimationCallback target_0200ee5c_a539956157
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef struct { u32 words[2]; } GameWords2;
extern u8 target_021ecd00[];
extern void SetAnimationCallback(void *, s32, GameWords2);

void SetSceneAnimCallbackPos_021e0084(void * arg0) {
    u32 value0 = *(u32 *)((((u32)target_021ecd00) + 0x154));
    u32 value1 = *(u32 *)((((u32)target_021ecd00) + 0x150));
    GameWords2 value2 = (GameWords2){{value1, (value0 - 0x70)}};
    SetAnimationCallback((void *)((((u32)arg0) + 0x9734)), 0, value2);
    *(u8 *)((((u32)arg0) + 0x24c5)) = 0;
}

