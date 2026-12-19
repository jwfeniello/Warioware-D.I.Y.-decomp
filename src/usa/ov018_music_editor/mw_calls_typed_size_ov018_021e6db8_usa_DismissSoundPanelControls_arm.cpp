/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DismissSoundPanelControls ov018_021e6db8_usa_DismissSoundPanelControls
#define gNoCallback target_020bfc00
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define IsAnimationFinished target_02047940
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* motionFlags bit 0, read as a bitfield as in the matched translation. */
struct Flag {
  unsigned char active : 1;
};
extern "C" {
extern MemberCallbackRecord gNoCallback; /* empty callback */
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[]; /* RTTI of the widget classes */
MusicWidget *__dynamic_cast(void *, u8 *, u8 *, int);
int IsAnimationFinished(void *);
}
extern "C" {
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int);
}

/* Per-frame callback5C of a sound panel widget (probably panelWidgets[0]):
 * while bit 0 of its motionFlags is set and its motion counter has run
 * out, resets the panel's track icon (panelWidgets[3], animation 264),
 * hides panelWidgets[1], clears the callback and hides widgets314C[3]-[5]
 * (clears bit 7 of flags). While the bit is clear, once the motion has
 * finished, the widget itself is hidden the same way and its callback
 * cleared. */
extern "C" void DismissSoundPanelControls(NoteEditor *editor,
                                          MusicWidget *control) {
  if (control)
    control = __dynamic_cast(control, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  if ((((Flag *)&control->motionFlags)->active) && ((MusicMotion *)control->motion)->time <= 0) {
    SetSpriteAnimationIndex(editor->panelWidgets[3].image, 264);
    SetControlVisibility(&editor->panelWidgets[1], 0);
    *(MemberCallbackRecord *)&control->callback5C = gNoCallback;
    editor->widgets314C[3].flags &= ~128;
    editor->widgets314C[4].flags &= ~128;
    editor->widgets314C[5].flags &= ~128;
  }
  if (((Flag *)&control->motionFlags)->active)
    return;
  if (!IsAnimationFinished(control->motion))
    return;
  control->flags &= ~128;
  *(MemberCallbackRecord *)&control->callback5C = gNoCallback;
}
