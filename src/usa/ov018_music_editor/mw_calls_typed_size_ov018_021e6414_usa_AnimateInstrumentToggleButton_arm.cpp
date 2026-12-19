/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateUndoButton ov018_021e6414_usa_AnimateInstrumentToggleButton
#define PushMotionKeyframe target_0200d78c
#define GetAnimationFrameCount target_0204f2b4
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define gNoteEditorCallbacks target_02207820
#define PlaySoundEffect target_02005ba4
#define ClearMotion target_0200d814
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define ShowTimedButtonHint target_02037cf8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/music_editor.h"
/* The note editor as C++ sees it: 0x38 bytes, then the base class whose
 * vtable is vtable38. Handlers in the table at 02207820 are member
 * functions of the scene; static_cast to the base's member pointer type
 * gives the 8-byte callback that widgets store. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action gNoteEditorCallbacks[];
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[]; /* RTTI of the widget classes */
MusicWidget *__dynamic_cast(void *, u8 *, u8 *, int);
void PlaySoundEffect(MusicSound *, int), ClearMotion(u8 *),
    PushMotionKeyframe(u8 *, int, int, int, int, int, int),
    ShowTimedButtonHint(NoteEditor *, void *, int, int);
u8 *NNS_G2dGetAnimSequenceByIdx(void *, int);
int GetAnimationFrameCount(u8 *);
}

/* Animation numbers in the texture file's animation table. */
#define ANIM_PRESS 180
#define ANIM_PRESS_END 174
#define ANIM_ON 178
#define ANIM_ON_END 177
#define ANIM_OFF 179
#define ANIM_OFF_END 176

/* Animates a toggle button: while undoAvailable is 0 it only plays the press
 * animation (sound 3, handler 34); otherwise it flips undone and plays
 * the on animation (sound 17, handler 33) or the off animation (sound 18,
 * handler 32). Each animation is followed by its end animation, timed
 * with GetAnimationFrameCount; the handler goes to the button's
 * callbackA4. Sets bit 7 of flags58. */
extern "C" void AnimateUndoButton(NoteEditor *editor,
                                              MusicWidget *control) {
  int firstDuration;
  int totalDuration;
  MusicWidget *button;
  button = control;
  if (button)
    button = __dynamic_cast(control, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  if (!editor->undoAvailable) {
    PlaySoundEffect(&editor->soundEffects, 3);
    u16 firstFrameCount =
        GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(editor->textureFile, ANIM_PRESS));
    button->motionFlags &= ~1;
    ClearMotion(button->motion);
    PushMotionKeyframe(button->motion, 0, ANIM_PRESS, 0, 0, 0, 1);
    PushMotionKeyframe(button->motion, (u16)firstFrameCount, ANIM_PRESS_END, 0, 0, 0, 9);
    *(Binding *)&button->callbackA4 = static_cast<Binding>(gNoteEditorCallbacks[34]);
    ShowTimedButtonHint(editor, control, 0, 0);
  } else if (!editor->undone) {
    editor->undone = 1;
    firstDuration =
        GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(editor->textureFile, ANIM_ON));
    totalDuration =
        firstDuration +
        GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(editor->textureFile, ANIM_ON_END));
    button->motionFlags &= ~1;
    ClearMotion(button->motion);
    PushMotionKeyframe(button->motion, 0, ANIM_ON, 0, 0, 0, 1);
    PushMotionKeyframe(button->motion, (u16)firstDuration, ANIM_ON_END, 0, 0, 0, 9);
    PushMotionKeyframe(button->motion, (u16)totalDuration, -1, 0, 0, 0, 9);
    *(Binding *)&button->callbackA4 = static_cast<Binding>(gNoteEditorCallbacks[33]);
    PlaySoundEffect(&editor->soundEffects, 17);
  } else {
    editor->undone = 0;
    int firstFrameCount =
        GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(editor->textureFile, ANIM_OFF));
    int endFrame =
        firstFrameCount +
        GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(editor->textureFile, ANIM_OFF_END));
    button->motionFlags &= ~1;
    ClearMotion(button->motion);
    PushMotionKeyframe(button->motion, 0, ANIM_OFF, 0, 0, 0, 1);
    PushMotionKeyframe(button->motion, (u16)firstFrameCount, ANIM_OFF_END, 0, 0, 0, 9);
    PushMotionKeyframe(button->motion, (u16)endFrame, -1, 0, 0, 0, 9);
    *(Binding *)&button->callbackA4 = static_cast<Binding>(gNoteEditorCallbacks[32]);
    PlaySoundEffect(&editor->soundEffects, 18);
  }
  editor->flags58 |= 128;
}
