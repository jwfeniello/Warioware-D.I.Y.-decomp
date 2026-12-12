/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFlag800AndMarkDirty ov010_021df928_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021a5850[];
extern u8 gSaveManagerHigh[];

void  SetFlag800AndMarkDirty()
{
  (*(u32 *)target_021a5850) |= 0x800u;
  (*(u8 *)(gSaveManagerHigh + 0xb08)) = 1;
}

