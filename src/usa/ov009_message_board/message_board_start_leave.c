#include "wwdiy/message_board.h"
#include "wwdiy/save.h"

void ReturnToPreviousScene(void *manager);
void StopStreamEffect(void *player);
void CollectUnlockedItems(void *save);
void WriteSaveAndWait(void *save);
void StartSceneBase(MessageBoard *board);
void SetUpMessageBoard(MessageBoard *board);
void ReleaseMessageBoardResources(MessageBoard *board);
/* data_020ca010, probably the menu music player (record_home.h). */
extern int gSound;
extern unsigned char target_0219f010[];
extern int gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;

/* The scene's start (Thunk_StartMessageBoard): lets the save collect what
 * it has unlocked (probably the day's new threads), sets the two system
 * values, initializes the scene base's prompt controls and sets the screen
 * up (func_ov009_021deb28). */
void StartMessageBoard(MessageBoard *board) {
    CollectUnlockedItems(&gSaveManager);
    *(int *)(target_0219f010 + BOARD_SYSTEM_D8) = BOARD_SYSTEM_D8_VALUE;
    *(signed char *)(target_0219f010 + BOARD_SYSTEM_BUSY) = 1;
    StartSceneBase(board);
    SetUpMessageBoard(board);
}

/* Leaves the board (BOARD_HANDLER_LEAVE, after the back button's
 * fade-out): clears the system values, stops the menu sound, writes the
 * save if it is dirty (a thread was read) and returns to the scene below,
 * probably the studio. */
void LeaveMessageBoard(MessageBoard *board) {
    *(int *)(target_0219f010 + BOARD_SYSTEM_D8) = 0;
    *(signed char *)(target_0219f010 + BOARD_SYSTEM_BUSY) = 0;
    StopStreamEffect(&gSound);
    if (gSaveManagerHigh.dirty != 0) {
        WriteSaveAndWait(&gSaveManager);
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
