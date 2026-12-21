#include "wwdiy/center.h"
/* Small helpers of LoadCenterScreen. */

void SetSpriteAnimationIndex(void *image, int animation);

/* The picture of the keyboard's OK button. */
void SetKeyboardOkAnimation(Keyboard *keyboard, short animation) {
    keyboard->okAnimation = animation;
    SetSpriteAnimationIndex(keyboard->okButton.image, (int)keyboard->okAnimation);
}

/* The picture of its cancel button. */
void SetKeyboardCancelAnimation(Keyboard *keyboard, short animation) {
    keyboard->cancelAnimation = animation;
    SetSpriteAnimationIndex(keyboard->cancelButton.image, (int)keyboard->cancelAnimation);
}

/* The characters of a std::string: a short one lies in the object itself
 * (bit 0 of the first word clear), a longer one on the heap. */
void *GetStringText(int *string) {
    if (((unsigned int)(string[0] << 0x1F) >> 0x1F) == 0) {
        return ((char *)string) + 1;
    }
    return *(void **)&string[2];
}
