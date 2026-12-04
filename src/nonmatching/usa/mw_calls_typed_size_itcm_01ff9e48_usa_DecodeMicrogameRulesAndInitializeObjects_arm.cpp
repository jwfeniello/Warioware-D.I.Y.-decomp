typedef unsigned char u8;
typedef unsigned u32;
typedef int s32;
typedef short s16;
extern "C" {
int target_0202d690(u8 *, int, int), target_0202d6f8(u8 *, int, int),
    target_0202de40(u8 *), target_020322b0(int, int, int);
unsigned target_01ff8024(u8 *);
void target_020346e8(u8 *, int), target_0209561c(void *, int, int),
    target_01ff90e4(u8 *), target_01ff93bc(u8 *, u8 *),
    target_01ff94c8(u8 *, u8 *), target_01ffabd0(u8 *, int),
    target_01ffd420(u8 *, int, u8 *);
}

extern "C" void
itcm_01ff9e48_usa_DecodeMicrogameRulesAndInitializeObjects(u8 *runtime) {
  if (!*(u8 **)runtime)
    return;
  u8 deferred[15];
  int order[15];
  *(int *)(runtime + 12) = (*(u8 **)runtime)[0xb95a];
  target_020346e8(runtime + 8, 0);
  for (int i = 0; i < 15; ++i)
    deferred[i] = 0;
  target_0209561c(runtime + 0x27804, 0, 0x4380);
  target_0209561c(runtime + 0x2bb84, 0, 0x6540);
  target_0209561c(runtime + 0x2bb84, 0, 0x120);
  for (int object = 0; object < 15; ++object) {
    if (!target_0202de40(*(u8 **)runtime + 0xbb89 + object * 720))
      continue;
    for (int rule = 0; rule < 6; ++rule) {
      u8 *record = *(u8 **)runtime + 0xbb89 + object * 720 + rule * 120;
      int *triggers = (int *)(runtime + 0x27804 + object * 0x480 + rule * 192);
      for (int i = 0; i < 6; ++i) {
        u8 *packed = record + i * 8;
        if (target_020322b0(target_0202d690(packed, 52, 2), 0, 2) == 1) {
          triggers[0] = 0;
          break;
        }
        int *fields = triggers + i * 8;
        int kind = target_020322b0(target_0202d690(packed, 0, 4), 0, 6);
        fields[0] = kind;
        switch (kind) {
        default:
          break;
        case 1:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 2), 0U, 1U);
          break;
        case 2:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 1U);
          fields[2] = target_0202d6f8(packed, 0xC, 8);
          fields[3] = target_0202d6f8(packed, 0x14, 8);
          break;
        case 3:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 2), 0U, 1U);
          fields[2] = target_020322b0(target_0202d690(packed, 6, 4), 0U, 0xEU);
          fields[3] = (s32)(s16)target_0202d6f8(packed, 0xA, 0xA);
          fields[4] = (s32)(s16)target_0202d6f8(packed, 0x14, 0xA);
          fields[5] = (s32)(s16)target_0202d6f8(packed, 0x1E, 0xA);
          fields[6] = (s32)(s16)target_0202d6f8(packed, 0x28, 0xA);
          fields[7] = target_020322b0(target_0202d690(packed, 0x32, 2), 0U, 1U);
          break;
        case 4:
          fields[1] =
              target_020322b0(target_0202d690(packed, 0xC, 4), 0U, 0xEU);
          fields[2] = target_020322b0(target_0202d690(packed, 0x10, 8), 0U, 3U);
          break;
        case 5:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 1U);
          fields[2] = target_020322b0(target_0202d690(packed, 0xC, 8), 0U, 3U);
          break;
        case 6:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 5U);
          break;
        }
      }
      int kept = 0;
      for (int slot = 0; slot < 6; ++slot) {
        u8 *packed = record + 48 + slot * 12;
        if (rule && target_020322b0(target_0202d690(packed, 68, 2), 0, 2) == 1)
          continue;
        int *fields = (int *)(runtime + 0x2bb84 + object * 0x6c0 + rule * 288 +
                              kept * 48);
        int kind = target_020322b0(target_0202d690(packed, 0, 4), 0, 7);
        fields[0] = kind;
        int motion;
        switch (kind) {
        case 3:
          break;
        default:
        case 0:
          slot = 5;
          break;
        case 1:
          motion = target_020322b0(target_0202d690(packed, 4, 4), 0U, 5U);
          fields[1] = motion;
          switch (motion) {
          default:
            break;
          case 0:
            fields[2] = target_020322b0(target_0202d690(packed, 8, 2), 0U, 1U);
            fields[3] =
                target_020322b0(target_0202d690(packed, 0xA, 2), 0U, 1U);
            fields[4] =
                target_020322b0(target_0202d690(packed, 0xC, 4), 0U, 0xEU);
            fields[5] = (u32)(s16)target_0202d6f8(packed, 0x10, 0xA);
            fields[6] = (s32)(s16)target_0202d6f8(packed, 0x1A, 0xA);
            fields[7] =
                target_020322b0(target_0202d690(packed, 0x24, 2), 0U, 2U);
            fields[8] = (u32)(s16)target_0202d6f8(packed, 0x26, 0xA);
            fields[9] = (s32)(s16)target_0202d6f8(packed, 0x30, 0xA);
            fields[10] =
                target_020322b0(target_0202d690(packed, 0x3A, 4), 0U, 7U);
            fields[11] =
                target_020322b0(target_0202d690(packed, 0x3E, 3), 0U, 4U);
            break;
          case 1:
          case 2:
            fields[2] = target_020322b0(target_0202d690(packed, 8, 4), 0U, 1U);
            fields[3] =
                target_020322b0(target_0202d690(packed, 0xC, 3), 0U, 1U);
            fields[4] =
                target_020322b0(target_0202d690(packed, 0xF, 3), 0U, 1U);
            fields[5] =
                target_020322b0(target_0202d690(packed, 0x12, 4), 0U, 0xEU);
            fields[6] = (s32)(s16)target_0202d6f8(packed, 0x16, 0xA);
            fields[7] = (u32)(s16)target_0202d6f8(packed, 0x20, 0xA);
            fields[8] = (u32)(s16)target_0202d6f8(packed, 0x2A, 0xA);
            fields[9] = (s32)(s16)target_0202d6f8(packed, 0x34, 0xA);
            break;
          case 3:
            fields[2] =
                target_020322b0(target_0202d690(packed, 8, 4), 0U, 0xEU);
            break;
          case 4:
            fields[2] = target_020322b0(target_0202d690(packed, 8, 4), 0U, 3U);
            fields[3] =
                target_020322b0(target_0202d690(packed, 0xC, 3), 0U, 1U);
            fields[4] = (u32)(s16)target_0202d6f8(packed, 0xF, 0xA);
            fields[5] = (u32)(s16)target_0202d6f8(packed, 0x19, 0xA);
            fields[6] = (s32)(s16)target_0202d6f8(packed, 0x23, 0xA);
            fields[7] = (u32)(s16)target_0202d6f8(packed, 0x2D, 0xA);
            fields[8] =
                target_020322b0(target_0202d690(packed, 0x37, 3), 0U, 4U);
            break;
          case 5:
            fields[2] =
                target_020322b0(target_0202d690(packed, 8, 4), 0U, 0xEU);
            fields[3] = (u32)(s16)target_0202d6f8(packed, 0xC, 0xA);
            fields[4] = (u32)(s16)target_0202d6f8(packed, 0x16, 0xA);
            fields[5] =
                target_020322b0(target_0202d690(packed, 0x20, 0xA), 0U, 4U);
            break;
          }
          break;
        case 2:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 1U);
          break;
        case 4:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 1U);
          fields[2] = target_020322b0(target_0202d690(packed, 0xC, 8), 0U, 3U);
          fields[3] = target_020322b0(target_0202d690(packed, 0x14, 8), 0U, 2U);
          fields[4] = target_020322b0(target_0202d690(packed, 0x1C, 8), 0U, 4U);
          break;
        case 5:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 7U);
          fields[2] = target_020322b0(target_0202d690(packed, 0xC, 8), 0U, 7U);
          break;
        case 6:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 8), 0U, 3U);
          break;
        case 7:
          fields[1] = target_020322b0(target_0202d690(packed, 4, 3), 0U, 1U);
          fields[2] = target_020322b0(target_0202d690(packed, 7, 3), 0U, 1U);
          fields[3] = target_020322b0(target_0202d690(packed, 0xA, 3), 0U, 1U);
          fields[4] =
              target_020322b0(target_0202d690(packed, 0xD, 4), 0U, 0xEU);
          fields[5] = (u32)(s16)target_0202d6f8(packed, 0x11, 0xA);
          fields[6] = (s32)(s16)target_0202d6f8(packed, 0x1B, 0xA);
          fields[7] = (u32)(s16)target_0202d6f8(packed, 0x25, 0xA);
          fields[8] = (u32)(s16)target_0202d6f8(packed, 0x2F, 0xA);
          break;
        }
        ++kept;
      }
    }
    int *first = (int *)(runtime + 0x2bbb8 + object * 0x6c0);
    if (!first[0] && first[1] == 1 && first[2] == 1)
      deferred[object] = 1;
  }
  for (int group = 0; group < 6; ++group)
    for (int i = 0; i < 6; ++i) {
      int *out = (int *)(runtime + 0x320c4 + group * 48 + i * 8);
      u8 *record = *(u8 **)runtime + 0xe5b9 + group * 6 + i;
      out[0] = target_0202d690(record, 0, 4);
      out[1] = target_0202d690(record, 4, 4);
    }
  for (int i = 0; i < 15; ++i) {
    u8 *state = runtime + 0x50 + i * 0x2a14;
    target_01ff90e4(state);
    *(int *)(state + 0x50) = i;
    target_01ff93bc(state, *(u8 **)runtime);
    target_01ff94c8(state, *(u8 **)runtime);
  }
  for (int i = 0; i < 15; ++i)
    order[i] = i;
  for (int i = 14; i > 0; --i) {
    int j = target_01ff8024(runtime + 0x2779c) % (i + 1);
    int tmp = order[i];
    order[i] = order[j];
    order[j] = tmp;
  }
  for (int i = 0; i < 15; ++i)
    if (!deferred[order[i]])
      target_01ffabd0(runtime, order[i]);
  for (int i = 0; i < 15; ++i)
    if (deferred[order[i]])
      target_01ffabd0(runtime, order[i]);
  for (int i = 0; i < 15; ++i) {
    u8 *state = runtime + i * 0x2a14;
    if (state[0x50] && !*(int *)(state + 0x68))
      target_01ffd420(runtime, i, 0);
  }
}