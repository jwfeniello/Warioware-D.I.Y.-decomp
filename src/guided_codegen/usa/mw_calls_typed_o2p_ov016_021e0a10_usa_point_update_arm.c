/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QuitShipping ov016_021e0a10_usa_point_update
#define ResetMenuSoundState target_02005f8c_a2
#define gSaveWorkBuffer target_021a5d24
#define ShowControlWithParams target_02012198_a5
#define ClearBuffer100 target_0202d760_a1
#define ActivateButtonAndPlaySound target_02037bd4_a5
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern unsigned char target_020ca010[];  /* the menu music (ResetMenuSoundState) */
/* data_021a5d24: gSaveManager + 0x3000, the first work buffer. */
extern unsigned char gSaveWorkBuffer[];
extern SceneCallback gShipCallbacks[];
extern void ResetMenuSoundState(unsigned char *, int);
extern void ShowControlWithParams(SceneFade *, int, int, int, unsigned char);
extern void ClearBuffer100(void *);
extern void ActivateButtonAndPlaySound(ShipScreen *, ShipSprite *, unsigned char, int, int);

/* Press handler that leaves without shipping (probably the quit button,
 * navButtons[SHIP_NAV_QUIT]): shows the button pressed, clears the first
 * 0x100 bytes of the first work buffer, fades out to
 * SHIP_CB_RETURN_TO_EDITOR and fades the menu music. */
void QuitShipping(ShipScreen *ship, ShipSprite *button)
{
  ActivateButtonAndPlaySound(ship, button, 0, 1, 0);
  ClearBuffer100(gSaveWorkBuffer);
  ShowControlWithParams(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 1, 1);
  SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_RETURN_TO_EDITOR);
  ResetMenuSoundState(target_020ca010, 16);
  return;
}
