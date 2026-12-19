/* What the handlers of the tutorial script commands share (main
 * 0x02048000-0x0204d200): the reading of operands, the cast of the scene to
 * the screen a command is for, and the control slots. The operations and
 * their operands are in wwdiy/event_script.h. C++ only. */
#ifndef WWDIY_SCRIPT_COMMANDS_H
#define WWDIY_SCRIPT_COMMANDS_H
#include "wwdiy/event_script.h"
#include "wwdiy/system_small.h"
typedef unsigned char u8;

/* ---- Operands ----
 * The handlers read the current command with
 *     u8 *command = (u8 *)&gScriptCommand;
 *     ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 0));
 * `command` is a byte pointer because through EventScriptCommand the compiler
 * loads the address of each operand as a constant of its own. */
#define SCRIPT_OPERAND(command, i) ((const EventScriptOperand *)((command) + 4 + (i) * 8))
#define SCRIPT_OPERATION(command) (*(int *)(command))

extern "C" {
extern EventScriptCommand target_021cc998;   /* gScriptCommand, gTutorialScript.current */
extern EventScriptOperand target_021cc99c[]; /* gScriptOperands, its operands */
extern EventScriptState target_021cc990;     /* gTutorialScript */
extern TouchInput target_020c97d8;           /* gTouchInput */
/* Each reads an operand, following a variable, stores it in *value and returns
 * it; a missing operand leaves *value as it is. */
u8 target_0204c52c(EventProc *, u8 *value, const EventScriptOperand *);             /* ReadScriptBoolean */
u8 target_0204c6d4(EventProc *, u8 *value, const EventScriptOperand *);             /* ReadScriptU8 */
signed char target_0204d2f8(EventProc *, signed char *value, const EventScriptOperand *); /* ReadScriptS8 */
void target_0204d3b4(EventProc *, signed char *value, const EventScriptOperand *);  /* ReadScriptOperator */
unsigned short target_0204c790(EventProc *, unsigned short *value, const EventScriptOperand *); /* ReadScriptU16 */
short target_0204c84c(EventProc *, short *value, const EventScriptOperand *);       /* ReadScriptS16 */
int target_0204ce94(EventProc *, int *value, const EventScriptOperand *);           /* ReadScriptS32 */
EventScriptOperand *target_02048db8(EventScriptState *, unsigned variable);         /* GetScriptVariableSlot */
void target_02034f04(EventScriptState *, int label, int);                           /* JumpToScriptLabel */
void target_0200ea20(void *control, int visible);                                   /* SetControlVisibility */
}

/* ---- The scene ----
 * Declares `name`, the scene as the class of `typeInfo` (gTypeInfoC...), null
 * when it is another screen: a command for one screen does nothing on the
 * others. */
extern "C" {
extern u8 target_020c0544[];                 /* gTypeInfoCDisplayObject */
u8 *target_020b6384(void *object, const void *from, const void *to, int hint); /* __dynamic_cast */
}
extern "C" {
extern u8 gTypeInfoIMenuBase[], gTypeInfoCTutorialBalloon[], gTypeInfoCGTHome[], gTypeInfoCGTCEditor[],
    gTypeInfoCGTSEditor[], gTypeInfoCGTOEditor[], gTypeInfoCGTGEditor[], gTypeInfoCEvent[],
    gTypeInfoCShop[], gTypeInfoCRTEditor[];
}
#define SCENE_AS(type, name, proc, typeInfo) \
  type *name = (type *)(proc)->list.parent; \
  if (name) \
    name = (type *)target_020b6384(name, target_020c0544, typeInfo, DYNAMIC_CAST_NO_HINT)

/* Finds the control of the scene at a point of the screen (virtual slot 15 of
 * the widget lists); the event processor, which covers the screen, has to be
 * hidden meanwhile. */
typedef MenuSprite *(*FindControlMethod)(void *list, int x, int y);
#define LIST_SLOT_FIND_CONTROL 15
#define FIND_SCENE_CONTROL(scene, x, y) \
  ((*(FindControlMethod **)(scene))[LIST_SLOT_FIND_CONTROL](scene, x, y))

/* ---- The control slots (EventProc.slots) ----
 * The control a slot holds (null for none), the label the script jumps to when
 * it is used (EVENT_SCRIPT_NO_LABEL for none), and its flags. The retail code
 * reaches each in its own way, with the slot's 8 bytes or the field's offset
 * added to the processor first; proc->slots[i] compiles differently. */
#define EVENT_SLOT_OFFSET(field) ((unsigned long)&((EventProc *)0)->slots[0].field)
#define EVENT_SLOT_CONTROL(proc, i) \
  (*(MenuSprite **)((u8 *)(proc) + (i) * sizeof(EventProcSlot) + EVENT_SLOT_OFFSET(control)))
#define EVENT_SLOT_LABEL(proc, i) \
  (((u8 *)(proc) + (i) * sizeof(EventProcSlot))[EVENT_SLOT_OFFSET(unknown4)])
#define EVENT_SLOT_BITS(proc, i) \
  (*(EventSlotBits *)((u8 *)(proc) + EVENT_SLOT_OFFSET(flags) + (i) * sizeof(EventProcSlot)))
#define EVENT_HOLD_SLOTS 4         /* slots the commands fill; slot 4 gets what a touch elsewhere hit */

/* MenuSprite.flags21 as the script uses it on the controls it holds. */
typedef struct HeldControlBits {
  u8 takesTouch : 1;               /* bit 0 */
  /* bit 1: the script lets the player use it; probably it then reacts although
   * the event processor blocks the rest of the screen. */
  u8 allowed : 1;
  u8 bit2 : 1;
  u8 everySample : 1;              /* bit 3: every touch sample counts, not one a frame */
  u8 wasInside : 1;                /* bit 4: the pen was on it */
  u8 wasDown : 1;                  /* bit 5: the pen was down */
  u8 pressed : 1;                  /* bit 6: the pen went down on it (MENU_CONTROL_HELD) */
  u8 bit7 : 1;
} HeldControlBits;
#define CONTROL_ALLOWED 2          /* `allowed` as a mask */
#define HELD_CONTROL_BITS(control) ((HeldControlBits *)&(control)->flags21)
/* MenuList.flags21 bit 0 of the event processor: while it is clear touches go
 * to the scene; EventProcBits.visible sets it again every frame. */
#define LIST_TAKES_TOUCH 1

/* ---- EventProc fields with a wider meaning than their name ---- */
/* 0xD6 the label of SCRIPT_OP_MISS_LABEL. */
#define SCRIPT_MISS_LABEL(proc) ((proc)->unknownD6)
/* 0x308, 0xE0 and 0xDC: the pen recording that plays, its samples and how many
 * of them are played a frame. */
#define SCRIPT_RECORDING(proc) ((proc)->heap308)
#define SCRIPT_RECORDING_LENGTH(proc) ((proc)->unknownE0)
#define SCRIPT_RECORDING_STEP(proc) ((proc)->unknownDC)
/* 0xD8 the first BG character of the prompts' text. */
#define SCRIPT_PROMPT_TILE(proc) (*(unsigned short *)&(proc)->unknownD8)
#define SCRIPT_FRAMES(n) ((n) << 12) /* frames on EventProc.list.timer */

#endif
