/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartAnimatedSoundNotes ov018_021ec0dc_usa_StartAnimatedSoundNotes
#define gRandom target_01ffe200
#define StartWidgetMotionDefault target_0200d75c
#define CopyGraphicsDataToVram target_02008f1c
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define AverageMicrogameRandomRange target_01ff80d8
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define RestartControlAnimation target_0200f274
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicCallback target_02207820[]; /* the note editor's callback table */
extern u8 gBgLayers[];            /* VRAM destination passed to CopyGraphicsDataToVram */
extern u8 gRandom[];            /* random number state */
/* Final y of each of the ten sprites: 150, 138, 120, 108, 90, 78, 66, 48,
 * 36, 18. */
extern const short target_021fb10a[];
int RandomRangeInclusive_01ff80b4(u8 *, int, int), AverageMicrogameRandomRange(u8 *, int, int, int);
void CopyGraphicsDataToVram(u8 *, int, void *, int, int), RestartControlAnimation(void *, int),
    SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *, short),
    UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, unsigned short, short, short, short, int);
}

#define FLYING_SPRITES 10
#define FLYING_ANIMATION 373  /* + random 0-2 */

/* Copies images[5] to VRAM, sets callback94 and callbackEC to table
 * entries 56 and 55, restarts the scene's animation (60) and sets bit 7 of
 * flags58. Hides the keyboard (keyList) and shows flyingNotesList, whose ten
 * widgets each get one of three animations and a motion: appear at a
 * random point (x 60-180, y 24-144), then after about 25 frames (random
 * +-10) switch to animation 376, and 10 frames later to 377 while moving
 * to x 12 and the y from target_021fb10a. */
extern "C" void StartAnimatedSoundNotes(NoteEditor *editor) {
  CopyGraphicsDataToVram(gBgLayers, 0, editor->images[5].data, 0,
                  editor->images[5].size);
  MusicCallback a = target_02207820[56];
  a.word[1] -= 112;
  editor->callback94 = a;
  RestartControlAnimation(&editor->vtable38, 60);
  MusicCallback b = target_02207820[55];
  b.word[1] -= 112;
  editor->callbackEC = b;
  editor->flags58 |= 128;
  SetControlVisibility(&editor->keyList, 0);
  SetControlVisibility(&editor->flyingNotesList, 1);
  for (int i = 0; i < FLYING_SPRITES; ++i) {
    int delay = RandomRangeInclusive_01ff80b4(gRandom, -10, 10);
    short x = AverageMicrogameRandomRange(gRandom, 60, 180, 3);
    short y = AverageMicrogameRandomRange(gRandom, 24, 144, 3);
    /* Indexed directly, before w is taken: w->x compiles differently. */
    editor->flyingNotes[i].x = 0;
    editor->flyingNotes[i].y = 0;
    MusicWidget *w = &editor->flyingNotes[i];
    SetSpriteAnimationIndex(w->image, RandomRangeInclusive_01ff80b4(gRandom, 0, 2) + FLYING_ANIMATION);
    UpdateAnimationTimer(w->motion);
    StartWidgetMotionDefault(w->motion, 0, -1, x, y, 1);
    StartWidgetMotionDefault(w->motion, delay + 25, 376, x, y, 5);
    StartWidgetMotionDefault(w->motion, delay + 35, 377, 12, target_021fb10a[i], 1);
  }
}
