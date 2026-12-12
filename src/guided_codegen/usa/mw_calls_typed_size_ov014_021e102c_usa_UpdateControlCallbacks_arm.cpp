/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021e102c ov014_021e102c_usa_UpdateControlCallbacks
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
void PlaySoundEffect(u8 *, int);
void StartScreenFadeOnce(u8 *, int);
int CheckFileExistsWhenIdle(u8 *, int);
int IsSceneEnabled();
}
extern "C" void UpdateControlCallbacks_021e102c(u8 *editor,
                                                          u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = gNoCallback;
  int result40 = GetMessageString(gMessageBank, 1703937);
  SizePromptToText(editor, editor + 0x2604, result40, 640, 1, 11, 12, 20);
  ConfigurePromptWindow_02038514(editor, gNoCallback, gNoCallback);
  int result160 = CheckFileExistsWhenIdle(target_020ca010, 24);
  int result164 = IsSceneEnabled();
  if (result164 != 0) {
    StartScreenFadeOnce(target_020ca010, 355);
  }
  PlaySoundEffect(editor + 0x120, 35);
}
