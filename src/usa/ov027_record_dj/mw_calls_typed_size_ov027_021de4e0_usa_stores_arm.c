/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructRecordDj ov027_021de4e0_usa_stores
#define ConstructDisplayContainerB target_0200feb4_a1
#define ConstructSoundPlayer target_02005b54_a1
#define ConstructArrayElements target_020b5f70_a5
#define DestructSoundPlayer target_02005b70
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructTempoTiming target_020346c0_a1
#define vtable_CRPlay_021e24fc target_021e24fc
#define vtable_CRPlay target_021e255c
#define vtable_CRPlay_021e25cc target_021e25cc
#define ConstructDisplayFade target_02011f90_a1
#define ConstructSceneBase target_02035084_a2
#define ConstructTask target_0200138c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/record_dj.h"

extern s32 target_02005b54();
extern s32 ConstructSoundPlayer(void *);
extern s32 DestructSoundPlayer();
extern s32 ConstructDisplayContainerB(void *);
extern s32 ConstructSpriteB();
extern s32 DestructSprite();
extern u32 * ConstructTempoTiming(MusicTiming *);
/* The scene's vtables (see the destructors). */
extern u8 target_021e236c[];
extern u8 vtable_CRPlay_021e24fc[];
extern u8 vtable_CRPlay[];
extern u8 vtable_CRPlay_021e25cc[];
extern void * ConstructDisplayFade(void *);
extern void * ConstructSceneBase(void *, void *);
extern void ConstructTask(void *);
extern void ConstructArrayElements(void *, s32, s32, void *, void *);

#define VTABLE_AT(dj, offset) (*(u32 *)((u8 *)(dj) + (offset)))
#define CONSTRUCT_SPRITES(array, count)     ConstructArrayElements(array, count, RECORD_DJ_SPRITE_SIZE, ConstructSpriteB, DestructSprite)

/* The constructor: builds the virtual base, the scene base and every
 * member, and sets the start values: no pattern, all tracks on, volume,
 * effect level, speed and unknownD1C8 0x1000, pitch 0, pad bank 0, effect
 * off. The setup then sets the effect level to 0x800. */
void * ConstructRecordDj(RecordDj *dj)

{
  int track;

  ConstructTask((u8 *)dj + RECORD_DJ_VIRTUAL_BASE);
  ConstructSceneBase(dj,(void *)((u32)target_021e236c));
  VTABLE_AT(dj, 0) = ((u32)vtable_CRPlay_021e24fc);
  VTABLE_AT(dj, RECORD_DJ_VIRTUAL_BASE) = ((u32)vtable_CRPlay_021e25cc);
  VTABLE_AT(dj, 0x38) = ((u32)vtable_CRPlay); /* base.control */
  ConstructDisplayContainerB(&dj->exitList);
  CONSTRUCT_SPRITES(&dj->exitButton, 1);
  ConstructDisplayContainerB(&dj->controlList);
  CONSTRUCT_SPRITES(dj->controls, RECORD_DJ_CONTROLS);
  ConstructDisplayContainerB(&dj->patternList);
  CONSTRUCT_SPRITES(dj->patternButtons, RECORD_DJ_PATTERN_BUTTONS);
  ConstructDisplayContainerB(&dj->trackList);
  CONSTRUCT_SPRITES(dj->trackButtons, MUSIC_TRACKS);
  ConstructDisplayContainerB(&dj->effectList);
  CONSTRUCT_SPRITES(dj->effectControls, RECORD_DJ_EFFECT_CONTROLS);
  ConstructDisplayContainerB(&dj->padList);
  CONSTRUCT_SPRITES(dj->pads, RECORD_DJ_PADS);
  ConstructDisplayContainerB(&dj->speakerList);
  CONSTRUCT_SPRITES(dj->speakers, 2);
  ConstructDisplayContainerB(&dj->meterList);
  CONSTRUCT_SPRITES(dj->meters, MUSIC_TRACKS * RECORD_DJ_LEVEL_BARS);
  ConstructDisplayContainerB(&dj->cardList);
  CONSTRUCT_SPRITES(dj->card, RECORD_DJ_CARDS);
  ConstructDisplayFade(&dj->fade);
  ConstructArrayElements(dj->voices,MUSIC_MELODIC_TRACKS,8,target_02005b54,DestructSoundPlayer);
  ConstructSoundPlayer(dj->drumVoice);
  ConstructSoundPlayer(dj->sound);
  ConstructTempoTiming(&dj->timing);
  dj->spriteFiles.files[0] = 0;
  dj->spriteFiles.files[1] = 0;
  dj->spriteFiles.cells = 0;
  dj->spriteFiles.animations = 0;
  dj->playing = 0;
  dj->pattern = -1;
  dj->nextPattern = -1;
  dj->loopPattern = 0;
  track = 0;
  do {
    dj->trackOn[track] = 1;
    dj->levels[track] = 0;
    ++track;
  } while (track < MUSIC_TRACKS);
  dj->volume = 0x1000;
  dj->effectLevel = 0x1000;
  dj->unknownD1C8 = 0x1000;
  dj->speed = 0x1000;
  dj->pitch = 0;
  dj->padBank = 0;
  dj->effect = RECORD_DJ_EFFECT_OFF;
  dj->scratching = 0;
  return dj;
}
