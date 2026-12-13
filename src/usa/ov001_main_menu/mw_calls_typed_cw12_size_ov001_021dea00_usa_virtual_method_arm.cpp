/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMainMenuScene ov001_021dea00_usa_virtual_method
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned char u8;
/* The scene's control (SceneBase.control at 0x38): slot 3 updates it with
 * the frame time. */
struct MenuControl {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void update(int time);
};

/* The main menu's frame update: updates the control with the virtual
 * base's field +0x1C (probably the frame time; the virtual base is found
 * through vtable[-3]), then scrolls the sub screen's BG0 with the sign:
 * x = -(sign x + motion x - 48). */
extern "C" void UpdateMainMenuScene(MenuControl *obj) {
  u8 *self = (u8 *)obj;
  MainMenu *menu = (MainMenu *)obj;
  ((MenuControl *)(self + 56))
      ->update(*(int *)((self + (*(int **)self)[-3]) + MAIN_MENU_VIRTUAL_BASE_TIME));
  /* sign[0].x plus the x of its motion (SceneSprite.motion + 0x14). */
  int value = (short)(menu->sign[0].x + *(short *)(menu->sign[0].motion + 0x14));
  gScreens[SCREEN_SUB].bgScroll[0][0] = -(value - 48);
}
