/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCreationCase main_02041238_usa_call
#define DrawGameCase target_02040f98
#define DrawRecordCase target_02041068
#define DrawComicCase target_020411f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DrawGameCase();
extern int DrawRecordCase();
extern int DrawComicCase();

int  DrawCreationCase(int result, int a2, u8 *a3, int a4, char a5)
{
  switch ( a2 )
  {
    case 0:
      return DrawGameCase(result, a3, a4, a5);
    case 1:
      return DrawRecordCase(result, a3, a4);
    case 2:
      return DrawComicCase(result, a3, a4);
    default:
      return result;
  }
}
