/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneEditTextLabels_021e0d18 ov015_021e0d18_usa_linear
#define gFont target_021a0a38
#define DrawSpriteText_0203753c target_0203753c
#define DrawSpriteText_0203779c target_0203779c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u8 gFont[];
extern u8 target_021cb850[];
extern void DrawSpriteText_0203753c(s32, void *);
extern void DrawSpriteText_0203779c(void *, void *, void *, s32, s32, s32);

void DrawSceneEditTextLabels_021e0d18(void * arg0) {
    u32 value0 = *(u32 *)(((u32)target_021cb850));
    *(u8 *)((value0 + 0x34)) = 0;
    DrawSpriteText_0203779c((void *)((((u32)arg0) + 0x15844)), (void *)((value0 + 0x1c)), (void *)(((u32)gFont)), 0x12u, 2, 3);
    u32 value1 = *(u32 *)(((u32)target_021cb850));
    *(u8 *)((value1 + 0x34)) = 0;
    DrawSpriteText_0203753c((((u32)arg0) + 0x138fc), (void *)((value1 + 0x1c)));
}

