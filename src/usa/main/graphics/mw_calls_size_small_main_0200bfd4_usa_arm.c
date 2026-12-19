/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTaggedTextOptionallyCentered main_0200bfd4_usa_call
#define DrawCenteredTaggedText target_0200bea0
#define DrawOrientedTaggedText target_0200bf04
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DrawCenteredTaggedText();
extern int DrawOrientedTaggedText();

int  DrawTaggedTextOptionallyCentered(int a1, int a2, int a3, int a4, int a5, int a6, int a7, char a8)
{
  if ( a8 != 0 )
    return DrawCenteredTaggedText(a1, a2, a3, a4, a5, a6, a7);
  DrawOrientedTaggedText(a1, a2, a3, a4, a5, a6, a7);
  return a2;
}
