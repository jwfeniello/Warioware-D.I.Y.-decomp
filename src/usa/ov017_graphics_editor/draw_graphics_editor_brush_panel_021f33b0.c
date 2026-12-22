typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern s32 IsGraphicsEditTargetPart();
extern s32 GetZoomLevelIndex();
extern u8 gMainBg1[];   /* the BG layer the panel is drawn on */
extern u8 DrawGraphicsEditorBrushPanel_021f33b0_data_02202c10[];   /* tilemap per zoom level (GetZoomLevelIndex, really the zoom index) */
extern u8 str_Menu_GTG_ov017[];
extern void SetRomDirectory();
extern void LoadScreenTilemap();

/* Draws the tilemap of the current zoom level (DrawGraphicsEditorBrushPanel_021f33b0_data_02202c10[zoom
 * index]) on the BG layer at gMainBg1 while brushPanelShown is set,
 * else clears that layer. Does nothing for a part edit (targets 3-5)
 * outside a piece edit. Probably a grid or frame that depends on the zoom;
 * UpdateCanvasZoom redraws it when a zoom change ends. */
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *editor)
{
  int zoomIndex;
  u8 *layer;
  SetRomDirectory(str_Menu_GTG_ov017);
  if (editor->subEdit == 0 && IsGraphicsEditTargetPart(editor) != 0)
    return;
  layer = gMainBg1; /* kept in a local: passing gMainBg1 again compiles differently */
  if (editor->brushPanelShown == 0) {
    FillTilemapRange(gMainBg1, 0);
    return;
  }
  zoomIndex = GetZoomLevelIndex(editor);
  LoadScreenTilemap(layer, ((int **)DrawGraphicsEditorBrushPanel_021f33b0_data_02202c10)[zoomIndex], 0, 0);
}
