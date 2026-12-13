/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTouchStateField10 main_0209ad28_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u8 target_021d6670[];

int  GetTouchStateField10()
{
  return (unsigned short)(*(u16 *)(target_021d6670 + 0x10));
}

