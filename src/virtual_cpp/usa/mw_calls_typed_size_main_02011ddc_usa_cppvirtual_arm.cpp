/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddRadioButtonArray main_02011ddc_usa_cppvirtual
#define SetSpriteAnimParams target_020118bc
#define AddRadioButton target_02011c68
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void SetSpriteAnimParams(...);
extern "C" void AddRadioButton(...);

/* Sets up `count` buttons of an array and adds them to a radio group:
 * each gets the cell and animation banks and OAM character number, is set
 * up from its record of `layouts` (APPLY_LAYOUT, callbacks on `receiver`),
 * and then selects itself in the group when pressed. */
extern "C" void AddRadioButtonArray(DisplayRadioGroup *group, DisplayButton *buttons,
                                                const DisplayLayout *layouts, int count, void *receiver,
                                                int cells, int animations, int charName)
{
  for (int i = 0; i < count; i++) {
    DisplayButton *button = &buttons[i];
    SetSpriteAnimParams(button, cells, animations, charName);
    DISPLAY_VIRTUAL(button)->ApplyLayout(&layouts[i], receiver);
    AddRadioButton(group, button, 1, 0, 0);
  }
}
