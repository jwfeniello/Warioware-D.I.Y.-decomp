/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordScrollDrag ov007_021e1a48_usa_StartRecordScrollDrag
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
extern u8 gTouchInput[];
void PlaySoundEffect(void *, int), SetEntryAnimation(void *, int, int);
unsigned short *GetTouchPosition(void *);
}

/* Press handler of the scroll thumb: starts dragging it
 * (RECORD_CB_DRAG_THUMB every frame, RECORD_CB_RELEASE_THUMB on release),
 * keeps the touch point and the thumb's y, and shows the thumb pressed. */
extern "C" void StartRecordScrollDrag(RecordPlayer *player, RecordSprite *thumb) {
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  RECORD_SET_CALLBACK(thumb->release, RECORD_CB_RELEASE_THUMB);
  RECORD_SET_CALLBACK(thumb->step, RECORD_CB_DRAG_THUMB);
  player->thumbHeld = 1;
  player->touchX = GetTouchPosition(gTouchInput)[0];
  player->touchY = GetTouchPosition(gTouchInput)[1];
  for (int i = 0; i < RECORD_THUMB_PIECES; i++)
    SetEntryAnimation(&player->list[RECORD_LIST_THUMB + i], 0, 1);
  SetEntryAnimation(&player->list[RECORD_LIST_THUMB_TOP], 0, 1);
  SetEntryAnimation(&player->list[RECORD_LIST_THUMB_BOTTOM], 0, 1);
  player->thumbY = player->list[RECORD_LIST_THUMB].y;
  PlaySoundEffect(player->sound, RECORD_SOUND_THUMB_GRAB);
  PlaySoundEffect(player->sound, RECORD_SOUND_THUMB_MOVE);
  player->thumbStill = 0;
}
