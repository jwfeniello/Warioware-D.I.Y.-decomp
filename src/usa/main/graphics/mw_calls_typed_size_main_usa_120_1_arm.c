/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationTotalDuration main_0200ac00_usa_typed
#define FillTileGrid_02009718 main_02009718_usa_typed
#define FillTileGrid main_020095d4_usa_typed
#define GetArrayElement16 target_02088374
#define UpdateNodeIfChanged target_02089b1c
#define SetTilemapCellPalette target_0200952c
#define AddTilemapCellPalette target_020096dc
/* NAMES END */
typedef unsigned int u32;

extern int GetArrayElement16();
extern int UpdateNodeIfChanged();
extern void SetTilemapCellPalette();
extern void AddTilemapCellPalette();

void  SetAnimationTotalDuration(void *a1)
{
  unsigned short *v2; 
  int v3; 
  unsigned int i; 
  int v5; 

  v2 = (unsigned short *)GetArrayElement16(*((void **)a1 + 7), *((unsigned short *)a1 + 60));
  v3 = 0;
  for ( i = 0; i < *v2; ++i )
  {
    v5 = *(unsigned short *)(*((u32 *)v2 + 3) + 8 * i + 4);
    v3 += v5;
  }
  if ( *((u32 *)a1 + 7) != 0 )
    UpdateNodeIfChanged((int)a1 + 32, v3 << 12);
}

void  FillTileGrid_02009718(void *a1, int a2)
{
  unsigned int i; 
  unsigned int j; 

  for ( i = 0; i < *((unsigned short *)a1 + 6); ++i )
  {
    for ( j = 0; j < *((unsigned short *)a1 + 5); ++j )
      AddTilemapCellPalette(a1, j, i, a2);
  }
}

void  FillTileGrid(void *a1, int a2)
{
  unsigned int i; 
  unsigned int j; 

  for ( i = 0; i < *((unsigned short *)a1 + 6); ++i )
  {
    for ( j = 0; j < *((unsigned short *)a1 + 5); ++j )
      SetTilemapCellPalette(a1, j, i, a2);
  }
}

