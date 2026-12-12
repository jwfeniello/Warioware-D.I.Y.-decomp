/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuTransitionPanelLabel ov004_021e54b8_usa_ast
#define gSubBg1 target_021a0b34
#define CopyTilemapRectangle target_0200906c
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gSubBg1[];
extern void CopyTilemapRectangle();
extern void DrawCenteredTextPanel();
extern void DrawCachedSpriteLabel();

void DrawMenuTransitionPanelLabel(void *a1, unsigned char a2)
{
  int v2;
  char *new_var;
  v2 = a2;
  new_var = (char *) a1;
  CopyTilemapRectangle((void *) gSubBg1, 0, 0, 0x1Fu, 0xDu, new_var + 11584, 0, 13 * a2);
  DrawCachedSpriteLabel(new_var + 12640, 40, new_var + 95104, *((((u32 *) a1) + v2) + 2354), 0, 1);
  DrawCenteredTextPanel(new_var + 12640, 37, 896, *((((u32 *) a1) + v2) + 2357), 14, 5, 16, 7, 0, 14, 0, 2, 0, 0);
}

