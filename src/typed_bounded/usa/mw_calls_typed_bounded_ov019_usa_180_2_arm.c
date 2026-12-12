/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEditorTimelineScale ov019_02206258_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021cad24[];
extern u8 target_022089b8[];

int  GetEditorTimelineScale()
{
  return ((u32 *)target_022089b8)[*(u8 *)((*(u32 *)(target_021cad24 + 0xb2c)) + 58885) == 1];
}

