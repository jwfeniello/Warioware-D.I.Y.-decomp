#include "wwdiy/center.h"
#include "wwdiy/decls/main_system.h"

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
