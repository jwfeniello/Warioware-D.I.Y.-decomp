#include "wwdiy/display.h"

void PlaySoundEffect();
void SetEntryAnimation();
extern int gTypeInfoCDisplayObject;                /* typeinfo of CDisplayObject */
extern int gTypeInfoCSprite;                /* typeinfo of CSprite */
void *__dynamic_cast();

#define NO_SOUND (-1)

/* Shows state `state` of a button (an entry of its layout record's
 * `animations`, plus `animationOffset`) and plays the record's press sound,
 * plus `soundOffset`, unless it has none. */
void ShowButtonStateAndPlaySound(SceneBase *scene, void *button, unsigned char state, int animationOffset,
                                int soundOffset) {
    short sound;
    const DisplayLayout *layout;
    DisplaySpriteControl *sprite;

    sprite = button;
    if (sprite != 0) {
        sprite = __dynamic_cast(sprite, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    layout = sprite->object.layout;
    SetEntryAnimation(sprite, state, animationOffset);
    sound = layout->pressSound;
    if (sound == NO_SOUND) {
        return;
    }
    PlaySoundEffect(scene->sounds[0], (short)(sound + soundOffset));
}
