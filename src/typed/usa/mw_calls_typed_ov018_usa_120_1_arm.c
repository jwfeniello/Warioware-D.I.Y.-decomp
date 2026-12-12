/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundControlSelectionPrompt_021f1c64 ov018_021f1c64_usa_typed
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define RestoreSoundControlGrid target_021f1d08
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/music_editor.h"

extern signed char * GetMessageString();
extern void ActivateButtonAndPlaySound();
extern void SetSelectionPromptLayout();
extern void RestoreSoundControlGrid();

/* gMessageBank (021a2760), read through its absolute address as in the
 * original translation; the extern global would add a relocation. */
#define MESSAGE_BANK ((void *)0x21A2760u)

/* Button handler: lays out a selection prompt with message 0x160009 over
 * images[0] and restores the sound control grid. */
void  OpenSoundControlSelectionPrompt_021f1c64(ArrangementScene *scene, int button)
{
  char *message;

  ActivateButtonAndPlaySound((int)scene, (void *)button, 0, 1, 0);
  message = GetMessageString((int)MESSAGE_BANK, 0x160009);
  SetSelectionPromptLayout(
    scene,
    1,
    0,
    0x1Eu,
    0x15u,
    9,
    2,
    0xCu,
    2u,
    (int)&scene->images[0],
    (int)message,
    0x220,
    0,
    1,
    2,
    11,
    12);
  RestoreSoundControlGrid(scene);
}
