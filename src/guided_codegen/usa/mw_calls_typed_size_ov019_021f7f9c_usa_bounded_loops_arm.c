/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleActionIconSlotsTilemap ov019_021f7f9c_usa_bounded_loops
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define FillTilemapSequence target_02009770
#define DrawRuleIconTiles_021f86e0 target_021f86e0
#define CopyRuleIconTiles_021f879c target_021f879c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int LoadTwoResources();
extern u8 target_020c94f4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern u8 target_0220f170[];
extern u8 target_0220f424[];
extern u8 target_0220f434[];
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void FillTilemapSequence();
extern void DrawRuleIconTiles_021f86e0();
extern void CopyRuleIconTiles_021f879c();

void  DrawRuleActionIconSlotsTilemap(void *a1, int a2, int *a3)
{
  int i; 
  int j; 
  int v8; 

  LoadTwoResources((int)(target_0220f170));
  if ( a2 == 4 )
    LoadScreenTilemap(((void *)target_021a0ad0), (target_0220f424), 0, 0);
  else
    LoadScreenTilemap(((void *)target_021a0ad0), (target_0220f434), 0, 0);
  FillTilemapRange(((void *)target_021a0b0c), 0);
  FillTilemapSequence(((void *)target_021a0b0c), 2u, 4, 0xB001u, 0x1Cu, 0x14u);
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 1;
  for ( i = 0; i < a2; ++i )
  {
    if ( *((u8 *)a3 + i) != 0 )
      CopyRuleIconTiles_021f879c((int)a1, i);
  }
  for(j=a2;j<(a2==4 ? 4 : 3);++j){
    DrawRuleIconTiles_021f86e0((int)a1, j);
  }
}
