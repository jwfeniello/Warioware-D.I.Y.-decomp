/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordListRow ov007_021e10e8_usa_field_method_members_raw
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

struct Touch { u16 x, y; };
/* The y fields of gRecordListLayout, from the symbol data_ov007_021e5f04
 * that the code also loads. */
struct LayoutY { s16 y; u8 pad[sizeof(RecordLayout) - 2]; };

extern "C" {
Touch *GetTouchPosition(u8 *tbl);
extern u8 gTouchInput[];
extern RecordLayout gRecordListLayout[];
extern LayoutY target_021e5f04[];
void SetControlVisibility(void *obj, s32 on);
}

/* Called every frame while a list row is dragged: moves the drag label with
 * the stylus, finds the visible row the label is over (dropItem, -1 for
 * none) and shows the drop marker there, and scrolls the list a row when
 * the stylus is above or below the list. Keeps the last position and
 * scroll for the drop. */
extern "C" void DragRecordListRow(RecordPlayer *player)
{
    s32 tx = GetTouchPosition(gTouchInput)->x;
    s32 ty = GetTouchPosition(gTouchInput)->y;
    s32 x = player->dragLabelX + (tx - player->touchX);
    s32 y = player->dragLabelY + (ty - player->touchY);
    s16 sx = x;
    s16 sy = y;
    player->list[RECORD_LIST_DRAG_LABEL].x = sx;
    player->list[RECORD_LIST_DRAG_LABEL].y = sy;
    player->list[RECORD_LIST_DRAG_LABEL + 1].x = sx;
    player->list[RECORD_LIST_DRAG_LABEL + 1].y = sy;
    player->list[RECORD_LIST_DRAG_LABEL + 2].y = (player->dragItem << 4) + RECORD_LIST_TOP - player->scroll;
    player->dropItem = -1;

    s32 scroll = player->scroll;
    s32 page = scroll / RECORD_ROW_HEIGHT;
    s32 rem = scroll % RECORD_ROW_HEIGHT;
    for (s32 i = 0; i < RECORD_ROW_WIDGETS; i++) {
        s32 idx = i + page;
        if (idx > player->playlistCount)
            break;
        s32 top = gRecordListLayout[i + RECORD_LIST_TITLE_A].y - rem;
        if (y < top && y > top - 0x11) {
            player->list[RECORD_LIST_DROP_MARKER].y = target_021e5f04[i + RECORD_LIST_TITLE_A].y - rem - 8;
            if (i == 5)
                player->list[RECORD_LIST_DROP_MARKER].y = player->list[RECORD_LIST_DROP_MARKER].y - 1;
            player->dropItem = idx;
            break;
        }
    }
    if (player->dropItem != -1)
        SetControlVisibility(&player->list[RECORD_LIST_DROP_MARKER], 1);
    else
        SetControlVisibility(&player->list[RECORD_LIST_DROP_MARKER], 0);

    if (player->scrollTarget == player->scroll && player->playlistCount >= 6) {
        if (ty < RECORD_LIST_TOUCH_TOP) {
            if ((player->scrollTarget -= RECORD_ROW_HEIGHT) < 0)
                player->scrollTarget = 0;
            player->scrollFrames = RECORD_SCROLL_FRAMES;
            player->scrollFrom = player->scroll;
        }
        if (ty > RECORD_LIST_TOUCH_BOTTOM) {
            player->scrollTarget += RECORD_ROW_HEIGHT;
            if (player->scrollTarget > player->scrollMax)
                player->scrollTarget = player->scrollMax;
            player->scrollFrames = RECORD_SCROLL_FRAMES;
            player->scrollFrom = player->scroll;
        }
    }
    player->dragLastScroll = player->scroll;
    player->dragLastX = x;
    player->dragLastY = y;
}
