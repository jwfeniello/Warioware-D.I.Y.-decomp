/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCallback2F8 main_020498c0_usa_callback
/* NAMES END */
#include "wwdiy/script_commands.h"

struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
/* A SceneCallback field as the member function pointer it is. */
#define CALLBACK(field) (*(Callback *)&(field))

/* SCRIPT_OP_CALLBACK_2F8: calls the scene's callback EventProc.callback2F8, if it
 * set one. */
extern "C" int ScriptCmdCallback2F8(EventProc *proc) {
  CallbackReceiver *receiver = (CallbackReceiver *)proc->list.receiver;
  if (receiver && CALLBACK(proc->callback2F8))
    (receiver->*CALLBACK(proc->callback2F8))(proc);
  return 0;
}
