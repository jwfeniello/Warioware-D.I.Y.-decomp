/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WrapValueToRange ov017_021e98b0_usa_typed
/* NAMES END */
typedef unsigned int u32;

/* Brings *value into low..high by adding or subtracting the range length
 * (high - low + 1) until it fits. */
void  WrapValueToRange(int *value, int low, int high)
{
  int length;

  length = high - low + 1;
  while ( *value > high )
    *value -= length;
  while ( *value < low )
    *value += length;
}
