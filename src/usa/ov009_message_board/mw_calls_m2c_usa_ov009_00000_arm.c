/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMessageBoard ov009_021de9bc_usa_m2c
#define LeaveMessageBoard ov009_021e0044_usa_m2c
#define CallReleaseMessageBoardResources ov009_021deb10_usa_m2c
#define CallSetUpMessageBoard ov009_021deb1c_usa_m2c
#define SetUpMessageBoard target_021deb28
#define ReleaseMessageBoardResources target_021df5ac
#define gSaveManager target_021a2d24
#define ReturnToPreviousScene target_020022b0
#define StopSoundAndFreeBuffer target_020061c8
#define CollectUnlockedItems target_020297b0
#define CommitSaveWithWorkerSync target_0202c25c
#define CallInitializeScenePromptControls target_0203566c
#define gSound target_020ca010
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/message_board.h"
#include "wwdiy/save.h"

void ReturnToPreviousScene(void *manager);
void StopSoundAndFreeBuffer(void *player);
void CollectUnlockedItems(void *save);
void CommitSaveWithWorkerSync(void *save);
void CallInitializeScenePromptControls(MessageBoard *board);
void SetUpMessageBoard(MessageBoard *board);
void ReleaseMessageBoardResources(MessageBoard *board);
/* data_020ca010, probably the menu music player (record_home.h). */
extern int gSound;
extern unsigned char target_0219f010[];
extern int gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;

/* The scene's start (Thunk_InitSceneAndStart): lets the save collect what
 * it has unlocked (probably the day's new threads), sets the two system
 * values, initializes the scene base's prompt controls and sets the screen
 * up (func_ov009_021deb28). */
void StartMessageBoard(MessageBoard *board) {
    CollectUnlockedItems(&gSaveManager);
    *(int *)(target_0219f010 + BOARD_SYSTEM_D8) = BOARD_SYSTEM_D8_VALUE;
    *(signed char *)(target_0219f010 + BOARD_SYSTEM_BUSY) = 1;
    CallInitializeScenePromptControls(board);
    SetUpMessageBoard(board);
}

/* Leaves the board (BOARD_HANDLER_LEAVE, after the back button's
 * fade-out): clears the system values, stops the menu sound, writes the
 * save if it is dirty (a thread was read) and returns to the scene below,
 * probably the studio. */
void LeaveMessageBoard(MessageBoard *board) {
    *(int *)(target_0219f010 + BOARD_SYSTEM_D8) = 0;
    *(signed char *)(target_0219f010 + BOARD_SYSTEM_BUSY) = 0;
    StopSoundAndFreeBuffer(&gSound);
    if (gSaveManagerHigh.dirty != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    ReturnToPreviousScene(board->base.manager);
}

/* Calls ReleaseMessageBoardResources (a slot of the scene's vtable). */
void CallReleaseMessageBoardResources(MessageBoard *board) {
    ReleaseMessageBoardResources(board);
}

/* Calls the screen setup func_ov009_021deb28 (a slot of the scene's
 * vtable). */
void CallSetUpMessageBoard(MessageBoard *board) {
    SetUpMessageBoard(board);
}
