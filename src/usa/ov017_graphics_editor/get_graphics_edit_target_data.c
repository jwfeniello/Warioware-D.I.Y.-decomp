typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern int GetGameBackground();
extern int GetObjectFrameTiles_02031498();
extern int GetComicPanel();
extern u32 gGraphicsEditObject; /* object being edited */
extern u32 gGraphicsEditFrame; /* frame being edited */
extern u32 gGraphicsEditAnimation; /* animation being edited */
extern GraphicsAppState gSaveManagerHigh;

/* Returns the packed tile data that edit target `target` works on: the
 * microgame background (0, 3), frame `frame` of the edited object
 * animation (1, 4) or the record slot gGraphicsEditFrame (2, 5); 0 for any
 * other target. The first argument (the editor) is not used. */
int  GetGraphicsEditTargetData(unsigned int editor, unsigned int target, int frame)
{
  int result;

  switch ( target )
  {
    case GRAPHICS_EDIT_BACKGROUND:
    case GRAPHICS_EDIT_BACKGROUND_PART:
      result = GetGameBackground((void *)gSaveManagerHigh.game);
      break;
    case GRAPHICS_EDIT_OBJECT:
    case GRAPHICS_EDIT_OBJECT_PART:
      result = GetObjectFrameTiles_02031498(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation, frame);
      break;
    case GRAPHICS_EDIT_COMIC_PANEL:
    case GRAPHICS_EDIT_COMIC_PANEL_PART:
      result = GetComicPanel(gSaveManagerHigh.game, gGraphicsEditFrame);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
