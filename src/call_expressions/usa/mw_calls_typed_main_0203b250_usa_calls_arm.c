/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTextEditor main_0203b250_usa_calls
#define DrawTextEditorObjectLabel target_0203c1b8
#define UpdateTextEditorModeSprites target_0203c72c
#define SetSelectedEntrySprite target_0203c8e4
#define SetTextEditorCursorOrigin target_0203c940
#define RefreshTextEditorLines target_0203c970
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern void DrawTextEditorObjectLabel();
extern void UpdateTextEditorModeSprites();
extern void target_0203c7e0();
extern void SetSelectedEntrySprite();
extern void SetTextEditorCursorOrigin();
extern void RefreshTextEditorLines();

void InitTextEditor(undefined *arg0,int arg1,int arg2,int arg3,int arg4)

{
  *(int *)(arg0 + 0xb4d8) = arg2;
  if (0x24 < arg2) {
    *(undefined4 *)(arg0 + 0xb4d8) = 0x24;
  }
  *(int *)(arg0 + 0xb4d0) = arg1;
  DrawTextEditorObjectLabel(arg0);
  target_0203c7e0(arg0, arg3, arg4);
  SetSelectedEntrySprite(arg0,1);
  UpdateTextEditorModeSprites(arg0);
  SetTextEditorCursorOrigin(arg0);
  RefreshTextEditorLines(arg0);
  return;
}

