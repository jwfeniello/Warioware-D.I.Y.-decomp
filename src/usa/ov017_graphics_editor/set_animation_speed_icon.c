typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

extern int GetObjectArtRate();
extern u32 gGraphicsEditObject; /* object being edited */
extern u32 gGraphicsEditAnimation; /* animation being edited */
extern GraphicsAppState gSaveManagerHigh;
extern u8 target_021ff900[]; /* u32 per speed setting; the frame time is 0xF000000 / entry */

/* Shows the speed setting of the edited animation (GetObjectArtRate)
 * on speedWidgets[6] (animation 0 for speeds 0-1, 1 for 2, 2 for 3-4) and
 * sets the frame time of that sprite from the speed table. */
void  SetAnimationSpeedIcon(GraphicsEditor *editor)
{
  int speed;

  speed = GetObjectArtRate(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation);
  switch ( speed )
  {
    case 0:
    case 1:
      SetEntryAnimation(&editor->speedWidgets[6], 0, 0);
      break;
    case 2:
      SetEntryAnimation(&editor->speedWidgets[6], 0, 1);
      break;
    case 3:
    case 4:
      SetEntryAnimation(&editor->speedWidgets[6], 0, 2);
      break;
    default:
      break;
  }
  editor->speedWidgets[6].imageFrameTime = _s32_div_f(0xF000000, ((u32 *)target_021ff900)[speed]);
}
