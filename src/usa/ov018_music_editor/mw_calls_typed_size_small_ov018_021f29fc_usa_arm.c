/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorTabAndMoveCursor ov018_021f29fc_usa_call
#define PlaySoundEffect target_02005ba4
#define MoveDisplayObjectTo target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();
extern int MoveDisplayObjectTo();

int  SelectEditorTabAndMoveCursor(int a1, int a2)
{
  int result;
  int v4;

  result = a1 + 0x20000;
  v4 = *(unsigned char *)(a2 + 188) - 6;
  if ( *(u32 *)(result + 2544) != v4 )
  {
    *(u32 *)(result + 2544) = v4;
    MoveDisplayObjectTo(a1 + 107108, *(short *)(a2 + 20), *(short *)(a2 + 22), 8, 4);
    return PlaySoundEffect(a1 + 9632, 14);
  }
  return result;
}
