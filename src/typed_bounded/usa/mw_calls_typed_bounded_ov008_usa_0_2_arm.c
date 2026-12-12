/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCreationTextEditor ov008_021e1cc4_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define EnableButtonAndRefresh target_0200e47c
#define OpenTextInputEditor target_0203b350
#define OpenTextEditorMode target_021e1a78
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gSaveManagerHigh[];
extern void EnableButtonAndRefresh();
extern void OpenTextInputEditor();
extern void OpenTextEditorMode();

void  OpenCreationTextEditor(int a1)
{
  void *v2; 

  OpenTextEditorMode((void *)a1);
  v2 = (void *)((*(u32 *)(gSaveManagerHigh + 0xb2c)) + 28);
  *(u8 *)((*(u32 *)(gSaveManagerHigh + 0xb2c)) + 52) = 0;
  OpenTextInputEditor((void *)(a1 + 195408), v2);
  EnableButtonAndRefresh((void *)(a1 + 239488));
}

