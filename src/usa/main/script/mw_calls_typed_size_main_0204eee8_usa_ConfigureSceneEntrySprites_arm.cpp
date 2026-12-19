/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeEventObject main_0204eee8_usa_ConfigureSceneEntrySprites
#define ShowEventObjectSprite target_0204f500
#define SetEventObjectAnimation target_0204f530
#define SetEventObjectFrame target_0204f558
#define gEventSceneCallbacks target_020c28d0
#define GetEventObjectSprite target_0204f4e0
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define GetAnimationFrameCount target_0204f2b4
#define StartMotionDelay target_0200f274
#define PlaySoundEffect target_02005ba4
#define DrawEventObjectFrame target_0204f580
/* NAMES END */
#include "wwdiy/script_commands.h"

/* How an object looks: its animation, frame and shade. */
enum EventObjectLook {
  LOOK_KEEP = 0,
  LOOK_STILL = 1,
  LOOK_STILL_FRAME_1 = 2,
  LOOK_STILL_MARKED = 3,
  LOOK_1 = 4,
  LOOK_1_MARKED = 5,
  LOOK_2 = 6
};
enum EventObjectChange {
  CHANGE_HIDE = 0,
  CHANGE_SHOW = 1,
  CHANGE_APPEAR = 2,
  CHANGE_DISAPPEAR = 3
};
#define OBJECT(scene, index) (&(scene)->objects[index])

extern "C" {
extern SceneCallback gEventSceneCallbacks[];
void SetEventObjectAnimation(EventObject *, int animation), SetEventObjectFrame(EventObject *, int frame),
    ShowEventObjectSprite(EventObject *, int sprite, int shown), DrawEventObjectFrame(EventObject *);
MenuSprite *GetEventObjectSprite(EventObject *, int sprite);
int NNS_G2dGetAnimSequenceByIdx(int animations, int index);      /* the animation's data */
int GetAnimationFrameCount(int animation);
void StartMotionDelay(MenuSprite *, int frames);       /* runs `done` after them */
void PlaySoundEffect(u8 *player, int sound);
}

/* Changes a picture on the stage while Penny and Wario talk (message tag 19 of
 * their text). `look` chooses how it looks: 0 as before, else animation 0-2, frame
 * 0 or 1 and whether its shade is marked. `change`: 0 hide it, 1 show it, 2 let it
 * appear with its effect and sound, 3 let it disappear with them. */
extern "C" void ChangeEventObject(EventScene *scene, int index, int look, int change) {
  if (index < 0 || index >= EVENT_OBJECTS)
    return;
  switch (look) {
  case LOOK_KEEP:
    break;
  case LOOK_STILL:
    SetEventObjectAnimation(OBJECT(scene, index), 0);
    SetEventObjectFrame(OBJECT(scene, index), 0);
    OBJECT(scene, index)->marked = 0;
    break;
  case LOOK_STILL_FRAME_1:
    SetEventObjectAnimation(OBJECT(scene, index), 0);
    SetEventObjectFrame(OBJECT(scene, index), 1);
    OBJECT(scene, index)->marked = 0;
    break;
  case LOOK_STILL_MARKED:
    SetEventObjectAnimation(OBJECT(scene, index), 0);
    SetEventObjectFrame(OBJECT(scene, index), 0);
    OBJECT(scene, index)->marked = 1;
    break;
  case LOOK_1:
    SetEventObjectAnimation(OBJECT(scene, index), 1);
    SetEventObjectFrame(OBJECT(scene, index), 0);
    OBJECT(scene, index)->marked = 0;
    break;
  case LOOK_1_MARKED:
    SetEventObjectAnimation(OBJECT(scene, index), 1);
    SetEventObjectFrame(OBJECT(scene, index), 0);
    OBJECT(scene, index)->marked = 1;
    break;
  case LOOK_2:
    SetEventObjectAnimation(OBJECT(scene, index), 2);
    SetEventObjectFrame(OBJECT(scene, index), 0);
    OBJECT(scene, index)->marked = 0;
    break;
  }
  switch (change) {
  case CHANGE_HIDE:
  default:
    for (int i = 0; i < EVENT_OBJECT_SPRITES; i++)
      ShowEventObjectSprite(OBJECT(scene, index), i, 0);
    break;
  case CHANGE_SHOW: {
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_SHADE, 1);
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_PICTURE, 1);
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_EFFECT, 0);
    break;
  }
  case CHANGE_APPEAR: {
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_SHADE, 1);
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_PICTURE, 1);
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_EFFECT, 1);
    DrawEventObjectFrame(OBJECT(scene, index));
    MenuSprite *effect = GetEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_EFFECT);
    if (effect) {
      const MenuLayout *layout = effect->layout;
      if (layout) {
        int animation = NNS_G2dGetAnimSequenceByIdx(scene->spriteSet.animations,
                                          (unsigned short)layout->animations[0]);
        StartMotionDelay(effect, (unsigned short)GetAnimationFrameCount(animation));
        SceneCallback callback = gEventSceneCallbacks[EVENT_CB_EFFECT_SHOWN];
        callback.adjust -= SCENE_CALLBACK_ADJUST;
        effect->done = callback;
        int sound = layout->pressSound;
        if (sound != MENU_NO_SOUND)
          PlaySoundEffect(scene->base.sounds[0], sound);
      }
    }
    break;
  }
  case CHANGE_DISAPPEAR: {
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_SHADE, 0);
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_PICTURE, 0);
    ShowEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_EFFECT, 1);
    MenuSprite *effect = GetEventObjectSprite(OBJECT(scene, index), EVENT_SPRITE_EFFECT);
    if (effect) {
      const MenuLayout *layout = effect->layout;
      if (layout) {
        int animation = NNS_G2dGetAnimSequenceByIdx(scene->spriteSet.animations,
                                          (unsigned short)layout->animations[0]);
        StartMotionDelay(effect, (unsigned short)GetAnimationFrameCount(animation));
        SceneCallback callback = gEventSceneCallbacks[EVENT_CB_EFFECT_SHOWN + 1];
        callback.adjust -= SCENE_CALLBACK_ADJUST;
        effect->done = callback;
        int sound = layout->pressSound;
        if (sound != MENU_NO_SOUND)
          PlaySoundEffect(scene->base.sounds[0], sound);
      }
    }
    break;
  }
  }
}
