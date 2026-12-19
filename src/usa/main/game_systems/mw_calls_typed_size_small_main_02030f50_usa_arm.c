/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindObjectSlotIndex main_02030f50_usa_call
#define GetObjectSize main_02030fec_usa_call
#define IsObjectSlotUsed target_02030964
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int IsObjectSlotUsed();
extern int GetObjectArtFrameCount();

int  FindObjectSlotIndex(int a1, int a2)
{
  int i;

  for ( i = 0; i < 4; ++i )
  {
    if ( GetObjectArtFrameCount(a1, a2, i) != 0 )
      return i;
  }
  return -1;
}

int  GetObjectSize(int a1, unsigned int a2)
{
  if ( IsObjectSlotUsed(a1, a2) )
    return *(unsigned char *)(a1 + 136 * a2 + 45316);
  else
    return 0;
}
