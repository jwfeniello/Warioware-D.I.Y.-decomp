/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundSlotParameter ov018_021f4ca0_usa_SetSoundSlotParameter
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_021a2c1c;
extern "C" void SetSoundSlotParameter(void *, u8 slot,
                                                         u8 value) {
  for (int row = 0; row < target_021a2c1c[6]; ++row) {
    *(u8 *)(slot + (row * 0x114 + ((unsigned)target_021a2c1c + 0x107))) = value;
  }
}
