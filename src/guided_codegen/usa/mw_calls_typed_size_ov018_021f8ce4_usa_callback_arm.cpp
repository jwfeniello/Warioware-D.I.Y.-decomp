/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPosThenInvokeCallback ov018_021f8ce4_usa_callback
#define LinkCastChildToSelfAndResetPos target_021f8604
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
extern "C" void LinkCastChildToSelfAndResetPos(SongGeneratorPanel *);

/* Hands the parent back (LinkCastChildToSelfAndResetPos), then calls
 * callback3504 on it. */
extern "C" void ResetPosThenInvokeCallback(SongGeneratorPanel *panel) {
  LinkCastChildToSelfAndResetPos(panel);
  CALL_PANEL_CALLBACK(panel, callback3504)
}
