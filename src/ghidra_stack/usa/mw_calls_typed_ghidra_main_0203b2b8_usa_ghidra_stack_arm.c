/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTextEditorModeClamped main_0203b2b8_usa_ghidra_stack
#define DrawTextEditorObjectLabel target_0203c1b8
#define UpdateTextEditorModeSprites target_0203c72c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern void DrawTextEditorObjectLabel();
extern void UpdateTextEditorModeSprites();

void SetTextEditorModeClamped(undefined *arg0,int arg1)

{
  *(int *)(arg0 + 0xb4d4) = arg1;
  if (3 < arg1) {
    *(undefined4 *)(arg0 + 0xb4d4) = 3;
  }
  DrawTextEditorObjectLabel(arg0);
  UpdateTextEditorModeSprites(arg0);
  return;
}

