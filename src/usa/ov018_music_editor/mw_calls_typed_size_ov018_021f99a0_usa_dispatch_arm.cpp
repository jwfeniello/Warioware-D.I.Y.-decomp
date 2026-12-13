/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeCallbackThenUpdate ov018_021f99a0_usa_dispatch
#define ShowSoundSelectionPrompt_021f8ac0 target_021f8ac0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* The receiver of the panel's callbacks; a MusicCallback holds a member
 * function pointer of this shape. */
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
/* Calls panel callback `field` on the panel's parent, if both are set. */
#define CALL_PANEL_CALLBACK(panel, field)                                       \
  {                                                                            \
    Receiver *obj = (Receiver *)(panel)->parent;                               \
    if (obj && (*(Callback *)&(panel)->field))                                 \
      (obj->*(*(Callback *)&(panel)->field))(panel);                           \
  }
extern "C" void ShowSoundSelectionPrompt_021f8ac0(SongGeneratorPanel *);

/* Calls onStep on the parent and goes back to the first prompt
 * (ShowSoundSelectionPrompt_021f8ac0). */
extern "C" void InvokeCallbackThenUpdate(SongGeneratorPanel *panel) {
  CALL_PANEL_CALLBACK(panel, onStep)
  ShowSoundSelectionPrompt_021f8ac0(panel);
}
