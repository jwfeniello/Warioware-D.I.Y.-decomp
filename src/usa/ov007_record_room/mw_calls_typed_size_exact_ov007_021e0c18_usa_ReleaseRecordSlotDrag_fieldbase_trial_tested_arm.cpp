/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropRecordBankDisc ov007_021e0c18_usa_ReleaseRecordSlotDrag_v0
#define gNoCallback target_020bfc00
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gNoCallback;
extern const short *const gRecordBankX[];
extern const RecordLayout gRecordBankLayout[];
void PlaySoundEffectAlt(void *, int), PlaySoundEffect(void *, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, int, int);
}

/* Release handler of a dragged bank disc: ends the drag, moves the disc and
 * the cursor to the disc's place in the bank row, numbers the discs by
 * position (the dropped one gets priority 0) and plays the drop sound.
 * The priorities are written as bytes, as the retail code does;
 * banks[i].priority compiles differently. */
extern "C" void DropRecordBankDisc(RecordPlayer *player, RecordSprite *disc) {
  int index = disc->id - RECORD_BANK_DISC;
  int *position = &player->recordBanks[index].position;
  short y = gRecordBankLayout[RECORD_BANK_DISC].y;
  disc->release = gNoCallback;
  disc->step = gNoCallback;
  MoveWidgetToAbsolutePositionAlt(disc, gRecordBankX[player->shownBanks - 1][*position], y, 8, 4);
  MoveWidgetToAbsolutePositionAlt(&player->banks[RECORD_BANK_CURSOR],
                                  gRecordBankX[player->shownBanks - 1][*position], y, 8, 4);
  for (int i = 0; i < RECORD_BANKS; ++i) {
    int place = player->recordBanks[i].position;
    if (place >= 0)
      ((u8 *)player + (i + RECORD_BANK_DISC) * RECORD_SPRITE_SIZE)[RECORD_PLAYER_BANK_PRIORITY_OFFSET] = place + 1;
  }
  ((u8 *)player + (index + RECORD_BANK_DISC) * RECORD_SPRITE_SIZE)[RECORD_PLAYER_BANK_PRIORITY_OFFSET] = 0;
  PlaySoundEffectAlt(player->soundB, 8);
  PlaySoundEffect(player->sound, RECORD_SOUND_BANK_DROP);
}
