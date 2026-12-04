typedef unsigned char u8;
enum ContactShape { ObjectContact, RectangleContact };
struct Trigger {
  int kind, mode, otherIndex, x1, y1, x2, y2, shape;
};
extern "C" {
int target_01ff97f0(u8 *, u8 *, u8 *, int),
    target_01ff9a30(u8 *, u8 *, int, int, int, int);
void target_01ff96b8(u8 *, int, int, int);
}

extern "C" void itcm_01ffd19c_usa_UpdateMicrogameRuleContacts(u8 *runtime,
                                                              int objectIndex,
                                                              int ruleIndex) {
  u8 *objects;
  int offset;
  u8 *current;
  int slot;
  Trigger *trigger;
  Trigger *triggers;
  objects = runtime + 0x50;
  offset = objectIndex * 0x2a14;
  current = objects + offset;
  triggers =
      (Trigger *)(runtime + 0x27804 + objectIndex * 0x480 + ruleIndex * 192);
  for (slot = 0; slot < 6; ++slot) {
    trigger = &triggers[slot];
    if (!trigger->kind)
      break;
    if (trigger->kind == 3) {
      switch (trigger->shape) {
      case ObjectContact: {
        int otherIndex = trigger->otherIndex; // A linked-object contact can
                                              // also satisfy this trigger.
        int hit = target_01ff97f0(current, *(u8 **)runtime,
                                  (runtime + 0x50) + otherIndex * 0x2a14, 0) ||
                  ((*(unsigned short *)(runtime + offset + 0x2940) >>
                    trigger->otherIndex) == 1);
        target_01ff96b8(current, ruleIndex, slot, hit);
        break;
      }
      case RectangleContact:
        target_01ff96b8(current, ruleIndex, slot,
                        target_01ff9a30(current, *(u8 **)runtime, trigger->x1,
                                        trigger->y1, trigger->x2, trigger->y2));
        break;
      }
    }
  }
}
