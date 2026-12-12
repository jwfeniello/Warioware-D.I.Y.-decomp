/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectAnimationName ov019_021f1790_usa_m2c_sweep_dsi12_byte
#define DrawSpriteText_020376c4 target_020376c4
#define GetObjectNameString target_02031018
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 DrawSpriteText_020376c4();
M2C_UNK * GetObjectNameString();
extern s32 target_021cb850;
s32 IsObjectSlotUsed();

void DrawObjectAnimationName(void *arg0, s32 arg1, u32 arg2) {
    if (IsObjectSlotUsed(target_021cb850) == 0) {
        return;
    }
    DrawSpriteText_020376c4(((void *)arg0) + 0xDC88, GetObjectNameString(target_021cb850, arg1, arg2), 0xE);
}

