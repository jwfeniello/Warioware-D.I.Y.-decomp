/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMessageBoard ov009_021de704_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteMessageBoard ov009_021de85c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define ReleaseMessageBoardResources target_021df5ac
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/message_board.h"

void * DestructWidgetList_02012908(void *);
/* The vtables, as in the constructor (ConstructOverlay09Scene). */
extern int target_021e1cec;
extern int target_021e1e80;
extern int target_021e1ee0;
extern int target_021e1f50;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void ReleaseMessageBoardResources(MessageBoard *);

/* The message board's destructor: frees the screen's files and the message
 * bank (ReleaseMessageBoardResources), then destroys the members in the
 * reverse order of the constructor and the scene base. */
MessageBoard * DestructMessageBoard(MessageBoard *board) {
    board->base.vtable = &target_021e1e80;
    board->virtualBaseVtable = &target_021e1f50;
    board->base.control.vtable = &target_021e1ee0;
    ReleaseMessageBoardResources(board);
    DestroySoundHandle(board->fade.sound);
    DestroyMemberAt20(board->fade.motion);
    DestroyArray(board->startSprites, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->startList);
    DestroyArray(board->detail, BOARD_DETAIL_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->detailList);
    DestroyArray(board->scrollBar, BOARD_BAR_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->scrollBarList);
    DestroyArray(&board->cursor, 3, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->cursorList);
    DestroyArray(board->rowSprites, 5 * BOARD_ROW_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->rowList);
    DestroyArray(&board->backButton, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->backList);
    DestroyArray(board->titleImages, BOARD_THREADS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(board, &target_021e1cec);
    return board;
}

/* The same, then frees the scene object (the deleting destructor). */
MessageBoard * DeleteMessageBoard(MessageBoard *board) {
    board->base.vtable = &target_021e1e80;
    board->virtualBaseVtable = &target_021e1f50;
    board->base.control.vtable = &target_021e1ee0;
    ReleaseMessageBoardResources(board);
    DestroySoundHandle(board->fade.sound);
    DestroyMemberAt20(board->fade.motion);
    DestroyArray(board->startSprites, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->startList);
    DestroyArray(board->detail, BOARD_DETAIL_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->detailList);
    DestroyArray(board->scrollBar, BOARD_BAR_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->scrollBarList);
    DestroyArray(&board->cursor, 3, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->cursorList);
    DestroyArray(board->rowSprites, 5 * BOARD_ROW_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->rowList);
    DestroyArray(&board->backButton, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&board->backList);
    DestroyArray(board->titleImages, BOARD_THREADS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(board, &target_021e1cec);
    OperatorDelete_02002878(board);
    return board;
}
