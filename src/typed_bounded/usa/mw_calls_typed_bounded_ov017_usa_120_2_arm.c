/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGraphicsEditTargetData ov017_021f5ec8_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditFrame target_021a2c88
#define GetOffset100 target_02031490
#define GetObjectFrameTiles_02031498 target_02031498
#define GetRecordSlotData target_02032274
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern int GetOffset100();
extern int GetObjectFrameTiles_02031498();
extern int GetRecordSlotData();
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
      result = GetOffset100((void *)gSaveManagerHigh.game);
      break;
    case GRAPHICS_EDIT_OBJECT:
    case GRAPHICS_EDIT_OBJECT_PART:
      result = GetObjectFrameTiles_02031498(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation, frame);
      break;
    case GRAPHICS_EDIT_RECORD_SLOT:
    case GRAPHICS_EDIT_RECORD_SLOT_PART:
      result = GetRecordSlotData(gSaveManagerHigh.game, gGraphicsEditFrame);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
