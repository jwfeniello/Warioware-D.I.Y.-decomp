/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SeekKeyframeToEnd main_0200d3d8_usa_cache_types
#define AdvanceKeyframes target_0200cdc4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u32 AdvanceKeyframes(void *, s32);

void SeekKeyframeToEnd(void *arg0)
{
  if (((u32) (((unsigned int)((*((u8 *) (((u8 *) ((u32) arg0)) + 0x8))) << 0x1fu)) >> 0x1fu)) != ((u32) 0))
  {
    AdvanceKeyframes((void *) ((u32) arg0), *((u32 *) ((u32) arg0)));
    return;
  }
  AdvanceKeyframes((void *) ((u32) arg0), ((*((u16 *) ((*((u32 *) (((u32) arg0) + 0x20))) + (((*((u32 *) (((u32) arg0) + 0x24))) - 0x1) * 0xcu)))) << 0xcu) - (*((u32 *) ((u32) arg0))));
  return;
}
