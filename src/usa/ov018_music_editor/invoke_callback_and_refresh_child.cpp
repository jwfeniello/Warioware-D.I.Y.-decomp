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
extern "C" u8 gTypeInfoCDisplayObject[], gTypeInfoIMenuBase[];
extern "C" void *__dynamic_cast(void *, void *, void *, int);
extern "C" void CancelPromptWindow(void *);

/* Calls callback34F4 on the parent, then hides the parent's prompt
 * controls if it is of class 020c165c. */
extern "C" void InvokeCallbackAndRefreshChild(SongGeneratorPanel *panel) {
  CALL_PANEL_CALLBACK(panel, callback34F4)
  void *p = panel->parent;
  if (p)
    p = __dynamic_cast(p, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
  if (p)
    CancelPromptWindow(p);
}
