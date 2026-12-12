/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleIconSlotsTilemap ov019_021f7dc0_usa_typed_bounded
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define FillTilemapSequence target_02009770
#define DrawRuleIconTiles_021f8574 target_021f8574
#define CopyRuleIconTiles_021f8630 target_021f8630
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020c94f4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern void FillTilemapRange();
extern void LoadTileResourceAt();
extern void FillTilemapSequence();
extern void DrawRuleIconTiles_021f8574();
extern void CopyRuleIconTiles_021f8630();

void  DrawRuleIconSlotsTilemap(void *a1, int a2, int *a3)
{
  int i; 

  LoadTileResourceAt(((void *)target_021a0ad0), 0, (char *)a1 + 10572);
  FillTilemapRange(((void *)target_021a0b0c), 0);
  FillTilemapSequence(((void *)target_021a0b0c), 2u, 4, 0xB001u, 0x1Cu, 0x14u);
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 1;
  for ( i = 0; i < a2; ++i )
  {
    if ( *((u8 *)a3 + i) != 0 )
      CopyRuleIconTiles_021f8630((int)a1, i);
  }
  while ( a2 < 6 )
    DrawRuleIconTiles_021f8574((int)a1, a2++);
}

