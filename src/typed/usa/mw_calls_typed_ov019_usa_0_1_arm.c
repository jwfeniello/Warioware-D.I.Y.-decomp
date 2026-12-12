/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFlagAndResetControl ov019_021e7d88_usa_typed
#define CloseControlIfOpen target_0200e4a4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern void CloseControlIfOpen();

void  ClearFlagAndResetControl(void *a1)
{
  *((u8 *)a1 + 88) &= ~0x80u;
  CloseControlIfOpen((char *)a1 + 15736);
}

