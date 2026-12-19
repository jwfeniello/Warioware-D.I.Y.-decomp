/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordRowDrag ov007_021e0e78_usa_Function
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawOrientedText target_020175e4
#define SetControlVisibility target_0200ea20
#define gFont target_021a0a38
#define StartRecordRowDrag_data_021e5f02 target_021e5f02
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#include "wwdiy/record_player.h"

extern "C" {
u16 *GetTouchPosition(u8 *);
void PlaySoundEffect(void *, s32);
s32 GetSpriteTileNumber(void *);
void NNS_G2dCharCanvasInitForOBJ1D(u8 *, u32, s32, s32, s32);
void NNS_G2dTextCanvasInit(u8 *, u8 *, u8 *, s32, s32);
void DrawOrientedText(u8 *, s32, s32, s32, s32, char *);
void SetControlVisibility(void *, s32);
extern u8 gTouchInput[];
extern u8 gFont[];
extern SceneCallback gRecordPlayerCallbacks[];
/* gRecordListLayout's x and y of record 0, which the code loads as symbols
 * of their own: x and y of list layout record n are at n * 0x40 from them. */
extern u8 StartRecordRowDrag_data_021e5f02[];
extern u8 target_021e5f04[];
}
#define LAYOUT_SHORT(table, n) (*(s16 *)((table) + (n) * sizeof(RecordLayout)))

/* A NitroSystem char canvas (SceneCharCanvas): slot 1 of its methods clears it. */
struct CharCanvas;
struct CharCanvasMethods { void (*f0)(CharCanvas *); void (*clear)(CharCanvas *, s32); };
struct CharCanvas { u8 d[0x14]; CharCanvasMethods *methods; };

/* Starts dragging a list row (called from the row's press handler): only
 * while the list is still, no rows are settling and playback is stopped,
 * and when the touch is inside the list. Shows the drag label (list
 * widgets 43-45) at the row with the record's title drawn into it, and runs
 * RECORD_CB_DRAG_ROW every frame and RECORD_CB_DROP_ROW on release. */
extern "C" void StartRecordRowDrag(RecordPlayer *player, RecordSprite *row)
{
    u8 charCanvas[24];
    u8 textCanvas[16];
    if (player->scrollTarget != player->scroll || player->rowSettleFrames != 0 ||
        player->playing != 0)
        return;
    s32 x = *GetTouchPosition(gTouchInput);
    s32 y = GetTouchPosition(gTouchInput)[1];
    if (x < 8 || x > 0xf0 || y < RECORD_LIST_TOUCH_TOP || y > RECORD_LIST_TOUCH_BOTTOM)
        return;
    RECORD_SET_CALLBACK(row->release, RECORD_CB_DROP_ROW);
    RECORD_SET_CALLBACK(row->step, RECORD_CB_DRAG_ROW);
    player->rowHeld = 1;
    PlaySoundEffect(player->sound, RECORD_SOUND_ROW_GRAB);
    player->dragLastScroll = player->scroll;
    player->dragLastX = 0;
    player->dragLastY = 0;
    player->dragLastY = 0;
    player->unknown19048 = 0;
    player->touchX = x;
    player->touchY = y;
    s32 idx = player->firstRow + (row->id - RECORD_LIST_ROW_TOUCH);
    player->dragLabelX = LAYOUT_SHORT(StartRecordRowDrag_data_021e5f02, idx + RECORD_LIST_TITLE_A - player->firstRow);
    player->dragLabelY = LAYOUT_SHORT(target_021e5f04, idx + RECORD_LIST_TITLE_A - player->firstRow);
    player->list[RECORD_LIST_DRAG_LABEL].x = (s16)player->dragLabelX;
    player->list[RECORD_LIST_DRAG_LABEL].y = (s16)player->dragLabelY;
    player->list[RECORD_LIST_DRAG_LABEL].attributes =
        (player->list[RECORD_LIST_DRAG_LABEL].attributes & ~RECORD_SPRITE_PALETTE_MASK) | 0x1000;
    player->list[RECORD_LIST_DRAG_LABEL + 1].x = (s16)player->dragLabelX;
    player->list[RECORD_LIST_DRAG_LABEL + 1].y = (s16)player->dragLabelY;
    s32 bank = player->playlist[idx].bank;
    s32 slot = player->playlist[idx].slot;
    s32 tile = GetSpriteTileNumber(player->list[RECORD_LIST_DRAG_LABEL].image);
    NNS_G2dCharCanvasInitForOBJ1D(charCanvas, tile * SCENE_OBJ_TILE_BYTES + SCENE_MAIN_OBJ_VRAM, 10, 2, 4);
    ((CharCanvas *)charCanvas)->methods->clear((CharCanvas *)charCanvas, 0);
    NNS_G2dTextCanvasInit(textCanvas, charCanvas, gFont, 0, 1);
    DrawOrientedText(textCanvas, 0, 9, 1, 0x20a, player->slots[bank][slot].title);
    player->list[RECORD_LIST_DRAG_LABEL + 2].y = row->y;
    for (s32 i = RECORD_LIST_DRAG_LABEL; i < RECORD_LIST_DROP_MARKER; i++)
        SetControlVisibility(&player->list[i], 1);
    player->dragItem = idx;
    player->dropItem = -1;
}
