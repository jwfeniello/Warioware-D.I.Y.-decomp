/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectMenuButtons ov017_021fe5a8_usa_RefreshObjectAnimationControls
#define gGraphicsSelectorObject target_021a2ba4
#define SetEntryAnimation target_02011960
#define CountObjectAnimations target_02031408
#define GetFreeObjectTileCount target_0203135c
#define ObjectRulesUseArt target_02030b3c
#define GetObjectFrameTileCount target_0203127c
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define IsEditLock2Or4 target_021ff77c
#define CountArtBlocks target_02031200
#define SetControlVisibility target_0200ea20
#define SetObjectAnimationControlsVisibility_021ff690 target_021ff690
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsSelectorObject; /* object shown in the animation selector */
/* The frame count of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int);
int CountObjectAnimations(u8 *, int), ObjectRulesUseArt(u8 *, int, int);
/* Returns whether the edit lock (021a2c24) is 2 or 4; the argument is not used. */
int IsEditLock2Or4(GraphicsObjectMenu *);
unsigned CountArtBlocks(u8 *, int, int), GetFreeObjectTileCount(u8 *),
    GetObjectFrameTileCount(u8 *, int);
void SetEntryAnimation(GraphicsWidget *, int, int), SetControlVisibility(GraphicsWidget *, int),
    SetObjectAnimationControlsVisibility_021ff690(GraphicsObjectMenu *);
}

#define MAX_ANIMATIONS 4
#define BUTTON_SHOWN 0   /* animations of the menu buttons */
#define BUTTON_GREYED 2

/* Turns the object screen's buttons on and off for the chosen animation of
 * the selector object. With frames: edit, copy and rename on, create off,
 * delete on only when the object has two or more animations and greyed
 * while ObjectRulesUseArt is set (probably: the microgame's rules
 * use the animation); copy is shown only
 * below four animations and outside edit locks 2 and 4 and greyed when the
 * animation's tiles do not fit; copy from another object is on (and not
 * greyed) only for the object's only animation. Without frames: create
 * and copy from another object are on, greyed when one frame does not
 * fit. Exit is always on, OK, cancel and back off. */
extern "C" void UpdateObjectMenuButtons(GraphicsObjectMenu *menu) {
  u8 **const game = &gSaveWriteRecord;
  menu->menuButtons[MENU_BUTTON_EXIT].active = 1;
  menu->menuButtons[MENU_BUTTON_OK].active = 0;
  menu->menuButtons[MENU_BUTTON_CANCEL].active = 0;
  menu->menuButtons[MENU_BUTTON_BACK].active = 0;
  if (GetObjectArtFrameCount(*game, gGraphicsSelectorObject, menu->animation)) {
    menu->menuButtons[MENU_BUTTON_EDIT].active = 1;
    menu->menuButtons[MENU_BUTTON_CREATE].active = 0;
    menu->menuButtons[MENU_BUTTON_COPY].active = 1;
    menu->menuButtons[MENU_BUTTON_DELETE].active = CountObjectAnimations(*game, gGraphicsSelectorObject) >= 2;
    menu->menuButtons[MENU_BUTTON_RENAME].active = 1;
    menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT].active = CountObjectAnimations(*game, gGraphicsSelectorObject) == 1;
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT], 0,
                      CountObjectAnimations(*game, gGraphicsSelectorObject) == 1 ? BUTTON_SHOWN : BUTTON_GREYED);
    int enabled = CountObjectAnimations(*game, gGraphicsSelectorObject) != MAX_ANIMATIONS;
    if (enabled)
      enabled = !IsEditLock2Or4(menu);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_COPY], enabled);
    {
      u8 *data = *game;
      unsigned cost = CountArtBlocks(data, gGraphicsSelectorObject, menu->animation);
      int available = cost <= GetFreeObjectTileCount(data);
      SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_COPY], 0, available ? BUTTON_SHOWN : BUTTON_GREYED);
    }
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_DELETE], 0,
                      ObjectRulesUseArt(*game, gGraphicsSelectorObject, menu->animation) ? BUTTON_GREYED
                                                                                         : BUTTON_SHOWN);
  } else {
    menu->menuButtons[MENU_BUTTON_EDIT].active = 0;
    menu->menuButtons[MENU_BUTTON_CREATE].active = 1;
    menu->menuButtons[MENU_BUTTON_COPY].active = 0;
    menu->menuButtons[MENU_BUTTON_DELETE].active = 0;
    menu->menuButtons[MENU_BUTTON_RENAME].active = 0;
    menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT].active = 1;
    {
      u8 *data = *game;
      unsigned cost = GetObjectFrameTileCount(data, gGraphicsSelectorObject);
      int available = cost <= GetFreeObjectTileCount(data);
      SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_CREATE], 0, available ? BUTTON_SHOWN : BUTTON_GREYED);
    }
    {
      u8 *data = *game;
      unsigned cost = GetObjectFrameTileCount(data, gGraphicsSelectorObject);
      int available = cost <= GetFreeObjectTileCount(data);
      SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT], 0,
                        available ? BUTTON_SHOWN : BUTTON_GREYED);
    }
  }
  SetObjectAnimationControlsVisibility_021ff690(menu);
}
