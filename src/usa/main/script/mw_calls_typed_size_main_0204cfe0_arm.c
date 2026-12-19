/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FollowTouchPlaybackWithHand main_0204cfe0_usa_ast
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define WasTouchPressed target_020059d8
#define WasTouchReleased target_020059e0
#define ClearMotion target_0200d814
#define MoveMotionIntoPosition target_0200ee98
#define SetEntryAnimation target_02011960
#define MoveHandToNextTouch target_0204d0bc
/* NAMES END */
#include "wwdiy/event_script.h"
#include "wwdiy/system.h"

/* The touch record: x, y, pen down. The second declaration passes the hand
 * along, which the retail code does too. */
unsigned short *target_020059b4_a2(void *, int);
unsigned short *GetTouchPosition(void *);
unsigned char WasTouchPressed(void *); /* the pen just touched */
unsigned char WasTouchReleased(void *); /* the pen was just lifted */
void ClearMotion(void *);
void MoveMotionIntoPosition(void *);
void SetEntryAnimation(void *, int animation, int frame);
void MoveHandToNextTouch(void *);

#define SUB_SCREEN_Y 192               /* the touch screen starts at y 192 for the hand */
/* Word 0xF4 of the hand, cleared while it moves (EventProc.control120). */
#define HAND_WORD_F4(hand) (*(int *)((unsigned char *)(hand) + 0xF4))

/* While a pen recording plays and SCRIPT_HAND_FOLLOW_PEN is on, draws the
 * pointing hand (control120) at the pen: frame 1 while it touches; once it
 * is lifted frame 0, and the hand sets off for the next touch of the
 * recording (MoveHandToNextTouch). */
void FollowTouchPlaybackWithHand(EventProc *proc) {
    int hand;
    int movedHand;
    int down;
    unsigned short y;
    unsigned short x;

    if (gTouchInput.playing != 1) {
        return;
    }
    hand = (int)proc->control120;
    if (hand == 0) {
        return;
    }
    if (target_020059b4_a2(&gTouchInput, hand)[2] != 0) {
        down = 1;
    } else {
        down = 0;
    }
    if (down != 0) {
        if (WasTouchPressed(&gTouchInput) != 0) {
            MoveMotionIntoPosition(proc->control120);
            ClearMotion(proc->control120->motion);
            SetEntryAnimation(proc->control120, 0, 1);
            HAND_WORD_F4(proc->control120) = 0;
        }
        y = GetTouchPosition(&gTouchInput)[1];
        x = *GetTouchPosition(&gTouchInput);
        movedHand = (int)proc->control120;
        ((MenuSprite *)movedHand)->x = x;
        ((MenuSprite *)movedHand)->y = (short)(y + SUB_SCREEN_Y);
        return;
    }
    if (WasTouchReleased(&gTouchInput) == 0) {
        return;
    }
    SetEntryAnimation(proc->control120, 0, 0);
    MoveHandToNextTouch(proc);
}
