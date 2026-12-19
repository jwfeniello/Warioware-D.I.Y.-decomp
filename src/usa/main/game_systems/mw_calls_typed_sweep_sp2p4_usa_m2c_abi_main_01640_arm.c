/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowButtonStateAndPlaySound main_02037bd4_usa_m2c_abi_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
/* NAMES END */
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
