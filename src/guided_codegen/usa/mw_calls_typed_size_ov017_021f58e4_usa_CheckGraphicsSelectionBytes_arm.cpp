/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckGraphicsSelectionBytes ov017_021f58e4_usa_CheckGraphicsSelectionBytes
/* NAMES END */

typedef unsigned char u8;
extern "C" int target_021a2c88;
extern "C" int CheckGraphicsSelectionBytes(u8 *editor) {
  u8 *row = editor + target_021a2c88 * 256 + *(int *)(editor + 0x1dd40) * 128;
  u8 *p = *(u8 **)(row + 0x1ce44);
  unsigned n = *(unsigned *)(row + 0x1ce48);
  for (unsigned i = 0; i < n; ++i, ++p) {
    if (!*p)
      return 0;
  }
  return 1;
}
