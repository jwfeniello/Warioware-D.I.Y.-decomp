/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseCompanyLabels ov004_021de6b0_usa_call
#define GetMenuSlotNotificationState ov004_021e37e4_usa_call
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
#define GetTechniqueStatus target_0202a4fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ReleaseImageBuffer();
extern int FreeHeapLocked();
extern int GetTechniqueStatus();

int  ReleaseCompanyLabels(int a1)
{
  int i;
  int j;
  int k;
  int result;

  for ( i = 0; i < 2; ++i )
    ReleaseImageBuffer(a1 + 40 * i);
  for ( j = 0; j < 40; ++j )
    ReleaseImageBuffer(a1 + 80 + 40 * j);
  for ( k = 0; k < 8; ++k )
    ReleaseImageBuffer(a1 + 1680 + 40 * k);
  ReleaseImageBuffer(a1 + 2000);
  result = *(u32 *)(a1 + 2244);
  if ( result != 0 )
  {
    FreeHeapLocked();
    *(u32 *)(a1 + 2244) = 0;
    return 0;
  }
  return result;
}

int  GetMenuSlotNotificationState(int a1)
{
  int v1;
  int v2;
  int result;

  v1 = 0;
  v2 = 0x21a2d24u;
  do
  {
    result = GetTechniqueStatus(v2, 0, v1);
    switch ( result )
    {
      case 0:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 0;
        break;
      case 1:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 1;
        break;
      case 2:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 2;
        break;
      case 3:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 3;
        break;
      default:
        break;
    }
    ++v1;
  }
  while ( v1 < 32 );
  return result;
}
