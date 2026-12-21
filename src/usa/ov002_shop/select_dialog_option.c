typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

typedef int bool;
typedef unsigned char undefined;
extern void MoveDisplayObjectToObject();
extern void PlayShopButtonSound();

/* Press callback of a dialog option: unless it is the chosen one, keeps
 * its id in the marker (dialogSprites[5].id), moves the marker to it and
 * plays the sound. */
void SelectDialogOption(ShopScene *scene, MenuSprite *option)

{
  if (option->id == scene->dialogSprites[5].id) {
    return;
  }
  scene->dialogSprites[5].id = option->id;
  MoveDisplayObjectToObject(&scene->dialogSprites[5],option,8,4);
  PlayShopButtonSound((int)scene,option,0);
  return;
}
