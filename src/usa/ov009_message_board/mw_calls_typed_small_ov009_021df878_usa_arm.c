/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatScrollUp ov009_021df878_usa_call
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();

u32 * RepeatScrollUp(u32 *result)
{
  int v1;
  int v2;

  v1 = result[17565] - 1;
  result[17565] = v1;
  if ( v1 < 0 )
  {
    v2 = result[17562];
    result[17562] = v2 - 19;
    result[17563] = result[17561];
    if ( (int)result[17562] < 0 )
      result[17562] = 0;
    result[17564] = 8;
    result[17565] = 8;
    if ( v2 != result[17562] )
      return (u32 *)PlaySoundEffect(result + 72, 5);
  }
  return result;
}
