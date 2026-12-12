/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSelectedObjectName_021f16f0 ov019_021f16f0_usa_ast
#define IsObjectSlotUsed target_02030964
#define ClearObjectNameEntry target_02030f94
#define DrawSpriteText_020376c4 target_020376c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;

extern s32 IsObjectSlotUsed();
extern s32 ClearObjectNameEntry();
extern u8 target_021cb850[];
extern void DrawSpriteText_020376c4();

void DrawSelectedObjectName_021f16f0(undefined *arg0)
{
  int iVar1;
  s32 *new_var;
  undefined *arg1;
  new_var = (s32 *) target_021cb850;
  iVar1 = IsObjectSlotUsed(*new_var, *((int *) (arg0 + 0x2b768)));
  if (iVar1 == 0)
  {
    return;
  }
  arg1 = (undefined *) ClearObjectNameEntry(*new_var, *((int *) (arg0 + 0x2b768)));
  DrawSpriteText_020376c4(arg0 + 0x70e0, arg1, 0xe);
  return;
}

