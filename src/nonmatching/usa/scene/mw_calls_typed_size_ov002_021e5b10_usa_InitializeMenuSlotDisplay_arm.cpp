/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeMenuSlotDisplay ov002_021e5b10_usa_InitializeMenuSlotDisplay
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadMenuScreenBackgrounds target_021e69a8
#define LoadMenuPanelTiles target_021e7200
/* NAMES END */
typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern int target_020c94f4[], target_020c0b64, target_021a2bdc, target_021a2be0;
extern Pair target_021ef7c0[];
void SetControlPositionAndRefresh(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    LoadMenuScreenBackgrounds(u8 *, int, int, int), LoadMenuPanelTiles(u8 *, int, int);
}

extern "C" void InitializeMenuSlotDisplay(u8 *scene) {
  target_020c94f4[131] = 255;
  target_020c94f4[133] = 256;
  target_020c94f4[122] = 0;
  target_020c94f4[143] = 0;
  SetControlPositionAndRefresh(scene + 0x18060, 255);
  MoveWidgetToAbsolutePositionAlt(scene + 0x18060, 1, 0, 8, 4);
  {
    Pair p = target_021ef7c0[70];
    p.v[1] -= 112;
    *(Pair *)(scene + 0x180bc) = p;
  }
  {
    Pair p = target_021ef7c0[69];
    p.v[1] -= 112;
    *(Pair *)(scene + 0x18114) = p;
  }
  LoadMenuScreenBackgrounds(scene, *(int *)(scene + 0x2dc44), target_020c0b64 != 1, 0);
  LoadMenuPanelTiles(scene, target_021a2bdc, target_021a2be0);
}