/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearAndInitTrackData main_02031ebc_usa_ast
#define InitTrackEntries target_0202e688
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

void InitTrackEntries(void *);
void MemFill32(s32, void *, u32);

void ClearAndInitTrackData(void *arg0)
{
  s32 var_r7;
  void *new_var;
  MemFill32(0, arg0, 0x2000U);
  var_r7 = 0;
  new_var = arg0 + 0x100;
  do
  {
    InitTrackEntries((void *) ((var_r7 * 0x114) + ((s32) (new_var + 7))));
    var_r7 += 1;
  }
  while (var_r7 < 0x18);
  *((s8 *) (((u8 *) arg0) + 0x100)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x101)) = 6;
  *((s8 *) (((u8 *) arg0) + 0x102)) = 0x18;
  *((s8 *) (((u8 *) arg0) + 0x106)) = 0x18;
}

