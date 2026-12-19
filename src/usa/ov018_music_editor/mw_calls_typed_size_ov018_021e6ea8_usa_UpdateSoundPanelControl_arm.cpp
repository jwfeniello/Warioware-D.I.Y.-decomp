/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPanelControl ov018_021e6ea8_usa_UpdateSoundPanelControl
#define ToggleSoundSubPanel target_021e68f0
#define gNoCallback target_020bfc00
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define IsAnimationFinished target_02047940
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
void ToggleSoundSubPanel(NoteEditor *, int);
int IsAnimationFinished(void *);
}

/* Per-frame callback5C of a sound panel widget: while bit 0 of its
 * motionFlags is set and its motion counter has run out, closes the sub
 * panel (ToggleSoundSubPanel). While the bit is clear, once the motion has
 * finished, the widget is hidden (bit 7 of flags cleared) and its callback
 * cleared. */
extern "C" void UpdateSoundPanelControl(NoteEditor *editor,
                                        MusicWidget *control) {
  if (control)
    control = __dynamic_cast(control, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  if ((((Flag *)&control->motionFlags)->active) && ((MusicMotion *)control->motion)->time <= 0)
    ToggleSoundSubPanel(editor, 0);
  if (((Flag *)&control->motionFlags)->active)
    return;
  if (!IsAnimationFinished(control->motion))
    return;
  control->flags &= ~128;
  *(MemberCallbackRecord *)&control->callback5C = gNoCallback;
}
