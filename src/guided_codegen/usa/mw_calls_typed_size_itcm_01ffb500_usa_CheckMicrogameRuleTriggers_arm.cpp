typedef unsigned char u8;
enum TriggerKind {
  TriggerTouch = 1,
  TriggerTime = 2,
  TriggerContact = 3,
  TriggerObjectSwitch = 4,
  TriggerAnimation = 5,
  TriggerGameOutcome = 6
};
struct Trigger {
  int kind, mode, value, extra[5];
};
extern "C" {
void target_01ffd19c(u8 *, int, int);
int target_020b3f68(int, int);
}

extern "C" int itcm_01ffb500_usa_CheckMicrogameRuleTriggers(u8 *runtime,
                                                            int firstTick,
                                                            int objectIndex,
                                                            int ruleIndex) {
  int slot;
  Trigger *trigger;
  u8 *state;
  u8 *contactStates;
  u8 *randomTriggerTimes;
  Trigger *triggers;
  int passed;
  triggers =
      (Trigger *)(runtime + 0x27804 + objectIndex * 0x480 + ruleIndex * 192);
  if (!triggers->kind)
    return 0;
  target_01ffd19c(runtime, objectIndex, ruleIndex);
  state = runtime + objectIndex * 0x2a14;
  randomTriggerTimes = state + ruleIndex * 24;
  contactStates = state + ruleIndex * 6;
  passed = 0;
  for (slot = 0; slot < 6; ++slot) {
    trigger = &triggers[slot];
    switch (trigger->kind) {

    case TriggerTouch:
      if (!firstTick)
        return 0;
      switch (trigger->mode) {
      case 0:
        if (!state[0x51])
          return 0;
        break;
      case 1:
        if (!runtime[0x28])
          return 0;
        break;
      }
      break;
    case TriggerTime: {
      int now = target_020b3f68(*(int *)(runtime + 0x2c) * 2, 15) / 4096;
      switch (trigger->mode) {
      case 0: {
        int when = trigger->value;
        switch ((*(u8 **)runtime)[0xe605]) {
        case 0:
          if (when > 32)
            when = 32;
          break;
        case 1:
          if (when > 64)
            when = 64;
          break;
        }
        if (when <= *(int *)(runtime + 0x48))
          return 0;
        if (when > now)
          return 0;
        break;
      }
      case 1: {
        int when = *(int *)(randomTriggerTimes + slot * 4 + 0x2944);
        if (when <= *(int *)(runtime + 0x48))
          return 0;
        if (when > now)
          return 0;
        break;
      }
      }
      break;
    }
    case TriggerContact:
      switch (trigger->mode) {
      case 0:
        if (!(contactStates + slot)[0xdc])
          return 0;
        break;
      case 1:
        if (!(contactStates + slot)[0xb8])
          return 0;
        break;
      }
      break;
    case TriggerObjectSwitch:
      if (trigger->mode != -1) {
        switch (trigger->value) {
        case 0:
          if (!(runtime + trigger->mode * 0x2a14)[0x53])
            return 0;
          if ((runtime + trigger->mode * 0x2a14)[0x54])
            return 0;
          break;
        case 1:
          if (!(runtime + trigger->mode * 0x2a14)[0x53])
            return 0;
          break;
        case 2:
          if ((runtime + trigger->mode * 0x2a14)[0x53])
            return 0;
          if (!(runtime + trigger->mode * 0x2a14)[0x54])
            return 0;
          break;
        case 3:
          if ((runtime + trigger->mode * 0x2a14)[0x53])
            return 0;
          break;
        }
      }
      break;
    case TriggerAnimation:
      switch (trigger->mode) {
      case 0:
        if (*(int *)(state + 0xa4) != trigger->value)
          return 0;
        break;
      case 1:
        if (!state[0x56])
          return 0;
        break;
      }
      break;
    case TriggerGameOutcome:
      switch (trigger->mode) {
      case 0:
        if (!runtime[0x42])
          return 0;
        break;
      case 1:
        if (!runtime[0x43])
          return 0;
        break;
      case 2:
        if (!runtime[0x40])
          return 0;
        break;
      case 3:
        if (!runtime[0x41])
          return 0;
        break;
      case 4:
        if (runtime[0x40])
          return 0;
        break;
      case 5:
        if (runtime[0x41])
          return 0;
        break;
      }
      break;
    default:
      return passed;
    }
    passed = 1;
  }
  return 1;
}
