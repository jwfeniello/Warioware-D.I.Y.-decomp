/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdLeave main_02049904_usa_dispatch
#define StopMusic target_02005f8c
#define gSound target_020ca010
/* NAMES END */
#include "wwdiy/script_commands.h"

struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
/* A SceneCallback field as the member function pointer it is. */
#define CALLBACK(field) (*(Callback *)&(field))
#define MUSIC_FADE_FRAMES 16
extern "C" {
void StopMusic(SoundSystem *, int fadeFrames); /* stops the music */
}

/* SCRIPT_OP_LEAVE: this part of the lesson is over. Fades the music out in 16
 * frames and calls the scene's callback for it (EventProc.callback2E0). */
extern "C" int ScriptCmdLeave(EventProc *proc) {
  StopMusic(&gSound, MUSIC_FADE_FRAMES);
  CallbackReceiver *receiver = (CallbackReceiver *)proc->list.receiver;
  if (receiver && CALLBACK(proc->callback2E0))
    (receiver->*CALLBACK(proc->callback2E0))(proc);
  return 0;
}
