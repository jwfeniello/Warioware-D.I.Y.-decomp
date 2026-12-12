/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AlignChannelBuffers main_0201d690_usa_buffer_layout
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;

void AlignChannelBuffers(undefined *arg0)

{
  *(uint *)(arg0 + 0xe0) = (uint)(arg0 + 0x1f) & 0xffffffe0;
  u8 * p=(u8 *)(arg0 + 0xe4);
  *(uint *)(arg0 + 0x124) = (u32)(p + 31) & 0xffffffe0;
  return;
}
