/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollSelectedRecordIntoView ov007_021e3f40_usa_ScrollSelectedRecordIntoView
#define gNoCallback target_020bfc00
#define SetEntryAnimation target_02011960
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern SceneCallback gNoCallback;
void SetEntryAnimation(void *, int, int), PlaySoundEffectAlt(void *, int);

/* Scrolls the list so that the current record's row is one of the five
 * visible rows, if it is not already. A thumb drag in progress is ended
 * first (the thumb's callbacks cleared, its pieces shown released). */
void ScrollSelectedRecordIntoView(RecordPlayer *player)
{
    int row = player->order[player->current];
    int first = player->firstRow;
    int i;
    if (row >= first && row <= first + RECORD_VISIBLE_ROWS - 1) return;
    for (i = 0; i < RECORD_THUMB_PIECES; i++) {
        player->list[RECORD_LIST_THUMB + i].release = gNoCallback;
        player->list[RECORD_LIST_THUMB + i].step = gNoCallback;
        SetEntryAnimation(&player->list[RECORD_LIST_THUMB + i], 0, 0);
    }
    player->thumbHeld = 0;
    if (!player->thumbStill) {
        PlaySoundEffectAlt(player->sound, 1);
        player->thumbStill = 1;
    }
    player->list[RECORD_LIST_THUMB_TOP].release = gNoCallback;
    player->list[RECORD_LIST_THUMB_TOP].step = gNoCallback;
    SetEntryAnimation(&player->list[RECORD_LIST_THUMB_TOP], 0, 0);
    player->list[RECORD_LIST_THUMB_BOTTOM].release = gNoCallback;
    player->list[RECORD_LIST_THUMB_BOTTOM].step = gNoCallback;
    SetEntryAnimation(&player->list[RECORD_LIST_THUMB_BOTTOM], 0, 0);
    if (row < player->firstRow)
        player->scrollTarget = row * RECORD_ROW_HEIGHT;
    else
        player->scrollTarget = (row - (RECORD_VISIBLE_ROWS - 1)) * RECORD_ROW_HEIGHT;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
}
