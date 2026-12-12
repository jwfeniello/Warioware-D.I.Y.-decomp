/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsPlayIntroSkipped ov020_021e4870_usa_early_reads
#define gKeyInput target_020c975c
#define GetInputStateByte810 target_020059d8
#define gTouchInput target_020c97d8
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"

/* data_020c97d8, the touch panel state (IsTouchPanelTouched reads it). */
extern u8 gTouchInput[];
/* data_020c975c, the button state: `enabled` is checked before the
 * buttons are read. */
typedef struct ButtonState {
    u8 pad0[4];
    unsigned pressed;           /* 0x04 bit 0: A, probably newly pressed */
    u8 pad8[0x78 - 0x8];
    u8 enabled;                 /* 0x78 */
} ButtonState;
extern ButtonState gKeyInput;
extern u8 gSaveMenuEntryState[MENU_ENTRIES];
extern u8 GetInputStateByte810(u8 *touch);

#define BUTTON_A 1
/* SaveRecord.menuEntryState of a cleared entry. */
#define MENU_ENTRY_CLEARED 2

/* Whether the player skips an intro (the set intro and the two intro
 * steps call it). Skipping is allowed once the menu entry gPlayRoundRule
 * is cleared, or in the sets of saved games (PLAY_SET_SAVED_FIRST-LAST);
 * then a touch (GetInputStateByte810) or the A button skips. */
int IsPlayIntroSkipped(void)
{
  unsigned buttons;

  if (gSaveMenuEntryState[gPlayRoundRule] != MENU_ENTRY_CLEARED) {
    switch (gPlaySet) {
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
      break;
    default:
      return 0;
    }
  }
  if (GetInputStateByte810(gTouchInput) != 0) {
    return 1;
  }
  if (gKeyInput.enabled) buttons = gKeyInput.pressed; else buttons = 0;
  return (buttons & BUTTON_A) != 0;
}
