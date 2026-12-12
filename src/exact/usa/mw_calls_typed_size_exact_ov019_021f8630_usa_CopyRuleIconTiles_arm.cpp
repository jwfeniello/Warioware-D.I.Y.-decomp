/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRuleIconTiles_021f8630 ov019_021f8630_usa_CopyRuleIconTiles
#define CopyTilemapRectangle target_0200906c
/* NAMES END */
typedef unsigned char u8;
struct Icon { u8 pad0[2]; short x; short y; u8 hw; u8 hh; u8 pad[56]; };
extern "C" {
extern Icon target_0220d0f0[];
extern u8 target_021a0ad0[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}

extern "C" void CopyRuleIconTiles_021f8630(u8 *s, int i) {
  int left = (target_0220d0f0[i].x - target_0220d0f0[i].hw) / 8;
  int top = (target_0220d0f0[i].y - target_0220d0f0[i].hh) / 8;
  CopyTilemapRectangle(target_021a0ad0, left, top, (target_0220d0f0[i].x + target_0220d0f0[i].hw + 7) / 8 - left,
                  (target_0220d0f0[i].y + target_0220d0f0[i].hh + 7) / 8 - top, s + 10592, left, top);

}
