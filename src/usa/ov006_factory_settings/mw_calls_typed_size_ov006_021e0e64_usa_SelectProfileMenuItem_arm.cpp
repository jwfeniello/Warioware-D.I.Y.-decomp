/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFactoryMenuItem ov006_021e0e64_usa_SelectProfileMenuItem
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetMessageWindowText target_02043ae4
#define MoveDisplayObjectToObject target_0200f144
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
void SetEntryAnimation(FactorySprite *, int, int), SetMessageWindowText(void *, int),
    SetControlVisibility(void *, int), MoveDisplayObjectToObject(FactorySprite *, FactorySprite *, int, int);
}
/* The lock bit of a sprite's flags as a bit-field: the retail code stores
 * it with a bit-field insert, which FactorySprite.flags |= ... does not
 * produce. */
struct LockView {
  u8 before[0x20];
  u8 low : 7, locked : 1;
  u8 rest[0x170 - 0x21];
};

/* Selects a menu item (enum FactoryMenuItem): unlocks every item, then shows
 * the item's help in the message bar, moves the cursor onto it (its
 * animation is the item's index) and locks and highlights the item. An
 * index outside the menu hides the cursor. */
extern "C" void SelectFactoryMenuItem(FactoryScene *scene, int index) {
  for (int i = 0; i < FACTORY_MENU_ITEMS; i++) {
    FactorySprite *item = &scene->menuItems[i];
    ((LockView *)item)->locked = 0;
    SetEntryAnimation(item, 0, 0);
  }
  scene->menuItem = index;
  if (index >= 0 && index < FACTORY_MENU_ITEMS) {
    SetMessageWindowText(scene->base.messageWindow,
                    GetMessageString(gMessageBank, FACTORY_MSG_ITEM_HELP + index));
    SetControlVisibility(&scene->menuItems[FACTORY_MENU_CURSOR], 1);
    MoveDisplayObjectToObject(&scene->menuItems[FACTORY_MENU_CURSOR], &scene->menuItems[scene->menuItem], 8,
                    4);
    ShowButtonStateAndPlaySound(scene, &scene->menuItems[FACTORY_MENU_CURSOR], 0, scene->menuItem, 0);
    ((LockView *)scene->menuItems)[scene->menuItem].locked = 1;
    SetEntryAnimation(&scene->menuItems[scene->menuItem], 0, 1);
  } else
    SetControlVisibility(&scene->menuItems[FACTORY_MENU_CURSOR], 0);
}
