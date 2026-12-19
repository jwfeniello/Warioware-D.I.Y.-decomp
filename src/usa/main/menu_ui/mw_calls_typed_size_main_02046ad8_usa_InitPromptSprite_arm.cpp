/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructEventProc main_02046ad8_usa_InitPromptSprite
#define gNoCallback target_020bfc00
#define ConstructImageBuffer target_01ff81c4
#define ConstructSoundPlayer target_02005b54
#define gEventProcVtable target_020c2860
#define ConstructDisplayContainer target_0200fe84
#define ConstructSavingWindow target_02039e10
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* Bits of EventProc.flags (as EventProcBits) and of a slot's flags. */
struct TextFlags {
  u8 a : 1, b : 1, c : 1, d : 1, e : 1, reserved : 3;
};
extern "C" void ConstructImageBuffer(CanvasSurface *), ConstructSoundPlayer(u8 *);
extern "C" {
/* CEventProc's vtable. */
extern u8 gEventProcVtable[];
extern SceneCallback gNoCallback;
void ConstructDisplayContainer(EventProc *), ConstructSavingWindow(MenuPromptSprite *);
}

/* Constructs the event processor (CEventProc): a 128 x 96 list at
 * (128, 96), waiting (no command runs until a script starts), no objects,
 * empty slots, no callbacks. */
extern "C" EventProc *ConstructEventProc(EventProc *proc) {
  ConstructDisplayContainer(proc);
  proc->list.vtable = gEventProcVtable;
  ConstructImageBuffer(&proc->image);
  ConstructSavingWindow(&proc->sprite);
  ConstructSoundPlayer(proc->sound);
  proc->waiting = 1;
  proc->delayFrames = 0;
  proc->promptTiles = 0;
  proc->unknownD8 = 0;
  proc->promptList = 0;
  proc->animation = 0;
  proc->balloon = 0;
  proc->control120 = 0;
  proc->mask = 0;
  for (int i = 0; i < EVENT_PROC_SLOTS; ++i) {
    /* The slot addressed as the object moved by 8 * i bytes;
     * &proc->slots[i] compiles differently. */
    EventProc *entry = (EventProc *)((u8 *)proc + sizeof(EventProcSlot) * i);
    entry->slots[0].control = 0;
    entry->slots[0].unknown4 = 0;
    /* slots[i].flags, indexed from slot 0's flags byte. */
    TextFlags &bits = *(TextFlags *)&(&proc->slots[0].flags)[8 * i];
    bits.a = 0;
    bits.c = 0;
  }
  proc->unknownD6 = EVENT_PROC_NO_SELECTION;
  TextFlags &flags = *(TextFlags *)&proc->flags;
  flags.a = 0;
  flags.b = 0;
  flags.c = 0;
  flags.d = 0;
  flags.e = 0;
  proc->callback2E8 = gNoCallback;
  proc->callback2E0 = gNoCallback;
  proc->callback2F0 = gNoCallback;
  proc->callback2F8 = gNoCallback;
  proc->heap308 = 0;
  proc->unknownDC = 1;
  proc->unknownE0 = 1;
  proc->list.x = 128;
  proc->list.y = 96;
  proc->list.touchWidth = 128;
  proc->list.touchHeight = 96;
  return proc;
}
