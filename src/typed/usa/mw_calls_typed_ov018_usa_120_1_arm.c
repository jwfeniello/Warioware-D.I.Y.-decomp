/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundControlSelectionPrompt_021f1c64 ov018_021f1c64_usa_typed
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define RestoreSoundControlGrid target_021f1d08
/* NAMES END */
typedef unsigned int u32;

extern signed char * GetMessageString();
extern void ActivateButtonAndPlaySound();
extern void SetSelectionPromptLayout();
extern void RestoreSoundControlGrid();

void  OpenSoundControlSelectionPrompt_021f1c64(void *a1, int a2)
{
  char *v3; 

  ActivateButtonAndPlaySound((int)a1, (void *)a2, 0, 1, 0);
  v3 = GetMessageString((int)((void *)0x21A2760u), 1441801);
  SetSelectionPromptLayout(
    a1,
    1,
    0,
    0x1Eu,
    0x15u,
    9,
    2,
    0xCu,
    2u,
    (int)a1 + 9472,
    (int)v3,
    544,
    0,
    1,
    2,
    11,
    12);
  RestoreSoundControlGrid(a1);
}

