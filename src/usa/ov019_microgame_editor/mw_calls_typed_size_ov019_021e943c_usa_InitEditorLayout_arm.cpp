/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorLayout ov019_021e943c_usa_InitEditorLayout
#define gMicrogameEditorCallbacks target_0220b5e0
#define StartDisplayFade target_02012198
#define StopSoundHandle_02005be0 target_02005be0
#define PlaySoundEffect target_02005ba4
#define StopSoundEffect target_02005bb0
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void StopSoundHandle_02005be0(void *, int), PlaySoundEffect(void *, int),
    StopSoundEffect(void *, int), StartDisplayFade(void *, int, int, int, int);
}
/* listControl's callback slot, at the offset of an EditorControl's onFinish. */
#define LIST_CONTROL_ON_FINISH 0xb4

/* Plays sound 16 on sound29E8, stops sound29E0, plays sound effect 174 and
 * shows listControl (StartDisplayFade(.., 2, 16, 16, 1)) with
 * callback 205 (this adjustment reduced by 112 = 2 x 0x38, for the scene
 * control) to run when it finishes. Like LeaveLessonEditor. */
extern "C" void InitEditorLayout(MicrogameEditor *editor) {
  StopSoundEffect(editor->sound29E8, 16);
  StopSoundHandle_02005be0(editor->sound29E0, 0);
  PlaySoundEffect(editor->soundEffects, 174);
  StartDisplayFade(editor->listControl, 2, 16, 16, 1);
  MemberCallbackRecord p = {gMicrogameEditorCallbacks[205].functionAddress,
                            gMicrogameEditorCallbacks[205].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor->listControl + LIST_CONTROL_ON_FINISH) = p;
}
