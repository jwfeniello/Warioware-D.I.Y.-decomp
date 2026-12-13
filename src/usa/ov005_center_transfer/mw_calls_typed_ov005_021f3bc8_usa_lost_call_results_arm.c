/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTransferEntryTilemap ov005_021f3bc8_usa_lost_call_results
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define CopyTilemapRectangle target_0200906c
#define DrawTransferRecordDates target_021f031c
#define ProcessTransferEntry target_021f0d7c
#define SetTransferWidgetPriorities target_021f3acc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gScreens[];
extern u8 gMainBg1[];
extern u8 target_021a2b90[];
extern void CopyTilemapRectangle();
extern void DrawTransferRecordDates();
extern unsigned int ProcessTransferEntry();
extern void SetTransferWidgetPriorities();

void  ProcessTransferEntryTilemap(void *a1)
{
  int v2; 
  int v3; 
  unsigned int v4; 

  (*(u32 *)(gScreens + 0x6c)) = 0;
  (*(u32 *)(gScreens + 0x68)) = 1;
  (*(u32 *)(gScreens + 0x64)) = 2;
  (*(u32 *)(gScreens + 0x70)) = 3;
  SetTransferWidgetPriorities(a1, 1);
  (*(u32 *)(gScreens + 0xc8)) = 0;
  CopyTilemapRectangle(((void *)gMainBg1), 2, 8, 0x1Cu, 0xEu, (char *)a1 + 166592, 0, 0);
  v2 = (*(u32 *)target_021a2b90);
  v3 = *(u32 *)((*(u32 *)target_021a2b90) + 3988);
  v4 = ProcessTransferEntry((int)a1, v3);
  DrawTransferRecordDates(a1, v4, (int *)(v2 + 6300 + 221 * v3), 0);
}
