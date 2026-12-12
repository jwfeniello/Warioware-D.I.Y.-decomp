/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameObjectNames main_02030260_usa_typed
#define GetObjectNameString main_02031018_usa_typed
#define IsSpritePixelHit main_02032d90_usa_typed
#define IsObjectSlotUsed target_02030964
#define IsSpritePixelOpaque target_02032e90
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int IsObjectSlotUsed();
extern int IsSpritePixelOpaque();

int  CopyMicrogameObjectNames(int a1, int a2)
{
  int i; 
  char v4; 
  int v5; 

  if ( a2 == 0 )
    return 0;
  for ( i = 0; i < 15; ++i )
  {
    v4 = *(u8 *)(a2 + i + 58870);
    v5 = a1 + i + 57344;
    *(u8 *)(v5 + 1526) = v4;
  }
  return 1;
}

int  GetObjectNameString(int a1, int a2, int a3)
{
  if ( IsObjectSlotUsed(a1, a2) == 0 )
    return 0;
  *(u8 *)(a1 + 136 * a2 + 28 * a3 + 45361) = 0;
  return a1 + 45343 + 136 * a2 + 28 * a3;
}

int  IsSpritePixelHit(void *a1, int a2, int a3)
{
  int v4; 
  int v5; 
  int v6; 

  if ( *((u32 *)a1 + 50) == 0 )
    return 0;
  if ( *((u8 *)a1 + 204) == 0 )
    return 0;
  v4 = 16 * (*((u32 *)a1 + 69) + 1);
  v5 = (short)(a2 + v4 / 2);
  v6 = (short)(a3 + v4 / 2);
  if ( v5 < 0 )
    return 0;
  if ( v5 >= v4 )
    return 0;
  if ( v6 < 0 )
    return 0;
  if ( v6 >= v4 )
    return 0;
  if ( *((u32 *)a1 + 55) == 1 )
    return 1;
  return IsSpritePixelOpaque(a1, v5, v6);
}

