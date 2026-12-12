/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearScriptObjectSlot main_0204ca2c_usa_ClearScriptObjectSlot
/* NAMES END */
typedef unsigned char u8;
struct SlotFlags {
  u8 a : 1, b : 1, locked : 1, child : 1, rest : 4;
};

extern "C" void ClearScriptObjectSlot(u8 *script, int slot) {
  if (slot < 0 || slot >= 5)
    return;
  if (!(*(u8 **)(script + slot * 8 + 0x128)) ||
      (*(SlotFlags *)(script + 0x12d + slot * 8)).locked)
    return;
  if ((*(SlotFlags *)(script + 0x12d + slot * 8)).child) {
    u8 *child = *(u8 **)((*(u8 **)(script + slot * 8 + 0x128)) + 8);
    if (child) {
      child[0x20] &= ~0x80;
      child[0x21] &= ~2;
    }
  }
  (*(u8 **)(script + slot * 8 + 0x128))[0x20] &= ~0x80;
  (*(u8 **)(script + slot * 8 + 0x128))[0x21] &= ~2;
  (*(u8 **)(script + slot * 8 + 0x128)) = 0;
}
