/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeCenterSprites ov005_021e3e18_usa_ClearSceneSlots
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/center.h"
extern void FreeHeapLocked(void *);

/* Frees the cell and animation files of the six sprite sets. */
void FreeCenterSprites(CenterScene *arg) {
  int i;
  CenterScene *scene = arg;
  for (i = 0; i < 6; i++) {
    if (scene->spriteSets[i].cellFile) {
      FreeHeapLocked(scene->spriteSets[i].cellFile);
      scene->spriteSets[i].cellFile = 0;
    }
    if (scene->spriteSets[i].animationFile) {
      FreeHeapLocked(scene->spriteSets[i].animationFile);
      scene->spriteSets[i].animationFile = 0;
    }
  }
}
