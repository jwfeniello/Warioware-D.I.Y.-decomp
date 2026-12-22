#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern unsigned char gSound[];  /* the menu music (StopMusic) */
/* data_021a5d24: gSaveManager + 0x3000, the first work buffer. */
extern SceneCallback gShipCallbacks[];

/* Press handler that leaves without shipping (probably the quit button,
 * navButtons[SHIP_NAV_QUIT]): shows the button pressed, clears the first
 * 0x100 bytes of the first work buffer, fades out to
 * SHIP_CB_RETURN_TO_EDITOR and fades the menu music. */
void QuitShipping(ShipScreen *ship, ShipSprite *button)
{
  ShowButtonStateAndPlaySound(ship, button, 0, 1, 0);
  ClearCreationHeader(gSaveWorkBuffer);
  StartDisplayFade(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 1, 1);
  SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_RETURN_TO_EDITOR);
  StopMusic(gSound, 16);
  return;
}
