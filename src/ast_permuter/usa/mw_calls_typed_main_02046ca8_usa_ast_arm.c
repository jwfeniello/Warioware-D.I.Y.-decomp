/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneScriptSpriteControl main_02046ca8_usa_ast
#define LoadCanvasCharFile target_01ff863c
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
extern s32 LoadCanvasCharFile();
extern s32 LoadTwoResources();
extern u8 target_020c28ac[];
extern u8 target_020c28b8[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void AttachChildToVector_02010eb0();
extern void SetSpriteAnimParams();

void InitSceneScriptSpriteControl(int param_1, int param_2, int param_3, int param_4, short param_5)
{
  short new_var;
  if ((param_2 != 0) && (param_3 != 0))
  {
    SetSpriteAnimParams((void *) (param_1 + 0x150), param_2, param_3, param_4);
    new_var = *((short *) (param_1 + 0x16));
    *((short *) (param_1 + 0x164)) = 0x80 - (*((short *) (param_1 + 0x14)));
    *((short *) (param_1 + 0x166)) = 0x6c - new_var;
    SetSpriteAnimationIndex((void *) (param_1 + 0x218), param_5);
    *((int *) (param_1 + 0x1a8)) = param_1;
    SetControlVisibility(param_1 + 0x150, 0);
  }
  LoadTwoResources((u32) target_020c28ac);
  LoadCanvasCharFile((void *) (param_1 + 0xe8), (u32) target_020c28b8, 0, 0);
  AttachChildToVector_02010eb0(param_1, param_1 + 0x150);
  return;
}

