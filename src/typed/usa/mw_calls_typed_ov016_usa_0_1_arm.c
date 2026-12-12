/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectControlIfChanged ov016_021e10e0_usa_typed
#define SelectEntryAndRefresh ov016_021e1140_usa_typed
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateScenePaletteButton target_021e37c4
#define DrawSelectedEntryMessage target_021e3aa0
/* NAMES END */
typedef unsigned int u32;

extern void ActivateButtonAndPlaySound();
extern void UpdateScenePaletteButton();
extern void DrawSelectedEntryMessage();

void  SelectControlIfChanged(void *a1, void *a2)
{
  int v4; 

  v4 = *((unsigned char *)a2 + 188);
  if ( *((u32 *)a1 + 12725) != v4 )
  {
    UpdateScenePaletteButton(a1, v4);
    ActivateButtonAndPlaySound((int)a1, a2, (*(u32 *)0x21a2c90u), *((u32 *)a1 + 12722) == *((u32 *)a1 + 12724), 0);
  }
}

void  SelectEntryAndRefresh(void *a1, void *a2)
{
  int v4; 

  v4 = *((unsigned char *)a2 + 188);
  if ( *((u32 *)a1 + 12726) != v4 )
  {
    DrawSelectedEntryMessage(a1, v4);
    ActivateButtonAndPlaySound((int)a1, a2, (*(u32 *)0x21a2c90u), 0, 0);
  }
}

