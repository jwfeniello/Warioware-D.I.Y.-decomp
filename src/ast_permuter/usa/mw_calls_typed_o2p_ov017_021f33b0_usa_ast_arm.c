/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGraphicsEditorBrushPanel_021f33b0 ov017_021f33b0_usa_ast
#define IsSceneModeInRange3To5 target_021e3080
#define GetBrushSizeIndex target_021f5e64
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;

extern s32 IsSceneModeInRange3To5();
extern s32 GetBrushSizeIndex();
extern u8 target_021a0ae4[];
extern u8 target_02202c10[];
extern u8 target_022052c4[];
extern void LoadTwoResources();
extern void FillTilemapRange();
extern void LoadScreenTilemap();

void DrawGraphicsEditorBrushPanel_021f33b0(void *arg0)
{
  int iVar1;
  u32 new_var;
  LoadTwoResources((int *) ((u32) target_022052c4));
  if (((*((u8 *) (((int) arg0) + 0x1cd9c))) == '\0') && ((iVar1 = IsSceneModeInRange3To5(arg0), iVar1 != 0)))
  {
    return;
  }
  new_var = (u32) target_021a0ae4;
  if ((*((u8 *) (((int) arg0) + 0x1cda5))) == '\0')
  {
    FillTilemapRange((void *) ((u32) target_021a0ae4), 0);
    return;
  }
  iVar1 = GetBrushSizeIndex(arg0);
  LoadScreenTilemap((void *) new_var, *((int **) ((iVar1 * 4) + ((u32) target_02202c10))), 0, 0);
  return;
}

