/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckEraseTimingHit ov006_021e0940_usa_CheckProfileDialAlignment
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define SaveWidgetPositionAndReset target_0200ee98
#define GetArrayElement16 target_02088374
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
void ActivateButtonAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
void SaveWidgetPositionAndReset(FactorySprite *), RestartControlAnimation(SceneList *, unsigned short),
    PlaySoundEffect(void *sound, int);
u8 *GetArrayElement16(u8 *, unsigned short);
}

/* NitroSystem animation data (NNSG2dAnimSequence, NNSG2dAnimFrameData):
 * the frame count, and per frame its length in frames. */
#define ANIM_FRAME_COUNT 0x0           /* u16 */
#define ANIM_FRAMES 0xC                /* pointer to the frame array */
#define ANIM_FRAME_SIZE 8
#define ANIM_FRAME_LENGTH 4            /* u16 */

/* FACTORY_STEP_CHECK_ERASE_DROP, when the launched piece's animation ends:
 * stops the swinging target and compares the two x positions. Within
 * FACTORY_ERASE_TOLERANCE pixels the target snaps under the piece, shows
 * FACTORY_ERASE_HIT and eraseConfirmed is set; the game list then waits
 * for the hit animation plus 30 frames. A miss shows which side the piece
 * landed on and waits 60 frames. Either way the list's end closes the
 * prompt (FACTORY_STEP_CLOSE_PROMPT). */
extern "C" void CheckEraseTimingHit(FactoryScene *scene) {
  SaveWidgetPositionAndReset(&scene->eraseSprites[2]);
  int diff = scene->eraseSprites[1].x - scene->eraseSprites[2].x;
  int result;
  if (diff > -FACTORY_ERASE_TOLERANCE && diff < FACTORY_ERASE_TOLERANCE)
    result = FACTORY_ERASE_HIT;
  else if (diff > 0)
    result = FACTORY_ERASE_MISS_RIGHT;
  else
    result = FACTORY_ERASE_MISS_LEFT;
  ActivateButtonAndPlaySound(scene, &scene->eraseSprites[2], result, 0, 0);
  if (result == FACTORY_ERASE_HIT) {
    const FactoryLayout *layout = scene->eraseSprites[2].layout;
    if (layout) {
      u8 *anim = GetArrayElement16((u8 *)scene->sprites.characters,
                                 layout->animations[result]);
      int frames = 0;
      unsigned i;
      unsigned count;
      count = *(unsigned short *)(anim + ANIM_FRAME_COUNT);
      for (i = 0; i < count; i++)
        frames += *(unsigned short *)(*(u8 **)(anim + ANIM_FRAMES) + i * ANIM_FRAME_SIZE + ANIM_FRAME_LENGTH);
      RestartControlAnimation(&scene->eraseList, frames + 30);
    }
    scene->eraseSprites[2].x += (short)diff;
    scene->eraseConfirmed = 1;
    PlaySoundEffect(scene->base.sounds[0], FACTORY_SOUND_ERASE_HIT);
  } else {
    scene->eraseSprites[2].unknownDE = 1;
    RestartControlAnimation(&scene->eraseList, 60);
    scene->eraseConfirmed = 0;
    PlaySoundEffect(scene->base.sounds[0], FACTORY_SOUND_ERASE_MISS);
  }
  SceneCallback next = gFactorySteps[FACTORY_STEP_CLOSE_PROMPT];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->eraseList.done = next;
}
