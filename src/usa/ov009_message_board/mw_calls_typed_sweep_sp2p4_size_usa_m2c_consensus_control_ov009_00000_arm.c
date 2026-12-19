/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMessageBoard ov009_021de4e0_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define ConstructArrayElements target_020b5f70
#define DestructSprite target_02012898
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define ConstructSceneBase target_02035084
#define vtable_CBrowser_021e1e80 target_021e1e80
#define vtable_CBrowser target_021e1ee0
#define vtable_CBrowser_021e1f50 target_021e1f50
#define DestructImageBuffer target_01ff81fc
#define ConstructDisplayFade target_02011f90
#define ConstructImageBuffer target_01ff81c4
#define ConstructTask target_0200138c
#define ClearStepSequence target_02001c34
/* NAMES END */
#include "wwdiy/message_board.h"

/* The vtables: the scene's base-class table (passed to ConstructSceneBase),
 * then the scene's own three: at the start, at the virtual base and at the
 * control (base.control, scene + 0x38). */
extern int target_021e1cec;
extern int vtable_CBrowser_021e1e80;
extern int vtable_CBrowser;
extern int vtable_CBrowser_021e1f50;
int DestructSprite(void *);
void * DestructImageBuffer(void *);
void * ConstructDisplayContainerB(void *);
void * ConstructSpriteB(void *);
void * ConstructDisplayFade(void *);
void * ConstructSceneBase(void *, void *);
void ConstructImageBuffer(void *);
void ConstructTask(void *);
void ClearStepSequence(void *);
void ConstructArrayElements(void *, int, int, void *, void *);

/* The message board's constructor (scene mode 30): builds the scene base,
 * the title images, the sprite lists, the fade and the step sequence, and
 * clears the file handles, the scroll and drag state and the
 * titleDrawn flags. */
MessageBoard * ConstructMessageBoard(MessageBoard *board) {
    int thread;

    ConstructTask(&board->virtualBaseVtable);
    ConstructSceneBase(board, &target_021e1cec);
    board->base.vtable = &vtable_CBrowser_021e1e80;
    board->virtualBaseVtable = &vtable_CBrowser_021e1f50;
    board->base.control.vtable = &vtable_CBrowser;
    ConstructArrayElements(board->titleImages, BOARD_THREADS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructDisplayContainerB(&board->backList);
    ConstructArrayElements(&board->backButton, 1, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&board->rowList);
    ConstructArrayElements(board->rowSprites, 5 * BOARD_ROW_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&board->cursorList);
    ConstructArrayElements(&board->cursor, 3, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&board->scrollBarList);
    ConstructArrayElements(board->scrollBar, BOARD_BAR_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&board->detailList);
    ConstructArrayElements(board->detail, BOARD_DETAIL_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&board->startList);
    ConstructArrayElements(board->startSprites, 2, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayFade(&board->fade);
    ClearStepSequence(&board->sequence);
    thread = 0;
    board->sprites.files[0] = 0;
    board->sprites.files[1] = 0;
    board->sprites.cells = 0;
    board->sprites.animations = 0;
    board->detailSpriteFiles.files[0] = 0;
    board->detailSpriteFiles.files[1] = 0;
    board->detailSpriteFiles.cells = 0;
    board->detailSpriteFiles.animations = 0;
    board->selectedRow = 0;
    board->selectedThread = 0;
    board->dragStartX = 0;
    board->dragStartY = 0;
    board->scrollY = 0;
    board->scrollTarget = 0;
    board->scrollFrames = 0;
    board->scrollFrom = board->scrollY;
    board->repeatTimer = 0;
    board->detailY = 0;
    board->detailTo = 0;
    board->detailFrames = 0;
    do {
        board->titleDrawn[thread] = 0;
        ++thread;
    } while (thread < BOARD_THREADS);
    return board;
}
