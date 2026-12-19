/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnStaffSpark ov011_021e17ac_usa_SpawnSceneMotionEffect
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define NNS_SndPlayerSetTrackPan target_0208c3d0
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(unsigned char *, int);
void PlaySoundEffect(unsigned char *, int), NNS_SndPlayerSetTrackPan(unsigned char *, int, int);
}

/* Shows the next spark sprite (STAFF_SPARKS, used in turn) at (x, y) and
 * plays its sound, panned by x: STAFF_SOUND_GUARDED_SPARK once a guarded
 * creature came, else STAFF_SOUND_EXPLOSION_SPARK for an explosion's
 * sparks (`explosion` set) or STAFF_SOUND_SPARK. */
extern "C" void SpawnStaffSpark(StaffRoll *scene, short x, short y,
                                       int explosion) {
  MenuSprite *spark = &scene->sparks[scene->nextSpark];
  spark->x = x;
  spark->y = y;
  SetControlVisibility(&scene->sparks[scene->nextSpark], 1);
  SetSpriteAnimationIndex(STAFF_SPRITES(scene->sparks)[scene->nextSpark].image, STAFF_ANIM_SPARK);
  if (++scene->nextSpark >= STAFF_SPARKS)
    scene->nextSpark = 0;
  if (scene->guardedSection)
    PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_GUARDED_SPARK);
  else if (explosion)
    PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_EXPLOSION_SPARK);
  else
    PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_SPARK);
  int pan = x - STAFF_PAN_CENTER;
  if (pan < -128)
    pan = -128;
  if (pan > 127)
    pan = 127;
  NNS_SndPlayerSetTrackPan(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_FULL_TRACKS, pan);
}
