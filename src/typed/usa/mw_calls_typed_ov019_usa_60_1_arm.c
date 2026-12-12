/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToEditorMainState ov019_021efe10_usa_typed
#define SetAnimationActive target_0200ee2c
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define AdvanceSequenceCounter target_02001c50
#define PlaySoundIfEnabled target_02005b84
#define RebuildObjectAnimationTiles target_020343ac
#define HideEditorPanelWithMotion target_02039864
#define RefreshEditorObjectToolbar target_021fd5b0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern int CheckFileExistsWhenIdle();
extern int IsSceneEnabled();
extern void AdvanceSequenceCounter();
extern void PlaySoundIfEnabled();
extern void SetAnimationActive();
extern void RebuildObjectAnimationTiles();
extern void HideEditorPanelWithMotion();
extern void RefreshEditorObjectToolbar();

/* The sound system (data_020ca010). The retail code loads it as a constant
 * address; naming the symbol here compiles differently. */
#define SOUND_SYSTEM ((void *)0x20CA010u)

/* Switches to EDITOR_TOP at once and ends the panel transition, refreshes
 * the object toolbar and the object previews, hides the panel, calls
 * CheckFileExistsWhenIdle(SOUND_SYSTEM, 30), plays sound 360 on sound29E8
 * when the scene is enabled, and activates toolbar control 5 while
 * deactivating 28 and 29. */
void ReturnToEditorMainState(MicrogameEditor *editor)
{
  editor->state.next = EDITOR_TOP;
  AdvanceSequenceCounter(&editor->state, 0);
  editor->control.flags &= ~CONTROL_BUSY;
  RefreshEditorObjectToolbar(editor, 0, 0, 0);
  RebuildObjectAnimationTiles(&editor->stageDisplay);
  HideEditorPanelWithMotion(editor);
  CheckFileExistsWhenIdle(SOUND_SYSTEM, 30);
  if ( IsSceneEnabled() != 0 )
    PlaySoundIfEnabled((int)editor->sound29E8, 360);
  SetAnimationActive(&editor->controls2AC8[5], 1);
  SetAnimationActive(&editor->controls2AC8[28], 0);
  SetAnimationActive(&editor->controls2AC8[29], 0);
}
