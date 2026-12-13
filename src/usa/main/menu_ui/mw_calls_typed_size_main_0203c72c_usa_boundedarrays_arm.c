/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyboardPageTabs main_0203c72c_usa_boundedarrays
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* Keyboard offsets (Keyboard in wwdiy/menu_ui.h). */
#define KEYBOARD_PAGE_TABS 0x6450      /* pageTabs[3], 0x170 bytes each */
#define KEYBOARD_LAYOUT 0xB4D0
#define KEYBOARD_PAGE 0xB4D4
#define SPRITE_SIZE 0x170
#define SPRITE_IMAGE 0xC8
#define ANIM_PAGE_TAB 0xA              /* KEYBOARD_ANIM_PAGE_TAB */

M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();

/* Shows the page tabs in KEYBOARD_LAYOUT_FULL (0) only, and gives tab i
 * animation 10 + 2i, the current page's tab 11 + 2i (selected).
 *
 * The keyboard is addressed by byte offsets and the tab addresses are
 * computed as integers, as generated; written with the Keyboard type
 * (keyboard->pageTabs[i].image) the compiler shares the address
 * computations and allocates registers differently. */
void UpdateKeyboardPageTabs(void *keyboard) {
    struct Tabs { u8 before[KEYBOARD_PAGE_TABS]; u8 items[3][SPRITE_SIZE]; };
    s32 page;
    s32 visible;
    s32 tab;
    s32 tab2;

    tab = 0;
    do {
        if (M2C_FIELD(keyboard, s32 *, KEYBOARD_LAYOUT) == 0) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility((tab * SPRITE_SIZE) + (keyboard + KEYBOARD_PAGE_TABS), visible);
        tab += 1;
    } while (tab < 3);
    tab2 = 0;
    do {
        SetSpriteAnimationIndex((s32)(((struct Tabs *)keyboard)->items[tab2]) + SPRITE_IMAGE,
                                (s16) ((tab2 * 2) + ANIM_PAGE_TAB));
        tab2 += 1;
    } while (tab2 < 3);
    page = M2C_FIELD(keyboard, s32 *, KEYBOARD_PAGE);
    SetSpriteAnimationIndex((page * SPRITE_SIZE) + (s32) (keyboard + KEYBOARD_PAGE_TABS) + SPRITE_IMAGE,
                            (s16) ((page * 2) + ANIM_PAGE_TAB + 1));
}
