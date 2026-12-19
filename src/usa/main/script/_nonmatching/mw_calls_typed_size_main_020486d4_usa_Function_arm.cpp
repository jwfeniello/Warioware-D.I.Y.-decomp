/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdWaitControl main_020486d4_usa_Function
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define DetectSlotUse target_0204cf50
#define GetTouchHistoryEntry target_02005950
#define WasTouchPressed target_020059d8
#define WasTouchReleased target_020059e0
#define WasTouchPressedAt target_020059e8
#define WasTouchReleasedAt target_02005a2c
#define SetSpritePulse target_0200fab4
#define ReadScriptBoolean target_0204c52c
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
#define SetControlVisibility target_0200ea20
#define gScriptOperands target_021cc99c
/* NAMES END */
#include "wwdiy/script_commands.h"

extern "C" {
TouchPoint *GetTouchPosition(TouchInput *);
TouchPoint *GetTouchHistoryEntry(TouchInput *, int age);
int WasTouchPressed(TouchInput *);             /* the pen went down this frame */
int WasTouchReleased(TouchInput *);    /* it was lifted this frame */
int WasTouchPressedAt(TouchInput *, int age);
int WasTouchReleasedAt(TouchInput *, int age);
int DetectSlotUse(EventProc *, int held, int active, int repeat, int release, u8 *seen, u8 *prior,
                  u8 *repeated, int onRepeat, int onPress, int onRelease);
void SetSpritePulse(MenuSprite *, int on, int value);
}

/* ReadScriptBoolean with the fourth argument the retail call passes, which is not
 * read. */
typedef u8 (*ReadBooleanWith4)(EventProc *, u8 *value, const EventScriptOperand *, int);
/* EVENT_SLOT_CONTROL and EVENT_SLOT_LABEL in the shape of this draft's code: the
 * slot's offset is worked out before it is added to the processor. */
#define SLOT_FIELD(field, i) ((int)EVENT_SLOT_OFFSET(field) + (i) * (int)sizeof(EventProcSlot))
#define HELD(i) \
  (*(MenuSprite **)((u8 *)proc + SLOT_FIELD(control, i)))
#define LABEL(i) (((u8 *)proc)[SLOT_FIELD(unknown4, i)])
/* EventSlotBits and HeldControlBits as masks and bit numbers. */
#define SLOT_LOCKED 1
#define SLOT_STOP_PULSE 2
#define SLOT_WITH_PARENT 8
#define SLOT_SLIDE_ONTO_BIT 4
#define SLOT_ON_RELEASE_BIT 5
#define HELD_EVERY_SAMPLE 8
#define HELD_WAS_INSIDE 0x10
#define HELD_WAS_DOWN 0x20
#define MISS_SLOT 4                        /* gets the control a touch elsewhere hit */
#define MAX_SAMPLES 120                    /* samples looked at in one frame */
/* `found`: the slot used, or one of these. */
#define NOTHING (-1)
#define ANY_TOUCH 5
/* The controls' virtual slots 11 and 12: whether the pen is on it now, and
 * whether it was `age` samples ago. */
typedef int (*TouchedMethod)(MenuSprite *);
typedef int (*TouchedAtMethod)(MenuSprite *, int age);
#define IS_TOUCHED(control) (((TouchedMethod)(*(void ***)(control))[11])(control))
#define WAS_TOUCHED(control, age) (((TouchedAtMethod)(*(void ***)(control))[12])(control, age))

/* Draft, not matching yet. SCRIPT_OP_WAIT_CONTROL: waits until the player uses one of
 * the controls in the slots and jumps to its label (DetectSlotUse says what counts
 * as use; for a control with bit 3 of its second flag byte every touch sample since
 * the last frame is looked at). A touch elsewhere jumps to the label of ScriptCmdMissLabel, if
 * one is set, with the control that was hit in slot 4. Operand: [any touch ends
 * it]. */
extern "C" int ScriptCmdWaitControl(EventProc *proc) {
  proc->waiting = 1;
  if (((MenuList *)proc->list.parent)->flags & SCENE_CONTROL_LOCKED)
    return 0;
  u8 anyTouchEnds = 0;
  u8 wasDown, wasInside, pressed;
  ((ReadBooleanWith4)ReadScriptBoolean)(proc, &anyTouchEnds, gScriptOperands, 0);
  int count = 0;
  int result = 0;
  int found = NOTHING;
  for (int i = 0; i < EVENT_HOLD_SLOTS; i++) {
    MenuSprite *control = HELD(i);
    if (control == 0)
      continue;
    u8 *flags = (u8 *)&EVENT_SLOT_BITS(proc, i);
    control->flags = (control->flags & ~SCENE_CONTROL_LOCKED) | ((*flags & SLOT_LOCKED) << 7);
    control = HELD(i);
    control->flags21 = (control->flags21 & ~CONTROL_ALLOWED) | ((!(*flags & SLOT_LOCKED)) << 1);
    count++;
    wasDown = (HELD(i)->flags21 & HELD_WAS_DOWN) != 0;
    wasInside = (HELD(i)->flags21 & HELD_WAS_INSIDE) != 0;
    pressed = (HELD(i)->flags21 & MENU_CONTROL_HELD) != 0;
    int used = 0;
    if (!(HELD(i)->flags21 & HELD_EVERY_SAMPLE)) {
      int inside = 0;
      if (GetTouchPosition(&gTouchInput)->down != 0) {
        MenuSprite *held = HELD(i);
        if (IS_TOUCHED(held))
          inside = 1;
      }
      int down = GetTouchPosition(&gTouchInput)->down != 0;
      int onRelease = (*flags >> SLOT_ON_RELEASE_BIT) & 1;
      int wentDown = WasTouchPressed(&gTouchInput);
      int wentUp = WasTouchReleased(&gTouchInput);
      used = DetectSlotUse(proc, down, inside, wentDown, wentUp, &wasDown, &wasInside, &pressed, onRelease == 0, (*flags >> SLOT_SLIDE_ONTO_BIT) & 1, onRelease);
    } else {
      unsigned samples = gTouchInput.newSamples + 1;
      if (samples > MAX_SAMPLES)
        samples = MAX_SAMPLES;
      for (int age = samples - 2; age >= 0; age--) {
        int inside = 0;
        if (GetTouchHistoryEntry(&gTouchInput, age)->down != 0) {
          MenuSprite *held = HELD(i);
          if (WAS_TOUCHED(held, age))
            inside = 1;
        }
        int down = GetTouchHistoryEntry(&gTouchInput, age)->down != 0;
        int onRelease = (*flags >> SLOT_ON_RELEASE_BIT) & 1;
        int wentDown = WasTouchPressedAt(&gTouchInput, age);
        int wentUp = WasTouchReleasedAt(&gTouchInput, age);
        used = DetectSlotUse(proc, down, inside, wentDown, wentUp, &wasDown, &wasInside, &pressed, onRelease == 0, (*flags >> SLOT_SLIDE_ONTO_BIT) & 1, onRelease);
        if (used)
          break;
      }
    }
    if (used == 0)
      continue;
    if (*flags & SLOT_WITH_PARENT) {
      MenuSprite *held = HELD(i);
      MenuList *parent = (MenuList *)held->parent;
      if (parent) {
        parent->flags = (parent->flags & ~SCENE_CONTROL_LOCKED) | (((held->flags & SCENE_CONTROL_LOCKED) != 0) << 7);
        held = HELD(i);
        parent->flags21 = (parent->flags21 & ~CONTROL_ALLOWED) | (((held->flags21 & CONTROL_ALLOWED) != 0) << 1);
      }
    }
    found = i;
    if (*flags & SLOT_STOP_PULSE)
      SetSpritePulse(HELD(i), 0, 0);
    if (LABEL(i) != EVENT_SCRIPT_NO_LABEL)
      JumpToScriptLabel(&gTutorialScript, LABEL(i), 0);
    result = 0;
    break;
  }
  if (found == NOTHING && SCRIPT_MISS_LABEL(proc) != EVENT_SCRIPT_NO_LABEL &&
      WasTouchPressed(&gTouchInput)) {
    SetControlVisibility(proc, 0);
    int y = (short)GetTouchPosition(&gTouchInput)->y;
    int x = (short)GetTouchPosition(&gTouchInput)->x;
    void *scene = proc->list.parent;
    MenuSprite *hit = FIND_SCENE_CONTROL(scene, x, y);
    SetControlVisibility(proc, 1);
    if (hit == 0) {
      EVENT_SLOT_CONTROL(proc, MISS_SLOT) = 0;
    } else {
      EVENT_SLOT_CONTROL(proc, MISS_SLOT) = hit;
      found = MISS_SLOT;
      JumpToScriptLabel(&gTutorialScript, SCRIPT_MISS_LABEL(proc), 0);
    }
  }
  if (found == NOTHING && anyTouchEnds && GetTouchPosition(&gTouchInput)->down != 0) {
    found = ANY_TOUCH;
    result = 1;
  }
  if (count != 0 && found == NOTHING)
    return 0;
  proc->waiting = 0;
  return result;
}
