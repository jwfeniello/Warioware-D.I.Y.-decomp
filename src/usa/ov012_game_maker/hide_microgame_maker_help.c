typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gNoCallback;
void PlayMotionWithCallback();

/* Clears the item icon's animation callback and sets the base's
 * unknown24C5 (ShowMicrogameMakerHelp sets a callback and
 * clears it). */
void HideMicrogameMakerHelp(MicrogameMaker *scene) {
    PlayMotionWithCallback(&scene->icon, 0, gNoCallback);
    scene->base.unknown24C5 = 1;
}
