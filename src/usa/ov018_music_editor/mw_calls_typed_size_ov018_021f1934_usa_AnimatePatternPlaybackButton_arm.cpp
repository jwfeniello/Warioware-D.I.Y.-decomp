/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateArrangementUndoButton ov018_021f1934_usa_AnimatePatternPlaybackButton
#define PushMotionKeyframe target_0200d78c
#define ClearMotion target_0200d814
#define ShowTimedButtonHint target_02037cf8
#define PlaySoundEffect target_02005ba4
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define gArrangementCallbacks target_0220a244
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define GetAnimationFrameCount target_0204f2b4
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[]; /* __dynamic_cast type descriptors */
extern MemberCallbackRecord gArrangementCallbacks[];
MusicWidget *__dynamic_cast(MusicWidget *, u8 *, u8 *, int);
u8 *NNS_G2dGetAnimSequenceByIdx(void *, int);
int GetAnimationFrameCount(u8 *);
void ClearMotion(u8 *),
    PushMotionKeyframe(u8 *, unsigned short, short, short, short, int, int),
    ShowTimedButtonHint(ArrangementScene *, MusicWidget *, int, int),
    PlaySoundEffect(MusicSound *, int);
}

/* Animations of the undo button (widgetsCADC[0]). */
#define ANIM_UNDO_PRESS 405
#define ANIM_REDO_PRESS 406
#define ANIM_NONE_PRESS 407
#define ANIM_AFTER_UNDO 404 /* the *_AFTER ones follow the press animations */
#define ANIM_AFTER_REDO 403
#define ANIM_NONE 401

#define SOUND_UNDO 17
#define SOUND_REDO 18
#define SOUND_NONE 3

/* Frames of animation `id` of the scene's animation table (the texture
 * file). */
#define DURATION(scene, id) GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx((scene)->textureFile, id))

/* Callback `field` of widget `w` set from entry `index` of the callback
 * table. */
#define SET_CALLBACK(w, field, index)                                          \
  {                                                                            \
    MemberCallbackRecord cb = gArrangementCallbacks[index];                          \
    cb.encodedThisAdjustment -= 112;                                           \
    *(MemberCallbackRecord *)&(w)->field = cb;                                 \
  }

/* Probably the arrangement scene's undo button handler (the note editor's
 * is AnimateInstrumentToggleButton): plays the press animation of
 * `widget` and then a second one, chosen by undoAvailable / redoAvailable:
 * 405 then 404 with table handler 49 and sound 17 while an undo is
 * available, 406 then 403 with handler 48 and sound 18 while a redo is,
 * else 407 then 401 with handler 47 and sound 3. The handler goes to
 * callbackA4, probably run when the motion ends. Also animates the prompt
 * text (entry 1, 2 or 0) and sets bit 7 of flags58. */
extern "C" void AnimateArrangementUndoButton(ArrangementScene *scene, MusicWidget *widget) {
  int end;
  MusicWidget *button = widget;
  if (widget)
    button = __dynamic_cast(widget, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  if (scene->undoAvailable) {
    int t = DURATION(scene, ANIM_UNDO_PRESS);
    end = t + DURATION(scene, ANIM_AFTER_UNDO);
    button->motionFlags &= ~1;
    ClearMotion(button->motion);
    PushMotionKeyframe(button->motion, 0, ANIM_UNDO_PRESS, 0, 0, 0, 1);
    PushMotionKeyframe(button->motion, t, ANIM_AFTER_UNDO, 0, 0, 0, 9);
    PushMotionKeyframe(button->motion, end, -1, 0, 0, 0, 9);
    SET_CALLBACK(button, callbackA4, 49);
    ShowTimedButtonHint(scene, widget, 1, 0);
    PlaySoundEffect(&scene->soundEffects, SOUND_UNDO);
  } else if (scene->redoAvailable) {
    int t = DURATION(scene, ANIM_REDO_PRESS);
    end = t + DURATION(scene, ANIM_AFTER_REDO);
    button->motionFlags &= ~1;
    ClearMotion(button->motion);
    PushMotionKeyframe(button->motion, 0, ANIM_REDO_PRESS, 0, 0, 0, 1);
    PushMotionKeyframe(button->motion, t, ANIM_AFTER_REDO, 0, 0, 0, 9);
    PushMotionKeyframe(button->motion, end, -1, 0, 0, 0, 9);
    SET_CALLBACK(button, callbackA4, 48);
    ShowTimedButtonHint(scene, widget, 2, 0);
    PlaySoundEffect(&scene->soundEffects, SOUND_REDO);
  } else {
    unsigned short t = DURATION(scene, ANIM_NONE_PRESS);
    button->motionFlags &= ~1;
    ClearMotion(button->motion);
    PushMotionKeyframe(button->motion, 0, ANIM_NONE_PRESS, 0, 0, 0, 1);
    PushMotionKeyframe(button->motion, t, ANIM_NONE, 0, 0, 0, 9);
    SET_CALLBACK(button, callbackA4, 47);
    ShowTimedButtonHint(scene, widget, 0, 0);
    PlaySoundEffect(&scene->soundEffects, SOUND_NONE);
  }
  scene->flags58 |= 128;
}
