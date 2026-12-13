/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideScoreControlsWhileBusy ov018_021eb444_usa_typed
#define SetControlVisibility target_0200ea20
#define IsEditedPatternLocked target_021ec084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/music_editor.h"

extern int IsEditedPatternLocked();
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void SetEntryAnimation();
extern void SetMusicSettingSpriteFrame107();
extern void SetMusicSettingSpriteFrame10C();

/* If the edited pattern is locked (IsEditedPatternLocked, which takes the
 * editor still in r0): hides the tool group and widgets314C[9], [6] and
 * [7], sets frame 1 on widgets314C[3] and on the volume and pan sprites,
 * clears imageF4 of widgets314C[3]-[5], clears the sprite of
 * overview[52] and hides overview[53]. */
void  HideScoreControlsWhileBusy(NoteEditor *editor)
{
  if ( IsEditedPatternLocked() != 0 )
  {
    SetControlVisibility(&editor->toolGroup, 0);
    SetControlVisibility(&editor->widgets314C[9], 0);
    SetControlVisibility(&editor->widgets314C[6], 0);
    SetControlVisibility(&editor->widgets314C[7], 0);
    SetEntryAnimation(&editor->widgets314C[3], 0, 1);
    SetMusicSettingSpriteFrame107(editor, 1);
    SetMusicSettingSpriteFrame10C(editor, 1);
    editor->widgets314C[3].imageF4 = 0;
    editor->widgets314C[4].imageF4 = 0;
    editor->widgets314C[5].imageF4 = 0;
    SetSpriteAnimationIndex(editor->overview[52].image, -1);
    SetControlVisibility(&editor->overview[53], 0);
  }
}
