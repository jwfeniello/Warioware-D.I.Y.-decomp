/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMicrogameObjectState itcm_01ff90e4_usa_ResetMicrogameObjectState
#define ResetMicrogameObjectState_data_020b7d08 target_020b7d08
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long Mask;
struct RuleState {
  int value;
};
extern "C" const RuleState ResetMicrogameObjectState_data_020b7d08;

/* Parts of the reset below; kept from an earlier form of the draft. */
inline void clearMaskRow(Mask &row) { row = 0; }

/* The 64 rows of one frame's contact mask. */
inline void zeroFrame(u8 *start) {
  for (int row = 0; row < 64; ++row)
    *(Mask *)(start + row * 8 + 0xf0) = 0;
}

/* The masks of the four frames of an art, and the one of all four together. */
inline void zeroAnimation(u8 *start) {
  for (int frame = 0; frame < 5; ++frame)
    zeroFrame(start + frame * 512);
}

/* The empty margins around an art. */
inline void resetBounds(u8 *object, int a) {
  int *extents = (int *)(object + a * 4);
  extents[0xb0 / 4] = 0;
  extents[0xc0 / 4] = 0;
  extents[0xd0 / 4] = 0;
  extents[0xe0 / 4] = 0;
}

/* Draft, not matching yet. Puts an object of a running microgame in its state
 * before the rules are read (MicrogameObject in wwdiy/microgame.h): parked off
 * the screen, not moving, first art, no contacts, and every contact mask and
 * rule state empty. */
extern "C" void ResetMicrogameObjectState(u8 *object) {
  *(u8 *)(object + 0) = 0;
  *(u8 *)(object + 1) = 0;
  *(u8 *)(object + 2) = 0;
  *(u8 *)(object + 3) = 0;
  *(u8 *)(object + 4) = 0;
  *(u8 *)(object + 5) = 0;
  *(u8 *)(object + 6) = 0;
  *(int *)(object + 8) = 0x10000000;
  *(int *)(object + 0xC) = 0x10000000;
  *(int *)(object + 0x10) = -0x200000;
  *(int *)(object + 0x14) = -0x200000;
  *(int *)(object + 0x18) = 0;
  *(int *)(object + 0x1C) = 2;
  *(int *)(object + 0x48) = 0;
  *(int *)(object + 0x4C) = 0;
  *(int *)(object + 0x20) = 0;
  *(int *)(object + 0x24) = 0;
  *(int *)(object + 0x28) = 0;
  *(int *)(object + 0x2C) = 0;
  *(int *)(object + 0x30) = 0;
  *(int *)(object + 0x34) = 0;
  *(int *)(object + 0x38) = 0;
  *(int *)(object + 0x3C) = 0;
  *(int *)(object + 0x40) = 0;
  *(short *)(object + 0x44) = 0;
  *(int *)(object + 0x50) = 0;
  *(int *)(object + 0x54) = 0;
  *(int *)(object + 0x58) = 1;
  *(int *)(object + 0x5C) = 2;
  *(int *)(object + 0x60) = 0;
  *(int *)(object + 0x64) = 0;
  u8 *frameBase;
  int rule;
  int i;
  int *extents;
  int a;
  for (a = 0; a < 4; ++a) {
    u8 *animation = object + a * 2560;
    extents = (int *)(object + a * 4);
    extents[0xb0 / 4] = 0;
    extents[0xc0 / 4] = 0;
    extents[0xd0 / 4] = 0;
    extents[0xe0 / 4] = 0;
    for (int frame = 0; frame < 5; ++frame) {
      frameBase = animation + frame * 512;
      for (int y = 0; y < 64; ++y) {
        *(Mask *)(frameBase + y * 8 + 0xf0) = 0;
      }
    }
  }
  RuleState initial = ResetMicrogameObjectState_data_020b7d08;
  *(short *)(object + 0x28f0) = 0;
  for (rule = 0; rule < 6; ++rule) {
    for (i = 0; i < 6; ++i) {
      *(RuleState *)(object + rule * 24 + i * 4 + 0x28f4) = initial;
      object[rule * 6 + i + 0x68] = 0;
      object[rule * 6 + i + 0x8c] = 0;
    }
    for (i = 0; i < 6; ++i)
      *(RuleState *)(object + rule * 24 + i * 4 + 0x2984) = initial;
  }
}