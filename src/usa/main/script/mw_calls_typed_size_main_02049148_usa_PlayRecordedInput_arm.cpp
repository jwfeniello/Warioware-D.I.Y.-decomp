/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPlayTouch main_02049148_usa_PlayRecordedInput
#define gTouchRecordings target_020b8470
#define FreeHeapLocked target_0200274c
#define ReadScriptS32 target_0204ce94
#define gTouchInput target_020c97d8
#define gTouchRecordingDirectory target_020c28c4
#define SetRomDirectory target_0200136c
#define ReadFileIntoBuffer target_02001248
#define StartTouchPlayback target_02005ae8
#define StopTouchPlayback target_02005b48
#define MoveHandToNextTouch target_0204d0bc
#define gScriptCommand target_021cc998
/* NAMES END */
#include "wwdiy/script_commands.h"

/* A pen recording of the tutorials (a .TP file of TouchPoints). */
struct TouchRecording {
  const char *file;
  unsigned samplesPerFrame;
};
#define TOUCH_RECORDINGS 71
extern "C" {
extern TouchRecording gTouchRecordings[TOUCH_RECORDINGS];
extern const char gTouchRecordingDirectory[]; /* "Menu/EP" */
void SetRomDirectory(const char *directory);
void *ReadFileIntoBuffer(const char *file, void *data, unsigned *length);
void StartTouchPlayback(TouchInput *, void *samples, unsigned count, int samplesPerFrame, int dx, int dy);
void StopTouchPlayback(TouchInput *);
void MoveHandToNextTouch(EventProc *);
void FreeHeapLocked(void *);
}

/* SCRIPT_OP_PLAY_TOUCH: plays one of the 71 pen recordings (gTouchRecordings) as
 * if the player drew, and waits for its end; the pointing hand follows when it
 * was asked to. Operands: recording, x and y by which it is moved. */
extern "C" int ScriptCmdPlayTouch(EventProc *proc) {
  if (!proc->waiting) {
    u8 *command = (u8 *)&gScriptCommand;
    proc->waiting = 1;
    int recording = 0, x = 0, y = 0;
    ReadScriptS32(proc, &recording, SCRIPT_OPERAND(command, 0));
    ReadScriptS32(proc, &x, SCRIPT_OPERAND(command, 1));
    ReadScriptS32(proc, &y, SCRIPT_OPERAND(command, 2));
    if (recording < TOUCH_RECORDINGS) {
      if (SCRIPT_RECORDING(proc)) {
        FreeHeapLocked(SCRIPT_RECORDING(proc));
        SCRIPT_RECORDING(proc) = 0;
      }
      SCRIPT_RECORDING_LENGTH(proc) = 0;
      SetRomDirectory(gTouchRecordingDirectory);
      SCRIPT_RECORDING(proc) = ReadFileIntoBuffer(gTouchRecordings[recording].file, 0,
                                                  (unsigned *)&SCRIPT_RECORDING_LENGTH(proc));
      SCRIPT_RECORDING_LENGTH(proc) = (unsigned)SCRIPT_RECORDING_LENGTH(proc) >> 3; /* bytes to samples */
      SCRIPT_RECORDING_STEP(proc) = gTouchRecordings[recording].samplesPerFrame;
      StartTouchPlayback(&gTouchInput, SCRIPT_RECORDING(proc),
                      SCRIPT_RECORDING_LENGTH(proc), SCRIPT_RECORDING_STEP(proc), x, y);
      if (EVENT_PROC_BITS(proc)->touchInput)
        MoveHandToNextTouch(proc);
    }
    return 0;
  }
  if (gTouchInput.playing == 1) {
    proc->list.flags21 &= ~LIST_TAKES_TOUCH;
    return 0;
  }
  StopTouchPlayback(&gTouchInput);
  if (SCRIPT_RECORDING(proc)) {
    FreeHeapLocked(SCRIPT_RECORDING(proc));
    SCRIPT_RECORDING(proc) = 0;
  }
  proc->waiting = 0;
  return 0;
}
