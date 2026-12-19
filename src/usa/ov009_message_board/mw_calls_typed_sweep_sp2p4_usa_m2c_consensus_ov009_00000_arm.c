/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMessageBoard ov009_021de704_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteMessageBoard ov009_021de85c_usa_m2c_consensus_sweep_sp2p4_byte
#define __cxa_vec_cleanup target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructSprite target_02012898
#define ReleaseMessageBoardResources target_021df5ac
#define vtable_CBrowser_021e1e80 target_021e1e80
#define vtable_CBrowser target_021e1ee0
#define vtable_CBrowser_021e1f50 target_021e1f50
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/message_board.h"

void * DestructDisplayContainer(void *);
/* The vtables, as in the constructor (ConstructOverlay09Scene). */
extern int target_021e1cec;
extern int vtable_CBrowser_021e1e80;
extern int vtable_CBrowser;
extern int vtable_CBrowser_021e1f50;
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
void * DestructImageBuffer(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, int, int, void *);
void ReleaseMessageBoardResources(MessageBoard *);

/* The message board's destructor: frees the screen's files and the message
 * bank (ReleaseMessageBoardResources), then destroys the members in the
 * reverse order of the constructor and the scene base. */
MessageBoard * DestructMessageBoard(MessageBoard *board) {
    board->base.vtable = &vtable_CBrowser_021e1e80;
    board->virtualBaseVtable = &vtable_CBrowser_021e1f50;
    board->base.control.vtable = &vtable_CBrowser;
    ReleaseMessageBoardResources(board);
    DestructSoundPlayer(board->fade.sound);
    DestructMotion(board->fade.motion);
    __cxa_vec_cleanup(board->startSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->startList);
    __cxa_vec_cleanup(board->detail, BOARD_DETAIL_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->detailList);
    __cxa_vec_cleanup(board->scrollBar, BOARD_BAR_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->scrollBarList);
    __cxa_vec_cleanup(&board->cursor, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->cursorList);
    __cxa_vec_cleanup(board->rowSprites, 5 * BOARD_ROW_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->rowList);
    __cxa_vec_cleanup(&board->backButton, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->backList);
    __cxa_vec_cleanup(board->titleImages, BOARD_THREADS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(board, &target_021e1cec);
    return board;
}

/* The same, then frees the scene object (the deleting destructor). */
MessageBoard * DeleteMessageBoard(MessageBoard *board) {
    board->base.vtable = &vtable_CBrowser_021e1e80;
    board->virtualBaseVtable = &vtable_CBrowser_021e1f50;
    board->base.control.vtable = &vtable_CBrowser;
    ReleaseMessageBoardResources(board);
    DestructSoundPlayer(board->fade.sound);
    DestructMotion(board->fade.motion);
    __cxa_vec_cleanup(board->startSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->startList);
    __cxa_vec_cleanup(board->detail, BOARD_DETAIL_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->detailList);
    __cxa_vec_cleanup(board->scrollBar, BOARD_BAR_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->scrollBarList);
    __cxa_vec_cleanup(&board->cursor, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->cursorList);
    __cxa_vec_cleanup(board->rowSprites, 5 * BOARD_ROW_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->rowList);
    __cxa_vec_cleanup(&board->backButton, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&board->backList);
    __cxa_vec_cleanup(board->titleImages, BOARD_THREADS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(board, &target_021e1cec);
    OperatorDelete_02002878(board);
    return board;
}
