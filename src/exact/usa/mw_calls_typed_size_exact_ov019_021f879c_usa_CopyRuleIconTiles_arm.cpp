/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRuleIconTiles_021f879c ov019_021f879c_usa_CopyRuleIconTiles
#define CopyTilemapRectangle target_0200906c
#define GetTilemapCell target_0200967c
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_0220c2f6[], target_0220c2f7[], target_021a0ad0[];
extern short target_0220c2f2[], target_0220c2f4[];
int GetTilemapCell(u8 *, int, int);
void FillTileRect_02008ec0(u8 *, int, int, int, int, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}

extern "C" void CopyRuleIconTiles_021f879c(u8 *s, int i) {
  int o = i * 64;
  u8 hw = target_0220c2f6[o];
  short x = *(short *)((u8 *)target_0220c2f2 + o);
  u8 hh = target_0220c2f7[o];
  short y = *(short *)((u8 *)target_0220c2f4 + o);
  u8 *d = s + 10612;
  int l0 = x - hw;
  int r0 = x + hw;
  int t0 = y - hh;
  int b0 = y + hh;
  int left = l0 / 8;
  int top = t0 / 8;
  CopyTilemapRectangle(target_021a0ad0, left, top, (r0 + 7) / 8 - left,
                  (b0 + 7) / 8 - top, d, left, top);
}
