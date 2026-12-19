/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdHand main_02047bac_usa_m2c_consensus_control_sweep_sp2p4_default_last_11_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define LoadScriptHandTiles target_0204d1b0
#define PushAnimationChangeKeyframe target_0200d730
#define ReadScriptU8 target_0204c6d4
#define ClearMotion target_0200d814
#define MoveMotionIntoPosition target_0200ee98
/* NAMES END */
#include "wwdiy/event_script.h"

extern unsigned int gScriptOperands;
unsigned char ReadScriptU8(EventProc *, unsigned char *, unsigned int *);
void PushAnimationChangeKeyframe(void *motion, int frame, int animation);
void ClearMotion(void *motion);
void SetControlVisibility(MenuSprite *, int);
void MoveMotionIntoPosition(MenuSprite *);
void SetEntryAnimation(MenuSprite *, int animation, int frame);
void LoadScriptHandTiles(EventProc *, int hand);

/* Word 0xF4 of the hand, cleared while it moves (EventProc.control120). */
#define HAND_WORD_F4(hand) (*(int *)((unsigned char *)(hand) + 0xF4))
#define HAND_PENNY 0               /* LoadScriptHandTiles's hands */
#define HAND_WARIO 1
#define HAND_PLAYER 2
#define MOTION_LOOP 2              /* MenuSprite.motionFlags */

/* Script command 7 (SCRIPT_OP_HAND): the pointing hand that shows the
 * player what to do (proc->control120). Operand 0 is an enum
 * ScriptHandCommand. Returns 0 for a tap (it starts next frame), else 1. */
unsigned char ScriptCmdHand(EventProc *proc) {
    unsigned char command;
    MenuSprite *downHand;
    MenuSprite *upHand;
    MenuSprite *hand;

    if (proc->control120 == 0) {
        return 1U;
    }
    command = 0;
    ReadScriptU8(proc, &command, &gScriptOperands);
    switch (command) {
    case SCRIPT_HAND_SHOW:
        SetControlVisibility(proc->control120, 1);
        return 1U;
    case SCRIPT_HAND_HIDE:
        SetControlVisibility(proc->control120, 0);
        return 1U;
    case SCRIPT_HAND_UP:
        SetEntryAnimation(proc->control120, 0, 0);
        return 1U;
    case SCRIPT_HAND_DOWN:
        SetEntryAnimation(proc->control120, 0, 1);
        return 1U;
    case SCRIPT_HAND_TAP:
        MoveMotionIntoPosition(proc->control120);
        ClearMotion(proc->control120->motion);
        downHand = proc->control120;
        PushAnimationChangeKeyframe(downHand->motion, 0, (int)(short)(downHand->layout->animations[0] + 1));
        upHand = proc->control120;
        PushAnimationChangeKeyframe(upHand->motion, SCRIPT_HAND_TAP_FRAMES, (int)upHand->layout->animations[0]);
        hand = proc->control120;
        hand->motionFlags = (unsigned char)(hand->motionFlags & ~MOTION_LOOP);
        return 0U;
    case SCRIPT_HAND_STOP:
        HAND_WORD_F4(proc->control120) = 0;
        return 1U;
    case SCRIPT_HAND_FOLLOW_PEN:
        proc->flags = (unsigned char)(proc->flags | 2); /* EventProcBits.touchInput */
        return 1U;
    case SCRIPT_HAND_FOLLOW_OFF:
        proc->flags = (unsigned char)(proc->flags & ~2);
        return 1U;
    case SCRIPT_HAND_SHOW_PENNY:
        SetControlVisibility(proc->control120, 1);
        SetEntryAnimation(proc->control120, 0, 0);
        LoadScriptHandTiles(proc, HAND_PENNY);
        return 1U;
    case SCRIPT_HAND_SHOW_WARIO:
        SetControlVisibility(proc->control120, 1);
        SetEntryAnimation(proc->control120, 0, 0);
        LoadScriptHandTiles(proc, HAND_WARIO);
        return 1U;
    case SCRIPT_HAND_SHOW_PLAYER:
        SetControlVisibility(proc->control120, 1);
        SetEntryAnimation(proc->control120, 0, 2);
        LoadScriptHandTiles(proc, HAND_PLAYER);
        return 1U;
    default:
        return 0U;
    }
}
