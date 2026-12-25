#include "wwdiy/script_commands.h"

extern "C" {
TouchSample *GetTouchPosition(TouchInput *);
TouchSample *GetTouchHistoryEntry(TouchInput *, int age);
bool WasTouchPressed(TouchInput *);      /* the pen went down this frame */
bool WasTouchReleased(TouchInput *);     /* it was lifted this frame */
bool WasTouchPressedAt(TouchInput *, int age);
bool WasTouchReleasedAt(TouchInput *, int age);
u8 DetectSlotUse(EventProc *, int held, u8 active, int repeat, u8 release, u8 *seen, u8 *prior,
                 u8 *repeated, u8 onRepeat, u8 onPress, u8 onRelease);
void SetSpritePulse(MenuSprite *, int on, int value);
}

#define MISS_SLOT 4                      /* gets the control a touch elsewhere hit */
#define MAX_SAMPLES 120                  /* samples looked at in one frame */
/* `found`: the slot used, or one of these. */
#define NOTHING (-1)
#define ANY_TOUCH 5
/* The controls' virtual slots 11 and 12: whether the pen is on it now, and
 * whether it was `age` samples ago. */
typedef bool (*TouchedMethod)(MenuSprite *);
typedef bool (*TouchedAtMethod)(MenuSprite *, int age);
#define IS_TOUCHED(control) (((TouchedMethod)(*(void ***)(control))[11])(control))
#define WAS_TOUCHED(control, age) (((TouchedAtMethod)(*(void ***)(control))[12])(control, age))
#define SLOT_BITS(slot) ((EventSlotBits *)&(slot).flags)

#pragma always_inline on
static inline bool IsTouchDown(TouchInput *touch) { return GetTouchPosition(touch)->down != 0; }
static inline bool WasTouchDown(TouchInput *touch, int age) {
  return GetTouchHistoryEntry(touch, age)->down != 0;
}
static inline bool IsLocked(const MenuSprite *control) { return MENU_CONTROL_BITS(control)->locked; }
static inline bool IsAllowed(const MenuSprite *control) { return HELD_CONTROL_BITS(control)->allowed; }
static inline bool WasDown(const MenuSprite *control) { return HELD_CONTROL_BITS(control)->wasDown; }
static inline bool WasInside(const MenuSprite *control) { return HELD_CONTROL_BITS(control)->wasInside; }
static inline bool IsPressed(const MenuSprite *control) { return HELD_CONTROL_BITS(control)->pressed; }

/* SCRIPT_OP_WAIT_CONTROL: waits until the player uses one of the controls in the
 * slots and jumps to its label (DetectSlotUse says what counts as use; for a
 * control with HeldControlBits.everySample every touch sample since the last frame
 * is looked at). A touch elsewhere jumps to the label of ScriptCmdMissLabel, if one
 * is set, with the control that was hit in slot 4. Operand: [any touch ends it],
 * which makes the command return 1. Ends at once when no slot holds a control. */
extern "C" int ScriptCmdWaitControl(EventProc *proc) {
  proc->waiting = 1;
  if (MENU_CONTROL_BITS((MenuList *)proc->list.parent)->locked)
    return 0;
  u8 anyTouchEnds = 0;
  ReadScriptBoolean(proc, &anyTouchEnds, gScriptOperands);
  bool result = 0;
  int count = 0;
  int found = NOTHING;
  for (int i = 0; i < EVENT_HOLD_SLOTS; i++) {
    if (!proc->slots[i].control)
      continue;
    count++;
    MENU_CONTROL_BITS(proc->slots[i].control)->locked = SLOT_BITS(proc->slots[i])->locked;
    HELD_CONTROL_BITS(proc->slots[i].control)->allowed = !SLOT_BITS(proc->slots[i])->locked;
    u8 used = 0;
    u8 wasDown = WasDown(proc->slots[i].control);
    u8 wasInside = WasInside(proc->slots[i].control);
    u8 pressed = IsPressed(proc->slots[i].control);
    if (!HELD_CONTROL_BITS(proc->slots[i].control)->everySample) {
      bool inside = false;
      if (IsTouchDown(&gTouchInput) && IS_TOUCHED(proc->slots[i].control))
        inside = true;
      bool down = IsTouchDown(&gTouchInput);
      u8 onRelease = SLOT_BITS(proc->slots[i])->onRelease;
      used = DetectSlotUse(proc, down, inside, WasTouchPressed(&gTouchInput),
                           WasTouchReleased(&gTouchInput), &wasDown, &wasInside, &pressed,
                           !onRelease, SLOT_BITS(proc->slots[i])->slideOnto, onRelease);
    } else {
      unsigned samples = gTouchInput.newSamples + 1;
      if (samples > MAX_SAMPLES)
        samples = MAX_SAMPLES;
      for (long age = samples - 2; age >= 0; age--) {
        bool inside = false;
        if (WasTouchDown(&gTouchInput, age) && WAS_TOUCHED(proc->slots[i].control, age))
          inside = true;
        bool down = WasTouchDown(&gTouchInput, age);
        u8 onRelease = SLOT_BITS(proc->slots[i])->onRelease;
        used = DetectSlotUse(proc, down, inside, WasTouchPressedAt(&gTouchInput, age),
                             WasTouchReleasedAt(&gTouchInput, age), &wasDown, &wasInside, &pressed,
                             !onRelease, SLOT_BITS(proc->slots[i])->slideOnto, onRelease);
        if (used)
          break;
      }
    }
    if (!used)
      continue;
    if (SLOT_BITS(proc->slots[i])->withParent) {
      MenuList *parent = (MenuList *)proc->slots[i].control->parent;
      if (parent) {
        MENU_CONTROL_BITS(parent)->locked = IsLocked(proc->slots[i].control);
        HELD_CONTROL_BITS(parent)->allowed = IsAllowed(proc->slots[i].control);
      }
    }
    found = i;
    if (SLOT_BITS(proc->slots[i])->stopPulse)
      SetSpritePulse(proc->slots[i].control, 0, 0);
    if (proc->slots[i].unknown4 != EVENT_SCRIPT_NO_LABEL)
      JumpToScriptLabel(&gTutorialScript, proc->slots[i].unknown4, 0);
    result = 0;
    break;
  }
  if (found == NOTHING && SCRIPT_MISS_LABEL(proc) != EVENT_SCRIPT_NO_LABEL &&
      WasTouchPressed(&gTouchInput)) {
    SetControlVisibility(proc, 0);
    short y = GetTouchPosition(&gTouchInput)->y;
    short x = GetTouchPosition(&gTouchInput)->x;
    MenuSprite *hit = FIND_SCENE_CONTROL(proc->list.parent, x, y);
    SetControlVisibility(proc, 1);
    if (!hit) {
      proc->slots[MISS_SLOT].control = 0;
    } else {
      proc->slots[MISS_SLOT].control = hit;
      found = MISS_SLOT;
      JumpToScriptLabel(&gTutorialScript, SCRIPT_MISS_LABEL(proc), 0);
    }
  }
  if (found == NOTHING && anyTouchEnds && IsTouchDown(&gTouchInput)) {
    found = ANY_TOUCH;
    result = 1;
  }
  if (count != 0 && found == NOTHING)
    return 0;
  proc->waiting = 0;
  return result;
}
