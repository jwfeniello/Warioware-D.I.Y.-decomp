/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadFrameResizeScreen ov017_021fe324_usa_ghidra_stack_proto
#define ClearTopScreenTilemap target_02038c68_a1
#define gBgLayers target_021a0ad0
#define LoadTwoResources target_0200136c_a1
#define FillTilemapRange target_02008e20_a2
#define LoadScreenTilemap target_02009380_a4
/* NAMES END */
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern u8 gBgLayers[];
extern u8 target_021a0b0c[];
/* The screen tilemap of the resize screen for each object size. */
extern u8 *target_02205874[];
extern u8 target_02206ca4[];
extern void LoadTwoResources(u8 *);
extern void FillTilemapRange(void *, u16);
extern void LoadScreenTilemap(void *, u8 *, int, int);
extern void ClearTopScreenTilemap(GraphicsObjectMenu *);
/* ClearTopScreenTilemap under its plain link name. Not used here: the
 * native port build turns the alias (target_..._aN) into this name and
 * drops the alias declarations, so it needs this one. */
extern void target_02038c68(GraphicsObjectMenu *);

/* Loads the screen of the frame resize screen for object size `size` (the
 * larger of the two objects, OpenFrameResizeScreen): the resources at
 * 02206ca4, the tilemap target_02205874[size] into 021a0ad0, clears
 * 021a0b0c and the top screen tilemap. */
void LoadFrameResizeScreen(GraphicsObjectMenu *menu, int size) {
  LoadTwoResources(target_02206ca4);
  LoadScreenTilemap(gBgLayers, target_02205874[size], 0, 0);
  FillTilemapRange(target_021a0b0c, 0);
  ClearTopScreenTilemap(menu);
}
