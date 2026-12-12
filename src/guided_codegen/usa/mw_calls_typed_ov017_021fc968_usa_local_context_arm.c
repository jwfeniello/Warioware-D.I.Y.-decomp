/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectTileCostSummary ov017_021fc968_usa_local_context
#define DrawNumber target_02037970
#define GetFreeObjectTileCount target_0203135c
#define CopyTilemap target_02008fe0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021a0ae4[];
extern u8 target_021cad24[];
extern unsigned short GetFreeObjectTileCount();
extern void CopyTilemap();
extern void DrawNumber();

void DrawObjectTileCostSummary(void *a1, int a2, unsigned int a3) {
  int v6;
  int v7;
  int v8;
  char *v9;

  v6 = GetFreeObjectTileCount((*(u32 *)(target_021cad24 + 0xb2c)));
  v7 = v6;
  if (a2 != 0)
    v8 = v6 - a3;
  else
    v8 = v6 + a3;
  u8 *context = target_021a0ae4;
  if (a2 != 0)
    v9 = (char *)a1 + 9772;
  else
    v9 = (char *)a1 + 9792;
  CopyTilemap(((void *)context), 3, 5, v9);
  DrawNumber(((void *)context), 9, 7, v7, 3, 15);
  DrawNumber(((void *)context), 17, 7, a3, 3, 15);
  DrawNumber(((void *)context), 25, 7, v8, 4, 15);
}
