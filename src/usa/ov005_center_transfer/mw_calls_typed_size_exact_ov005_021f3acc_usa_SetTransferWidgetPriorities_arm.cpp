/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStoreSpritePriorities ov005_021f3acc_usa_SetTransferWidgetPriorities
/* NAMES END */
#include "wwdiy/center.h"
/* MenuSprite, its OAM attributes as bit fields. */
struct Sprite {
    u8 pad[0x164];
    unsigned short tile : 10, priority : 2, palette : 4;
    u8 end[10];
};
/* The scene with the arrays of the store seen as Sprite. */
struct Screen {
    u8 pad0[0x11bcc];
    Sprite storeSprites[24];
    u8 pad1[0x13f24 - 0x11bcc - 24 * 0x170];
    Sprite storeDigits[2][2];
    u8 pad2[0x27ec0 - 0x13f24 - 4 * 0x170];
    Sprite selectionMarks[3];
};

/* Sets the BG priority of one sprite. */
static inline void setSpritePriority(Sprite *sprite, unsigned short value) {
    sprite->priority = value;
}

/* The BG priority the store's controls are drawn at: the theme flags and
 * their digits, "Details", the red frame and the sort and scroll controls.
 * 1 puts them behind the window with the theme's details. */
extern "C" void SetStoreSpritePriorities(Screen *scene, unsigned short priority) {
    for (int i = 0; i < 2; ++i)
        setSpritePriority(&scene->storeSprites[i + CENTER_STORE_THEME_NEXT], priority);
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            setSpritePriority(&scene->storeDigits[i][j], priority);
    setSpritePriority(&scene->storeSprites[CENTER_STORE_DETAILS], priority);
    setSpritePriority(&scene->selectionMarks[2], priority);
    for (int i = CENTER_STORE_SCROLL_TRACK; i <= CENTER_STORE_THUMB_BOTTOM; ++i)
        setSpritePriority(&scene->storeSprites[i], priority);
}
