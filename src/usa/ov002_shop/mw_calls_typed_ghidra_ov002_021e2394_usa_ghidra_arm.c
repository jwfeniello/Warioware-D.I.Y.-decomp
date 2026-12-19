/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectDialogOption ov002_021e2394_usa_ghidra
#define MoveDisplayObjectToObject target_0200f144
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

typedef int bool;
typedef unsigned char undefined;
extern void MoveDisplayObjectToObject();
extern void PlayEntrySoundEffect_021e66b0();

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
  PlayEntrySoundEffect_021e66b0((int)scene,option,0);
  return;
}
