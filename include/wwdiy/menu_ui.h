/* Shared menu code of the main binary (0x02038000-0x02048000): the sprite
 * control and widget list the menus are built of, the on-screen keyboard
 * (CKeyboard), the shelf of saved creations (CShelf), the creation case
 * view (CCase), the prompt sprite, the screen fade, and helpers for the
 * scene base's prompt window and message bar (SceneBase in wwdiy/scene.h).
 * Field notes: docs/menu_ui.md.
 *
 * Classes of this range, from the RTTI names next to their vtables:
 *
 *   9IMenuBase         the scene base (SceneBase), vtables 020c1998/020c19f8
 *   9CKeyboard         Keyboard below, vtable 020c1b7c, 0xB64C bytes
 *   6CShelf            Shelf below, vtable 020c1d70, 0x99E4 bytes
 *   N6CShelf6CMediaE   ShelfMedia below, the shelf's 0x5B items, 0x174 bytes,
 *                      vtable 020c1d28
 *   5CCase             CreationCase below, vtable 020c209c
 *   16CTutorialBalloon TutorialBalloon below (SceneBase.panel), built by
 *                      ConstructTutorialBalloon (0x02043d54), vtable 020c2164,
 *                      0x1404 bytes
 *   5CMask             MenuMask below, a CDisplayObject (not a CSprite),
 *                      vtable 020c2244; its update is
 *                      UpdateMask (0x02045e6c)
 *   10CEventProc       EventProc below, the tutorial script runner, vtable
 *                      020c2860
 *
 * Base classes by RTTI: 14CDisplayObject (020c0544, the 0xC8 widget,
 * SceneWidget/MenuWidget), 23CDisplayObjectContainer (020c0558, the 0xD8
 * widget list, SceneList/MenuList), 7CSprite (020c054c, MenuSprite).
 * SceneBase.messageWindow is a MessageWindow below (no class of its own).
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MENU_UI_FIELD checks each named field's offset
 * when a source includes this header, so a wrong pad size fails to compile.
 * To add a field: split the pad that covers its offset and add a check.
 * C and C++ compatible, plain C types only; it includes wwdiy/scene.h. */
#ifndef WWDIY_MENU_UI_H
#define WWDIY_MENU_UI_H
#include "wwdiy/scene.h"

#define MENU_UI_CAT2(a, b) a##b
#define MENU_UI_CAT(a, b) MENU_UI_CAT2(a, b)
#define MENU_UI_FIELD(type, field, offset) \
    typedef char MENU_UI_CAT(menu_ui_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MENU_UI_CHECK(condition) \
    typedef char MENU_UI_CAT(menu_ui_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Controls ------------------------------------------------------------
 * Control flags (byte 0x20 of every control): bit 3 visible
 * (SetControlVisibility), bit 7 SCENE_CONTROL_LOCKED (scene.h). */
#define MENU_CONTROL_VISIBLE 0x08
/* The same byte as bit fields, for code that tests a bit with a bit-field
 * read: `flags & MENU_CONTROL_VISIBLE` compiles to a different test. Use
 * as MENU_CONTROL_BITS(control)->visible. */
typedef struct MenuControlBits {
    unsigned char bit0 : 1;
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char visible : 1;
    unsigned char bits4 : 3;
    unsigned char locked : 1;
} MenuControlBits;
#define MENU_CONTROL_BITS(control) ((MenuControlBits *)&(control)->flags)

/* Control flags byte 0x21 (MenuSprite.flags21), bit 6: set while the
 * sprite is held, probably by the widget code on a press; the shelf clears
 * it to refuse a drag and tests it before dropping. Some code tests it as
 * a bit field (MENU_HELD_BITS(sprite)->held). */
#define MENU_CONTROL_HELD 0x40
typedef struct MenuHeldBits {
    unsigned char bits0 : 6;
    unsigned char held : 1;
    unsigned char bit7 : 1;
} MenuHeldBits;
#define MENU_HELD_BITS(control) ((MenuHeldBits *)&(control)->flags21)

/* A record of a sprite layout table: AttachSpriteWidgetToVector builds an
 * array of sprites from a table of these (MenuSprite.layout). Fields from
 * ov006's FactoryLayout (wwdiy/factory_settings.h) and the shelf. */
typedef struct MenuLayout {
    short unknown0;
    short x;                       /* 0x02 */
    short y;                       /* 0x04 */
    short unknown6;
    short animations[4];           /* 0x08 by state (ov006) */
    int hint;                      /* 0x10 message id of the message bar's text, -1 none */
    /* 0x14 the sound PlaySoundEffect plays when the sprite is pressed;
     * -1 for none (the shelf's page buttons). */
    short pressSound;
    unsigned char pad16[0x40 - 0x16];
} MenuLayout;
MENU_UI_FIELD(MenuLayout, animations, 0x08);
MENU_UI_FIELD(MenuLayout, pressSound, 0x14);
MENU_UI_CHECK(sizeof(MenuLayout) == 0x40);
#define MENU_NO_SOUND (-1)

/* The 0x170-byte sprite control (C++ class CSprite, RTTI 020c054c; built by
 * ConstructSpriteB, destroyed by DestructSprite, which
 * frees `image`, `sound` and `motion`). The same class as SceneSprite in
 * wwdiy/scene.h and PlayWidget in wwdiy/microgame_play.h; this view names
 * the fields the menus use. */
typedef struct MenuSprite {
    void *vtable;
    /* 0x04 its record of the layout table (AttachSpriteWidgetToVector);
     * the shelf's page buttons play the press sound at record + 0x14. */
    const MenuLayout *layout;
    /* 0x08 the list it is attached to: its position is relative to the
     * list's (GetDisplayObjectX/Y of it); 0 when not attached. */
    void *parent;
    int timer;                     /* 0x0C 20.12 ticks */
    /* 0x10 the position on the screen, probably: x and y with the lists'
     * positions added. The D.I.Y. Data grid (ov010 UpdateDiyData) tests
     * screenX against the visible range while its list scrolls, ov004's
     * lists compare the touch with it, and the shelf passes the touch
     * minus it to the sprite's virtual slot 10 (MoveShelfSprite9534ToTouch),
     * probably a move by that much. */
    short screenX;
    short screenY;                 /* 0x12 */
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    /* 0x18 the drawing order in its list, probably (lower in front): the
     * shelf gives item i order i + 3 and the dragged item 1. */
    unsigned char order;
    unsigned char pad19;
    /* 0x1A the touch area, probably: the keyboard sets 8 x 8 for a key,
     * 12 x 8 for a page tab, 18 x 8 and 24 x 8 for its buttons. */
    short touchWidth;
    short touchHeight;             /* 0x1C */
    /* 0x1E the gTouchInput history entry of the press (GetTouchHistoryEntry);
     * the shelf reads the touch position of the press from it. */
    unsigned char touchIndex;
    unsigned char pad1F;
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */
    unsigned char flags21;         /* 0x21 MENU_CONTROL_HELD */
    unsigned char pad22[0x24 - 0x22];
    union {
        /* 0x24 its keyframe animation, 0x1C bytes (PushShownMotionKeyframe;
         * ClearMotion resets it). */
        unsigned char motion[0x1C];
        struct {
            unsigned char motionPad24[0x2C - 0x24];
            /* 0x2C motion + 8: bit 0 runs the animation (SetMotionReverse);
             * bit 1 loops it, probably (the shelf sets it for a swing). */
            unsigned char motionFlags;
            unsigned char motionPad2D[0x38 - 0x2D];
            short motionX;         /* 0x38 the motion's x and y (motion + 0x14, + 0x16) */
            short motionY;         /* 0x3A */
            unsigned char motionPad3C[0x40 - 0x3C];
        };
    };
    unsigned char pad40[0x58 - 0x40];
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback press;           /* 0x6C called with the sprite when it is touched */
    /* 0x74 called with the sprite when it is let go, probably: the shelf
     * drops a dragged item here (handler 30). */
    SceneCallback release;
    /* 0x7C set together with `release` (ov009's arrows and bar track,
     * ov007's arrows and page area); probably called when the touch slides
     * off the sprite. */
    SceneCallback leave;
    unsigned char pad84[0x8C - 0x84];
    /* 0x8C and 0x94 the shelf sets both to its drag update (handlers 28
     * and 29); probably called while the sprite is held. */
    SceneCallback hold8C;
    SceneCallback hold94;          /* 0x94 */
    /* 0x9C the shelf's page arrows put their page change here (handlers
     * 10 and 25); probably called on a repeat while held. */
    SceneCallback callback9C;
    /* 0xA4 SceneWidget.callbackA4; PressKeyboardKey puts the key's release
     * handler here after the key's 8-frame motion, so called when the motion
     * ends. */
    SceneCallback callbackA4;
    unsigned char padAC[0xB4 - 0xAC];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char id;              /* 0xBC the keyboard stores the key's index here */
    unsigned char padBD[0xC0 - 0xBD];
    unsigned char sound[8];        /* 0xC0 a sound handle (PlaySoundEffect) */
    /* 0xC8 the sprite image (SetSpriteAnimationIndex, GetSpriteTileNumber). */
    unsigned char image[0x164 - 0xC8];
    unsigned short attributes;     /* 0x164 OAM attribute 2 */
    unsigned char pad166[0x16C - 0x166];
    short target;                  /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h) */
    unsigned char pad16E[0x170 - 0x16E];
} MenuSprite;
MENU_UI_FIELD(MenuSprite, layout, 0x04);
MENU_UI_FIELD(MenuSprite, parent, 0x08);
MENU_UI_FIELD(MenuSprite, timer, 0x0C);
MENU_UI_FIELD(MenuSprite, screenX, 0x10);
MENU_UI_FIELD(MenuSprite, x, 0x14);
MENU_UI_FIELD(MenuSprite, order, 0x18);
MENU_UI_FIELD(MenuSprite, touchWidth, 0x1A);
MENU_UI_FIELD(MenuSprite, touchIndex, 0x1E);
MENU_UI_FIELD(MenuSprite, flags, 0x20);
MENU_UI_FIELD(MenuSprite, flags21, 0x21);
MENU_UI_FIELD(MenuSprite, motion, 0x24);
MENU_UI_FIELD(MenuSprite, motionFlags, 0x2C);
MENU_UI_FIELD(MenuSprite, motionX, 0x38);
MENU_UI_FIELD(MenuSprite, motionY, 0x3A);
MENU_UI_FIELD(MenuSprite, receiver, 0x58);
MENU_UI_FIELD(MenuSprite, step, 0x5C);
MENU_UI_FIELD(MenuSprite, press, 0x6C);
MENU_UI_FIELD(MenuSprite, release, 0x74);
MENU_UI_FIELD(MenuSprite, leave, 0x7C);
MENU_UI_FIELD(MenuSprite, hold8C, 0x8C);
MENU_UI_FIELD(MenuSprite, callback9C, 0x9C);
MENU_UI_FIELD(MenuSprite, done, 0xB4);
MENU_UI_FIELD(MenuSprite, id, 0xBC);
MENU_UI_FIELD(MenuSprite, sound, 0xC0);
MENU_UI_FIELD(MenuSprite, image, 0xC8);
MENU_UI_FIELD(MenuSprite, attributes, 0x164);
MENU_UI_FIELD(MenuSprite, target, 0x16C);
MENU_UI_CHECK(sizeof(MenuSprite) == 0x170);

/* The 0xC8-byte widget (SceneWidget in wwdiy/scene.h), with the position
 * and the motion's own y, which the message bar code moves. */
typedef struct MenuWidget {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */
    unsigned char pad21[0x24 - 0x21];
    /* 0x24 its keyframe animation, 0x1C bytes: PushShownMotionKeyframe
     * adds keyframes, ClearMotion resets it. */
    unsigned char motion[0x16];
    short motionY;                 /* 0x3A the motion's y (motion + 0x16) */
    unsigned char pad3C[0x58 - 0x3C];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0xB4 - 0x64];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char padBC[0xC0 - 0xBC];
    unsigned char sound[8];        /* 0xC0 */
} MenuWidget;
MENU_UI_FIELD(MenuWidget, x, 0x14);
MENU_UI_FIELD(MenuWidget, y, 0x16);
MENU_UI_FIELD(MenuWidget, motion, 0x24);
MENU_UI_FIELD(MenuWidget, motionY, 0x3A);
MENU_UI_FIELD(MenuWidget, step, 0x5C);
MENU_UI_FIELD(MenuWidget, done, 0xB4);
MENU_UI_CHECK(sizeof(MenuWidget) == sizeof(SceneWidget));

/* The 0xD8-byte widget list (SceneList in wwdiy/scene.h; constructor
 * ConstructDisplayContainer 0x0200fe84 for the classes built on it, or
 * 0x0200feb4 for a member list), with the fields the shelf and the case
 * use. Its virtual slot 9 releases the attached controls. */
typedef struct MenuList {
    void *vtable;
    unsigned char pad4[0x8 - 0x4];
    /* 0x08 the list it is attached to, as MenuSprite.parent; CEventProc
     * reads its scene here (EndTutorialScript). */
    void *parent;
    int timer;                     /* 0x0C 20.12 ticks */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    /* 0x1A the touch area, as MenuSprite's; CEventProc sets 128 x 96. */
    short touchWidth;
    short touchHeight;             /* 0x1C */
    unsigned char pad1E[0x20 - 0x1E];
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */
    unsigned char flags21;         /* 0x21 */
    unsigned char pad22[0x24 - 0x22];
    unsigned char motion[0x1C];    /* 0x24 its keyframe animation */
    unsigned char pad40[0x58 - 0x40];
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0xA4 - 0x64];
    /* 0xA4 SceneWidget.callbackA4; the tutorial balloon calls it for its
     * message tags 19-21 (BALLOON_TAG_CALLBACK). */
    SceneCallback callbackA4;
    /* 0xAC the comic player sets it to the same routine as `done` on its
     * page list; probably called when a reversed motion ends. */
    SceneCallback callbackAC;
    SceneCallback done;            /* 0xB4 */
    unsigned char padBC[0xC0 - 0xBC];
    unsigned char sound[8];        /* 0xC0 a sound handle (PlaySoundEffect) */
    unsigned char padC8[0xD4 - 0xC8];
    unsigned char unknownD4;       /* 0xD4 the shelf sets it to 1 on its item list */
    unsigned char padD5[0xD8 - 0xD5];
} MenuList;
MENU_UI_FIELD(MenuList, parent, 0x08);
MENU_UI_FIELD(MenuList, timer, 0x0C);
MENU_UI_FIELD(MenuList, callbackA4, 0xA4);
MENU_UI_FIELD(MenuList, callbackAC, 0xAC);
MENU_UI_FIELD(MenuList, x, 0x14);
MENU_UI_FIELD(MenuList, touchWidth, 0x1A);
MENU_UI_FIELD(MenuList, flags, 0x20);
MENU_UI_FIELD(MenuList, motion, 0x24);
MENU_UI_FIELD(MenuList, receiver, 0x58);
MENU_UI_FIELD(MenuList, step, 0x5C);
MENU_UI_FIELD(MenuList, done, 0xB4);
MENU_UI_FIELD(MenuList, sound, 0xC0);
MENU_UI_FIELD(MenuList, unknownD4, 0xD4);
MENU_UI_CHECK(sizeof(MenuList) == sizeof(SceneList));

/* NitroSystem's character canvas methods (NNSG2dCharCanvas.vtable, the
 * `methods` of SceneCharCanvas): `clear` fills the canvas with a colour. */
typedef struct MenuCharCanvasMethods {
    void (*drawGlyph)(void);
    void (*clear)(SceneCharCanvas *canvas, int color);
    void (*clearArea)(void);
} MenuCharCanvasMethods;

/* NNSi_G2dTextCanvasDrawText flags (NNS_G2D_HORIZONTALORIGIN_CENTER |
 * NNS_G2D_VERTICALORIGIN_TOP | NNS_G2D_HORIZONTALALIGN_CENTER): text
 * centred on x, drawn down from y. */
#define MENU_TEXT_CENTERED 0x212
/* Colour mode argument of NNS_G2dCharCanvasInitForBG and ...ForOBJ1D:
 * NNS_G2D_CHARA_COLORMODE_16, 4 bits per pixel. */
#define MENU_CHAR_COLORMODE_16 4

/* ---- Scene base helpers ---------------------------------------------------
 * The scene base's message bar moves widgets[MENU_BAR_WIDGET]
 * (InitializePromptTextLayers gives it x 2, y 32 and the step
 * SCENE_STEP_BG_SCROLL_1E4); while it is not at y MENU_BAR_REST_Y,
 * ShowMessageBarText and ReturnMessageBar move it there.
 * A second entry of gSceneSteps runs UpdateMessageBar: */
#define MENU_BAR_WIDGET 2
#define MENU_BAR_REST_Y 32
#define MENU_SCENE_STEP_UPDATE_BAR_ALT 22  /* 02037438 UpdateMessageBar */
/* 02037180 ClosePromptSingleAlt, the copy of SCENE_STEP_CLOSE_SINGLE that
 * CancelPromptWindow starts. */
#define MENU_SCENE_STEP_CLOSE_SINGLE_ALT 7
/* The usual prompt sounds (SceneBase.openSound and closeSound): the
 * constructor sets them, SizePromptToText callers pass them and the choice
 * windows set closeSound again. */
#define MENU_PROMPT_OPEN_SOUND 11
#define MENU_PROMPT_CLOSE_SOUND 12
#define MENU_BAR_WIDGET_OF(scene) ((MenuWidget *)&(scene)->widgets[MENU_BAR_WIDGET])

/* ---- The keyboard (CKeyboard) --------------------------------------------
 * The on-screen keyboard used to type names and titles (ov002, ov004,
 * ov008, ov012-ov015 and ov017 open it): a widget list whose children are
 * 65 character keys in a 13 x 5 grid, three page tabs, the typed text as
 * one sprite per character cell, and the backspace, OK, cancel and random
 * buttons. ConstructKeyboard (0x0203a888) builds it,
 * LoadKeyboard (0x0203ac8c) loads its sprites and places
 * everything, SetKeyboardText loads a starting text, and the scene reads
 * the result with GetKeyboardResult from its onConfirm callback.
 *
 * Text is kept as KEYBOARD_CELLS cells of up to three UTF-8 bytes; an
 * empty cell is three zero bytes. */
#define KEYBOARD_CELLS 36
#define KEYBOARD_CELL_BYTES 3
#define KEYBOARD_KEYS 65
#define KEYBOARD_KEY_COLUMNS 13
#define KEYBOARD_KEY_PITCH 16          /* pixels between keys */
#define KEYBOARD_PAGES 3               /* page tabs; `page` is clamped to 3 */
#define KEYBOARD_MAX_PAGE 3

/* Keyboard.layout. */
enum KeyboardLayout {
    /* The full keyboard: page tabs shown, keys from (44, 84), the text in
     * two rows of 18 cells 11 pixels apart. OK needs a non-blank text unless
     * allowBlank, the starting text or the random button allows it. */
    KEYBOARD_LAYOUT_FULL = 0,
    /* One page of keys (message 31) from (76, 108), no tabs, the cells 16
     * pixels apart in groups of four; OK needs every cell filled. Probably
     * the number entry (friend codes are 12 digits in groups of four). */
    KEYBOARD_LAYOUT_NUMBERS = 1
};

/* Sounds the keyboard plays on `sound`. */
#define KEYBOARD_SOUND_CANCEL 6
#define KEYBOARD_SOUND_OK 7            /* also the random button */
#define KEYBOARD_SOUND_BACKSPACE 20
#define KEYBOARD_SOUND_PAGE 21
#define KEYBOARD_SOUND_CELL 22

/* Animation indexes of the keyboard's sprites (KB.NANR); a pressed button
 * shows the next index. */
#define KEYBOARD_ANIM_FACE 6           /* keyFaceSprite */
#define KEYBOARD_ANIM_FACE_PRESSED 7   /* keyFacePressedSprite */
#define KEYBOARD_ANIM_CURSOR 9
#define KEYBOARD_ANIM_PAGE_TAB 10      /* tab i shows 10 + 2i, the selected one 11 + 2i */
#define KEYBOARD_ANIM_BACKSPACE 18
#define KEYBOARD_ANIM_RANDOM 20
#define KEYBOARD_ANIM_KEY 22           /* key i shows 22 + i */
#define KEYBOARD_ANIM_CELL 87          /* cell i shows 87 + i */

typedef struct Keyboard {
    /* 0x0000 the base class: a widget list (ConstructDisplayContainer,
     * vtable 020c1b7c); every key and button is attached to it and runs
     * its callbacks on it. flags bit 7 (SCENE_CONTROL_LOCKED) is set once
     * OK is accepted and cleared by ResetKeyboardResult. */
    SceneList list;
    SceneSpriteSet sprites;        /* 0x00D8 KB.NCER and KB.NANR (InitializeNameKeyboardLayout) */
    /* 0x00E8 the 16 x 16 key backgrounds, copied from the tiles of
     * keyFaceSprite and keyFacePressedSprite; DrawKeyboardGlyph draws a key's
     * character on one of them. */
    CanvasSurface keyFace;
    CanvasSurface keyFacePressed;  /* 0x0110 */
    CanvasSurface cellImages[KEYBOARD_CELLS]; /* 0x0138 one 2 x 2-tile image per text cell */
    unsigned char sound[8];        /* 0x06D8 a sound handle, KEYBOARD_SOUND_* */
    /* 0x06E0 the character keys, 13 a row; key i has id i and the press
     * handler PressKeyboardKey. */
    MenuSprite keys[KEYBOARD_KEYS];
    /* 0x6450 the page tabs (PressKeyboardPageTab), shown in
     * KEYBOARD_LAYOUT_FULL only. */
    MenuSprite pageTabs[KEYBOARD_PAGES];
    MenuSprite sprites68A0[10];    /* 0x68A0 built and destroyed only; use unknown */
    /* 0x7700 deletes the character before the cursor (PressKeyboardBackspace);
     * PlaceKeyboardBackspace places it by layout. */
    MenuSprite backspaceButton;
    /* 0x7870 the typed text, one sprite per cell (id = cell index,
     * PressKeyboardCell moves the cursor there). */
    MenuSprite cells[KEYBOARD_CELLS];
    /* 0xAC30 OK (PressKeyboardOk); enabled by UpdateKeyboardOkButton.
     * It shows animation okAnimation. */
    MenuSprite okButton;
    MenuSprite cancelButton;       /* 0xADA0 (PlayCastSpriteAnimationAndSound); animation cancelAnimation */
    /* 0xAF10 fills the text from randomText (PressKeyboardRandom); hidden
     * unless the scene shows it (ShowKeyboardRandomButton). */
    MenuSprite randomButton;
    MenuSprite cursor;             /* 0xB080 marks cells[cursorIndex] */
    MenuSprite keyFaceSprite;      /* 0xB1F0 not attached; the source of keyFace */
    MenuSprite keyFacePressedSprite; /* 0xB360 the source of keyFacePressed */
    int layout;                    /* 0xB4D0 enum KeyboardLayout */
    int page;                      /* 0xB4D4 0-3; the keys show message 26 + page */
    int length;                    /* 0xB4D8 cells the text may use, at most KEYBOARD_CELLS */
    int cursorIndex;               /* 0xB4DC the cell typed into next */
    unsigned char text[KEYBOARD_CELLS][KEYBOARD_CELL_BYTES];     /* 0xB4E0 the text being typed */
    /* 0xB54C the text the keyboard was opened with (LoadKeyboardText);
     * OK on a blank text puts it back. */
    unsigned char original[KEYBOARD_CELLS][KEYBOARD_CELL_BYTES];
    /* 0xB5B8 the accepted text, copied from `text` by OK (blank cells
     * trimmed in KEYBOARD_LAYOUT_FULL). */
    unsigned char result[KEYBOARD_CELLS][KEYBOARD_CELL_BYTES];
    unsigned char confirmed;       /* 0xB624 set when OK is accepted */
    unsigned char cancelled;       /* 0xB625 set by the cancel button */
    unsigned char allowBlank;      /* 0xB626 OK accepts a blank text */
    unsigned char padB627;
    short okAnimation;             /* 0xB628 0 at construction */
    short cancelAnimation;         /* 0xB62A 2 at construction */
    /* 0xB62C when set, pages 0 and 1 show messages 29 and 30 instead
     * (GetKeyboardKeyString; the test does not look at the layout).
     * ov012 sets it for one of its three text fields. */
    unsigned char alternateKeys;
    unsigned char padB62D[3];
    /* 0xB630 the scene's callbacks, called with the keyboard: after OK is
     * accepted, after cancel, and after the text changed (backspace,
     * random, or OK on a blank text). The scene stores copies of its own
     * table entries with the adjustment lowered by SCENE_CALLBACK_ADJUST. */
    SceneCallback onConfirm;
    SceneCallback onCancel;        /* 0xB638 */
    SceneCallback onChange;        /* 0xB640 */
    /* 0xB648 writes a random text of KEYBOARD_CELLS cells into its argument
     * (PickRandomMessageFromBank29 and the like); null for none. */
    void (*randomText)(unsigned char *text);
} Keyboard;
MENU_UI_FIELD(Keyboard, sprites, 0x00D8);
MENU_UI_FIELD(Keyboard, keyFace, 0x00E8);
MENU_UI_FIELD(Keyboard, keyFacePressed, 0x0110);
MENU_UI_FIELD(Keyboard, cellImages, 0x0138);
MENU_UI_FIELD(Keyboard, sound, 0x06D8);
MENU_UI_FIELD(Keyboard, keys, 0x06E0);
MENU_UI_FIELD(Keyboard, pageTabs, 0x6450);
MENU_UI_FIELD(Keyboard, sprites68A0, 0x68A0);
MENU_UI_FIELD(Keyboard, backspaceButton, 0x7700);
MENU_UI_FIELD(Keyboard, cells, 0x7870);
MENU_UI_FIELD(Keyboard, okButton, 0xAC30);
MENU_UI_FIELD(Keyboard, cancelButton, 0xADA0);
MENU_UI_FIELD(Keyboard, randomButton, 0xAF10);
MENU_UI_FIELD(Keyboard, cursor, 0xB080);
MENU_UI_FIELD(Keyboard, keyFaceSprite, 0xB1F0);
MENU_UI_FIELD(Keyboard, keyFacePressedSprite, 0xB360);
MENU_UI_FIELD(Keyboard, layout, 0xB4D0);
MENU_UI_FIELD(Keyboard, length, 0xB4D8);
MENU_UI_FIELD(Keyboard, cursorIndex, 0xB4DC);
MENU_UI_FIELD(Keyboard, text, 0xB4E0);
MENU_UI_FIELD(Keyboard, original, 0xB54C);
MENU_UI_FIELD(Keyboard, result, 0xB5B8);
MENU_UI_FIELD(Keyboard, confirmed, 0xB624);
MENU_UI_FIELD(Keyboard, allowBlank, 0xB626);
MENU_UI_FIELD(Keyboard, okAnimation, 0xB628);
MENU_UI_FIELD(Keyboard, alternateKeys, 0xB62C);
MENU_UI_FIELD(Keyboard, onConfirm, 0xB630);
MENU_UI_FIELD(Keyboard, onCancel, 0xB638);
MENU_UI_FIELD(Keyboard, onChange, 0xB640);
MENU_UI_FIELD(Keyboard, randomText, 0xB648);
MENU_UI_CHECK(sizeof(Keyboard) == 0xB64C);

/* The keyboard's handlers in its callback table (data_020c1b1c), in table
 * order; the keys and buttons get copies (adjustment 0). */
enum KeyboardHandler {
    KEYBOARD_HANDLER_RANDOM = 0,     /* 0203c0dc HandleTextInputKey */
    KEYBOARD_HANDLER_CELL = 1,       /* 0203bc50 SelectTextEditorItemWithSound */
    KEYBOARD_HANDLER_BACKSPACE = 2,  /* 0203ba8c DrawTextEntryGlyphs */
    KEYBOARD_HANDLER_PAGE = 3,       /* 0203ba58 SelectItemAndPlaySound */
    KEYBOARD_HANDLER_CANCEL = 4,     /* 0203c024 PlayCastSpriteAnimationAndSound */
    KEYBOARD_HANDLER_OK = 5,         /* 0203bc80 HandleTextEditorInput */
    KEYBOARD_HANDLER_KEY = 6,        /* 0203b6f4 PressKeyboardKey */
    KEYBOARD_HANDLER_KEY_RELEASE = 7 /* 0203c1a4 SetupFromFieldBC: redraws the key unpressed */
};

/* ---- The prompt sprite ---------------------------------------------------
 * The 0x190-byte sprite shown with a prompt window (vtable 020c1844;
 * ConstructSavingWindow 0x02039e10, destructor DestructSavingWindow).
 * Its update (0x02039e48) does nothing while `state` is 0; otherwise it
 * steps `sequence` and switches on `state` (cases 0-22). Once `finished`
 * is set it waits until timer reaches 60 frames and calls
 * FinishSavingWindow, which clears `state`, calls `done` and
 * plays sound 89. The screens keep one as promptSprite (ov002, ov006,
 * ov008) or as the saving window shown while a creation is saved
 * (savingSprite or savingWindow: ov013-ov016); StartSaveJob starts
 * its animation and ShowPromptPlain opens the prompt with
 * it. */
typedef struct MenuPromptSprite {
    MenuSprite sprite;
    int state;                     /* 0x170 0 idle; the update's case */
    /* 0x174 a sequence counter (ClearStepSequence at construction,
     * AdvanceStepSequence every frame); the update reads [0]. */
    int sequence[5];
    unsigned char finished;        /* 0x188 set by the update when its sequence ends */
    unsigned char pad189[3];
    int unknown18C;                /* 0x18C 0 at construction; read by the update */
} MenuPromptSprite;
MENU_UI_FIELD(MenuPromptSprite, state, 0x170);
MENU_UI_FIELD(MenuPromptSprite, sequence, 0x174);
MENU_UI_FIELD(MenuPromptSprite, finished, 0x188);
MENU_UI_FIELD(MenuPromptSprite, unknown18C, 0x18C);
MENU_UI_CHECK(sizeof(MenuPromptSprite) == 0x190);
#define MENU_PROMPT_SPRITE_SOUND 89    /* played when it finishes */

/* ---- The screen fade -----------------------------------------------------
 * The 0xDC-byte fade control (ConstructDisplayFade 0x02011f90; the
 * destructor frees `motion` and `sound`), used by every menu screen.
 * StartDisplayFade(fade, mode, frames, ...) starts it: mode
 * SCENE_FADE_IN fades in, SCENE_FADE_OUT out; `done` runs when it ends. */
typedef struct SceneFade {
    void *vtable;
    unsigned char pad4[0x20 - 0x4];
    unsigned char flags;           /* 0x20 */
    unsigned char flag21 : 1;      /* 0x21 bit 0, set by the constructor and the scenes */
    unsigned char flags21 : 7;
    unsigned char pad22[0x24 - 0x22];
    unsigned char motion[8];       /* 0x24 (DestructMotion) */
    unsigned char pad2C[0x58 - 0x2C];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C */
    unsigned char pad64[0xB4 - 0x64];
    SceneCallback done;            /* 0xB4 called when the fade ends */
    unsigned char padBC[0xC0 - 0xBC];
    unsigned char sound[8];        /* 0xC0 a sound handle (DestructSoundPlayer) */
    /* 0xC8 the screens it fades: GRAPHICS_MAIN_ENGINE and/or
     * GRAPHICS_SUB_ENGINE (wwdiy/canvas.h); both (0x30) at construction.
     * The shop, ov004 and ov016 lower it to one screen for some fades. */
    int engines;
    int mode;                      /* 0xCC SCENE_FADE_IN or SCENE_FADE_OUT */
    int frames;                    /* 0xD0 16 or 30 */
    int unknownD4;                 /* 0xD4 1 in every call seen */
    unsigned char unknownD8;       /* 0xD8 1 in every call seen */
    unsigned char padD9[3];
} SceneFade;
MENU_UI_FIELD(SceneFade, motion, 0x24);
MENU_UI_FIELD(SceneFade, receiver, 0x58);
MENU_UI_FIELD(SceneFade, done, 0xB4);
MENU_UI_FIELD(SceneFade, sound, 0xC0);
MENU_UI_FIELD(SceneFade, engines, 0xC8);
MENU_UI_FIELD(SceneFade, mode, 0xCC);
MENU_UI_CHECK(sizeof(SceneFade) == 0xDC);
#define SCENE_FADE_IN 1
#define SCENE_FADE_OUT 2

/* ---- The shelf (CShelf) --------------------------------------------------
 * The shelf of saved creations of one kind: pages of 3 rows of 6 slots on a
 * strip that scrolls sideways, five page tabs, two page arrows, and one
 * more slot off the pages (SHELF_EXTRA_SLOT_X/Y; slot pageCount * 18).
 * The player drags an item to another slot to swap the two, and pressing
 * an item selects it and loads it (StartCreationLoadFrom) for the
 * scene to show. ov002 and ov005 build it (ConstructShelf
 * 0x0203d560), the shop embeds one (ShopScene.shelf in wwdiy/shop.h).
 *
 * The slot order is edited on `record`, a heap copy of the save record;
 * WriteShelfRecord (0x020401b0) copies it back to gSaveManager. */
#define SHELF_ITEMS 91                 /* 0x5B items: 90 slots and the extra slot */
#define SHELF_PAGE_SLOTS 18            /* slots a page (SAVE_ITEM_ROW) */
#define SHELF_COLUMNS 6
#define SHELF_PAGE_TABS 5
/* Slot positions (GetShelfSlotX, GetShelfSlotY): slot s
 * of page p at x = p * SHELF_PAGE_WIDTH + 48 + (s % 6) * 32,
 * y = 81 + (s / 6) * 34 on the strip; the extra slot at (32, 34). */
#define SHELF_PAGE_WIDTH 216
#define SHELF_EXTRA_SLOT_X 32
#define SHELF_EXTRA_SLOT_Y 34
#define SHELF_NO_SLOT (-1)
/* The record table entry the extra slot shows, as the shelf code reads it
 * (GetShelfSlotEntry(record, kind, 90)): the slot after five pages. */
#define SHELF_EXTRA_SLOT_ENTRY 90
/* Frames a dragged item must hover over a page tab or arrow before the
 * page changes (UpdateShelfStrip), and the frames a press waits
 * before the item follows the touch (HoldShelfItem). */
#define SHELF_HOVER_FRAMES 30
#define SHELF_DRAG_DELAY 2
/* gKeyInput buttons that turn the page: Right or A forward, Left or Y
 * back (both sides of the console). */
#define SHELF_KEYS_NEXT 0x011
#define SHELF_KEYS_PREVIOUS 0x820
/* Sounds played on Shelf.list.sound. */
#define SHELF_SOUND_SELECT 14
#define SHELF_SOUND_HOVER 0xEA         /* the slot under a dragged item changed */
#define SHELF_SOUND_DROP 0xEB
/* Played on Shelf.sound when a drag starts (PlaySoundOnce). */
#define SHELF_SOUND_GRAB 0xE9
/* Animation indexes of the shelf's sprites. */
#define SHELF_ANIM_PREVIOUS 0x8F       /* the previous arrow; pressed 0x90 */
#define SHELF_ANIM_NEXT 0x91           /* the next arrow; pressed 0x92 */
#define SHELF_ANIM_LOCKED_TAB 0xA4     /* a page tab of a row not yet unlocked */

/* Shelf.buttons: the page tabs, the marker on the current tab, the
 * arrows. */
enum ShelfButton {
    SHELF_BUTTON_TAB_0 = 0,        /* 0-4 the page tabs; id = page */
    SHELF_BUTTON_MARKER = 5,       /* moved onto the current page's tab */
    SHELF_BUTTON_PREVIOUS = 6,
    SHELF_BUTTON_NEXT = 7,
    SHELF_BUTTONS = 8
};

/* Shelf.source: which creations the shelf shows, probably. With
 * SHELF_SOURCE_ITEMS and kind SAVE_KIND_GAME the page tabs of rows not yet
 * unlocked (SaveRecord.stageState) or not obtained (IsItemRowObtained)
 * are drawn differently (UpdateShelfPageTabs). Source 2 draws like 0. */
#define SHELF_SOURCE_ITEMS 1

/* The shelf's callback table (data_020c1bf4), in table order; the entries
 * the matched code uses. */
enum ShelfHandler {
    SHELF_HANDLER_STRIP_STEP = 0,      /* 0203eaec UpdateKeyboardPageScroll: page keys, hover timer */
    SHELF_HANDLER_PAGE_TAB = 2,        /* 0203e504 UpdateKeyboardDragSprite (also 4, 6, 13, 16) */
    SHELF_HANDLER_SWING = 3,           /* SwingShelfSprite9534 */
    SHELF_HANDLER_LOAD = 8,            /* 0203efcc LoadSaveRecordForPreview */
    SHELF_HANDLER_EXTRA_SLOT_STEP = 9, /* 02040598 FollowShelfSprite9534 */
    SHELF_HANDLER_PREVIOUS_PAGE = 10,  /* 0203e670 UpdateSliderControlDrag (also 18) */
    SHELF_HANDLER_EXTRA_SLOT_STEP_B = 12,  /* the same */
    SHELF_HANDLER_PREVIEW_B = 14,      /* RequestShelfLoad, as 27 */
    SHELF_HANDLER_LOAD_WAIT = 15,      /* 0203f0ac UpdatePreviewWorkerTask (also 5, 7, 19) */
    SHELF_HANDLER_SETTLE = 20,         /* 020405b0 ResetCastObjectMode (also 22) */
    SHELF_HANDLER_SETTLE_EXTRA = 21,   /* 02040604 ResetWidgetHighlightState (also 23) */
    SHELF_HANDLER_DRAG = 24,           /* 0203ed08 HandleControlTouchHit */
    SHELF_HANDLER_NEXT_PAGE = 25,      /* 0203e838 NextPage */
    SHELF_HANDLER_ITEM_PRESS = 26,     /* 0203dca8 HandleKeyboardKeyTouch_0203dca8 */
    SHELF_HANDLER_PREVIEW = 27,        /* 0203ed90 RequestShelfLoad (also 14, 17) */
    SHELF_HANDLER_ITEM_HOLD = 28,      /* 0203e2dc UpdateWidgetTouchMotion (also 29) */
    SHELF_HANDLER_ITEM_DROP = 30       /* 0203df0c HandleKeyboardKeyTouch_0203df0c */
};

/* An item of the shelf (C++ class CShelf::CMedia, vtable 020c1d28,
 * constructor ConstructShelfMedia, destructor DestructShelfMedia):
 * a sprite whose image cell shows the creation's package, set from its
 * CreationHeader by SetShelfMediaLook (0x0203d36c). */
/* ShelfMedia.lock, from CreationHeader.importLock: whether others may reuse
 * the creation's parts. */
enum ShelfLock {
    SHELF_LOCK_NONE = 0,
    SHELF_LOCK_OWN = 1,            /* locked, but made on this save (IsCreationFromThisSave) */
    SHELF_LOCK_OTHER = 2
};
typedef struct ShelfMedia {
    MenuSprite sprite;             /* id = the slot it is in */
    unsigned char color;           /* 0x170 CreationHeader byte 0xA8, 0-7 */
    unsigned char accentColor;     /* 0x171 CreationHeader byte 0xA9, 0-7 */
    /* 0x172 bits; the constructor clears bits 0-6. */
    unsigned char owned : 1;       /* bit 0: the player has it already, or may not take it (SetUpShelf) */
    unsigned char lock : 2;        /* bits 1-2: enum ShelfLock */
    unsigned char isNew : 1;       /* bit 3: a built-in item with the status ITEM_OBTAINED */
    unsigned char special : 1;     /* bit 4: design (byte 0xA6) is 8 or more: cell SHELF_CELL_SPECIAL */
    unsigned char unplayed : 1;    /* bit 5: ITEM_ARRIVED, in the shop but not played yet: cell SHELF_CELL_UNPLAYED */
    unsigned char bit6 : 1;
    unsigned char bit7 : 1;
    unsigned char unknown173;      /* 0x173 0 at construction */
} ShelfMedia;
MENU_UI_FIELD(ShelfMedia, color, 0x170);
MENU_UI_FIELD(ShelfMedia, unknown173, 0x173);
MENU_UI_CHECK(sizeof(ShelfMedia) == 0x174);
#define SHELF_MEDIA_SPECIAL 0x10       /* ShelfMedia byte 0x172 bit 4 as a mask */
/* The cell (the first short of MenuSprite.image, the NCER cell drawn while
 * the image has no animation; BuildSpriteOamEntries) of an item: */
#define MENU_SPRITE_CELL(sprite) (*(short *)(sprite)->image)
#define SHELF_CELL_FIRST 9             /* + (sticker + design * 8) * 2 + (color == accentColor) + kind * 128 */
#define SHELF_CELL_KIND_STEP 128
#define SHELF_CELL_SPECIAL 0x119
#define SHELF_CELL_UNPLAYED 0x11A
#define SHELF_MEDIA_MAX_VALUE 7        /* design, sticker and colours are clamped to 0-7 */

/* The shelf (C++ class CShelf, vtable 020c1d70, 0x99E4 bytes;
 * ConstructShelf 0x0203d560, destructors 0x0203d70c and
 * 0x0203d7c8). LoadShelf (0x0203d88c) stores the sprite files
 * and tail-calls LayoutShelf (0x0203d8a4), which places
 * everything. */
typedef struct Shelf {
    /* 0x0000 the base class, a widget list; the item list and the button
     * list are attached to it. `list.sound` plays the shelf's sounds. */
    MenuList list;
    int cells;                   /* 0x00D8 the sprite set (SetSpriteAnimParams) */
    int animations;                /* 0x00DC */
    unsigned short firstTile;      /* 0x00E0 first OBJ tile (SetSpriteAnimParams) */
    unsigned char pad00E2[2];
    int board;                     /* 0x00E4 the tilemap (BgLayer *) the shelf's pages are drawn in */
    ShelfMedia media[SHELF_ITEMS]; /* 0x00E8 item i: id = its slot, order i + 3 */
    /* 0x8524 marks the slot under a dragged item and the selected slot
     * (MoveShelfSlotCursor, animation 141); slides there when shown. */
    MenuSprite slotCursor;
    /* 0x8694 marks the slot a drag started from (animation 142; hidden on
     * the drop). */
    MenuSprite originMark;
    /* 0x8804 the strip of pages: the items are attached to it and it
     * scrolls to x = -page * SHELF_PAGE_WIDTH. Its step is
     * SHELF_HANDLER_STRIP_STEP. */
    MenuList strip;
    /* 0x88DC the page buttons' list. Its step runs the loading:
     * SHELF_HANDLER_PREVIEW at load, SHELF_HANDLER_LOAD_WAIT while
     * StartCreationLoadFrom works. */
    MenuList buttonList;
    MenuSprite buttons[SHELF_BUTTONS]; /* 0x89B4 enum ShelfButton (layout table data_020c1dbc) */
    /* 0x9534 a sprite off the strip (animation 147, 16 x 16, order 255):
     * SwingShelfSprite9534 swings it, MoveShelfSprite9534ToTouch moves it
     * with the touch while extraSlotEnabled. */
    MenuSprite sprite9534;
    /* 0x96A4 a button over the extra slot (animation 148, at (32, 34),
     * 16 x 16); shown while extraSlotEnabled and the extra slot holds a
     * creation (GetShelfSlotEntry(record, kind, 90)). */
    MenuSprite extraSlotButton;
    /* 0x9814 follows slotCursor (animation 0); shown while showSlotMark. */
    MenuSprite slotMark;
    int kind;                      /* 0x9984 enum SaveKind (SaveRecordAndUpdateControls) */
    int source;                    /* 0x9988 passed to StartCreationLoadFrom; SHELF_SOURCE_ITEMS */
    int page;                      /* 0x998C the page shown */
    int selected;                  /* 0x9990 the selected slot, SHELF_NO_SLOT (-1) for none */
    int hoverSlot;                 /* 0x9994 the slot under the dragged item (HandleControlTouchHit), -1 */
    int pageCount;                 /* 0x9998 pages; the extra slot is pageCount * 18 */
    short extraEntry;              /* 0x999C the extra slot's entry when the shelf was set up */
    unsigned char extraSlotEnabled; /* 0x999E see extraSlotButton and sprite9534 */
    unsigned char dragEnabled;     /* 0x999F 1 at construction; items can be dragged */
    unsigned char marksOwned;      /* 0x99A0 mark the products the player has already (SetUpShelf) */
    unsigned char marksLessons;    /* 0x99A1 with marksOwned: mark D.I.Y. 101 lessons too (the Wii Shop) */
    unsigned char pad99A2[2];
    int markerStyle;               /* 0x99A4 added to the animation of the page marker */
    /* 0x99A8 frames the pressed item has been held, up to SHELF_DRAG_DELAY;
     * pressing the selected item again sets it to 2 at once. */
    int dragFrames;
    /* 0x99AC counts frames while the dragged item hovers over hoverButton;
     * the page changes at SHELF_HOVER_FRAMES. 0 when not counting. */
    int hoverTimer;
    MenuSprite *hoverButton;       /* 0x99B0 the page tab or arrow under the dragged item, or 0 */
    unsigned char showSlotMark;    /* 0x99B4 */
    unsigned char pad99B5[3];
    unsigned char sound[8];        /* 0x99B8 a sound handle (SHELF_SOUND_GRAB) */
    /* 0x99C0 the scene's callbacks, called with the shelf on list.receiver:
     * when the load of the selected creation has started, when the page
     * changed, when the load has finished, and after a drop. */
    SceneCallback onLoadStart;
    SceneCallback onPageChange;    /* 0x99C8 */
    SceneCallback onLoaded;        /* 0x99D0 */
    SceneCallback onDrop;          /* 0x99D8 */
    /* 0x99E0 a heap copy of the save record (SAVE_RECORD_SIZE bytes) the
     * slot order is edited on; freed by ReleaseShelf. */
    struct SaveRecord *record;
} Shelf;
MENU_UI_FIELD(Shelf, cells, 0x00D8);
MENU_UI_FIELD(Shelf, firstTile, 0x00E0);
MENU_UI_FIELD(Shelf, board, 0x00E4);
MENU_UI_FIELD(Shelf, media, 0x00E8);
MENU_UI_FIELD(Shelf, slotCursor, 0x8524);
MENU_UI_FIELD(Shelf, originMark, 0x8694);
MENU_UI_FIELD(Shelf, strip, 0x8804);
MENU_UI_FIELD(Shelf, buttonList, 0x88DC);
MENU_UI_FIELD(Shelf, buttons, 0x89B4);
MENU_UI_FIELD(Shelf, sprite9534, 0x9534);
MENU_UI_FIELD(Shelf, extraSlotButton, 0x96A4);
MENU_UI_FIELD(Shelf, slotMark, 0x9814);
MENU_UI_FIELD(Shelf, kind, 0x9984);
MENU_UI_FIELD(Shelf, page, 0x998C);
MENU_UI_FIELD(Shelf, selected, 0x9990);
MENU_UI_FIELD(Shelf, pageCount, 0x9998);
MENU_UI_FIELD(Shelf, extraEntry, 0x999C);
MENU_UI_FIELD(Shelf, extraSlotEnabled, 0x999E);
MENU_UI_FIELD(Shelf, markerStyle, 0x99A4);
MENU_UI_FIELD(Shelf, dragFrames, 0x99A8);
MENU_UI_FIELD(Shelf, hoverButton, 0x99B0);
MENU_UI_FIELD(Shelf, showSlotMark, 0x99B4);
MENU_UI_FIELD(Shelf, sound, 0x99B8);
MENU_UI_FIELD(Shelf, onLoadStart, 0x99C0);
MENU_UI_FIELD(Shelf, onDrop, 0x99D8);
MENU_UI_FIELD(Shelf, record, 0x99E0);
MENU_UI_CHECK(sizeof(Shelf) == 0x99E4);
/* The extra slot of a shelf (the one off the pages). */
#define SHELF_EXTRA_SLOT(shelf) ((shelf)->pageCount * SHELF_PAGE_SLOTS)

/* ---- The case (CCase) ----------------------------------------------------
 * A creation's package drawn large on one BG layer: the game case, the
 * record sleeve or the comic cover by `kind`, in the colours and design of
 * its CreationHeader, with its title and (records) its length. C++ class
 * CCase, vtable 020c209c; constructors ConstructCase (0x020406dc) and
 * ConstructCaseBase (0x02040814, the same code), destructors 0x0204094c,
 * 0x020409b4 and 0x02040a24. SetUpCase sets `layer`, `clipWindow`
 * and `kind`, LoadCase loads it, DrawCaseHeader
 * draws a header. Its size is not known (fields up to 0x2BC). */
/* CreationCase.layer is a VRAM target (GRAPHICS_* of wwdiy/canvas.h):
 * the BG number in bits 0-1 and the engine bits. On the sub engine the
 * BG's scroll follows the scrolled control (ScrollCase). */
#define CASE_LAYER_BG_MASK 3
/* CreationCase.clipWindow: none, or which window's left edge follows the
 * scrolled control. */
#define CASE_CLIP_NONE 0
#define CASE_CLIP_WINDOW_0 1
#define CASE_CLIP_WINDOW_1 2
#define CASE_DESIGN_SPECIAL 8          /* design value (header byte 0xA6 % 9) with no colours */
#define CASE_TEXT_SIZE (0x220 - 0x1D4)
/* CreationCase.caseBackDateDigits: the sprites of the second layout. */
#define CASE_BACK_SPRITES 6

typedef struct CreationCase {
    MenuList list;                 /* 0x000 the base class */
    int layer;                     /* 0x0D8 a GRAPHICS_* target; GetBackgroundLayerIndex, GetPaletteIndexForTarget */
    /* 0x0DC the palette (ConstructPalette; `colors` is the source
     * of LoadPaletteData). */
    PaletteBuffer palette;
    /* 0x0E8 the title's characters (16 x 3 tiles; DrawCaseTitleImage draws into
     * `pixels` and queues them to BG character 0x7800). */
    CanvasSurface titleImage;
    CanvasSurface image110;        /* 0x110 12 x 8 tiles */
    CanvasSurface image138;        /* 0x138 18 x 10 tiles */
    CanvasSurface chartBackground;        /* 0x160 loaded from a file (gCaseFiles[3]) */
    /* 0x188 the package tilemaps by kind (gCaseTilemapFiles[kind]); rows of
     * 0x12 per design. */
    BgLayer tilemap;
    BgLayer tilemap19C;            /* 0x19C the second layout's tilemap (gCaseFiles[0]) */
    int clipWindow;                /* 0x1B0 CASE_CLIP_* */
    int clipLeft;                  /* 0x1B4 0; the window's left edge is clamped to */
    int clipRight;                 /* 0x1B8 255; [clipLeft, clipRight - 1] */
    int clipTop;                   /* 0x1BC 0 */
    int clipBottom;                /* 0x1C0 192 */
    unsigned char loaded;          /* 0x1C4 set by LoadKeyboardScreenResources */
    /* 0x1C5 when set the game case uses tilemap rows 0-1 instead of 2-3 and
     * an extra block of tiles is drawn (FillTilemapSequence); cleared for a
     * record. Meaning unknown. */
    unsigned char unknown1C5;
    /* 0x1C6 which layout is drawn: 0 the package (LayoutCaseFront),
     * 1 the second one (LayoutCaseBack). */
    unsigned char view;
    unsigned char pad1C7;
    int kind;                      /* 0x1C8 enum SaveKind; 0 at construction */
    int dateSource;                /* 0x1CC 2 at construction */
    /* 0x1D0 from the CreationHeader (DrawCaseHeader): bytes 0xA8,
     * 0xA9, 0xA6 and 0xA7. `color` picks 16 colours of the palette, the
     * accent 4; design picks the tilemap rows, sticker a block of tiles. */
    unsigned char color;
    unsigned char accentColor;     /* 0x1D1 */
    unsigned char design;          /* 0x1D2 0-7 or CASE_DESIGN_SPECIAL */
    unsigned char sticker;         /* 0x1D3 */
    char text[CASE_TEXT_SIZE];     /* 0x1D4 the text DrawTwoLineTextPreview draws */
    /* 0x220 the sprites of the package layout, owned by the scene (null
     * when unused); each is placed per kind by tables. */
    MenuSprite *caseTitle;
    MenuSprite *caseAuthor;        /* 0x224 the title (DrawAlignedSpriteLabel) */
    MenuSprite *sprite228;         /* 0x228 shown for a comic, beside the title */
    MenuSprite *caseBrand;         /* 0x22C */
    MenuSprite *caseOriginLabel;         /* 0x230 */
    MenuSprite *sprites234[15];    /* 0x234 */
    MenuSprite *caseDateDigits[6];  /* 0x270 DrawCaseDate */
    /* 0x288 a record's length as minutes, tens and ones of seconds
     * (CreationHeader byte 0xCE in seconds, probably). */
    MenuSprite *lengthDigits[3];
    MenuSprite *caseBackDateDigits[CASE_BACK_SPRITES]; /* 0x294 the second layout's sprites */
    MenuSprite *backSprite2AC;     /* 0x2AC */
    void *receiver;                /* 0x2B0 the object onScroll runs on */
    /* 0x2B4 called with the case after ScrollCase
     * (ScrollCaseAndNotify). */
    SceneCallback onScroll;
} CreationCase;
MENU_UI_FIELD(CreationCase, layer, 0x0D8);
MENU_UI_FIELD(CreationCase, palette, 0x0DC);
MENU_UI_FIELD(CreationCase, titleImage, 0x0E8);
MENU_UI_FIELD(CreationCase, chartBackground, 0x160);
MENU_UI_FIELD(CreationCase, tilemap, 0x188);
MENU_UI_FIELD(CreationCase, tilemap19C, 0x19C);
MENU_UI_FIELD(CreationCase, clipWindow, 0x1B0);
MENU_UI_FIELD(CreationCase, clipBottom, 0x1C0);
MENU_UI_FIELD(CreationCase, loaded, 0x1C4);
MENU_UI_FIELD(CreationCase, kind, 0x1C8);
MENU_UI_FIELD(CreationCase, color, 0x1D0);
MENU_UI_FIELD(CreationCase, text, 0x1D4);
MENU_UI_FIELD(CreationCase, caseTitle, 0x220);
MENU_UI_FIELD(CreationCase, sprites234, 0x234);
MENU_UI_FIELD(CreationCase, caseDateDigits, 0x270);
MENU_UI_FIELD(CreationCase, lengthDigits, 0x288);
MENU_UI_FIELD(CreationCase, caseBackDateDigits, 0x294);
MENU_UI_FIELD(CreationCase, backSprite2AC, 0x2AC);
MENU_UI_FIELD(CreationCase, receiver, 0x2B0);
MENU_UI_FIELD(CreationCase, onScroll, 0x2B4);
/* CreationCase.dateSource: where the case's date comes from
 * (GetCaseDay): CASE_DATE_OBTAINED reads the save record's
 * obtainedDay[kind][slot] (GetItemObtainedDay), any other value the
 * CreationHeader's day at 0xAC. 2 at construction. */
#define CASE_DATE_OBTAINED 1
/* CreationCase.sprites234 and caseDateDigits (the date) are placed per
 * kind by PlaceCaseSprite234 and PlaceCaseDateSprite. */
#define CASE_SPRITES_234 15
#define CASE_DATE_SPRITES 6
/* The second layout's bar chart (DrawBarChart), drawn into image138 (18 x
 * 10 tiles): CASE_CHART_BARS bars 12 pixels apart from x 3, values clamped
 * to CASE_CHART_MAX and scaled to CASE_CHART_HEIGHT pixels. backSprite2AC
 * marks the bar whose index is its id. */
#define CASE_CHART_BARS 12
#define CASE_CHART_MAX 150
#define CASE_CHART_HEIGHT 80
#define CASE_CHART_BAR_PITCH 12
#define CASE_CHART_COLUMNS 18          /* image138's width in tiles */
#define CASE_CHART_ROWS 10

/* ---- Message text --------------------------------------------------------
 * Message texts are UTF-8 with tags: byte MESSAGE_TAG_START, a length byte,
 * then the tag (ParseMessage, 0x0200ba7c, decodes it into a
 * MenuMessageCommand). ReadMessageGlyph (0x02042ebc) reads one character
 * or runs the tags before it. */
#define MESSAGE_TAG_START 26
#define MESSAGE_NO_COMMAND 0xFFFF      /* MenuMessageCommand.kind before a tag is read */
#define MESSAGE_GLYPH_SIZE 32          /* the glyph buffers; UTF-8 sequences up to 30 bytes */
#define MESSAGE_NEWLINE 10

/* The decoded tag (0x28 bytes; MessageCommand in
 * generated/message_command.h). */
typedef struct MenuMessageCommand {
    unsigned short kind;           /* MESSAGE_NO_COMMAND when no tag was read */
    unsigned char pad2[2];
    int value;                     /* 0x04 the tag's argument */
    int arguments[3];              /* 0x08 its further ones (ParseMessage) */
    unsigned char unknown14[0x10];
    /* 0x24 set when reading goes on in the same frame (the tag took no
     * time); the balloon's tag handler sets it for the speaker commands
     * that finish at once. */
    unsigned char more;
    unsigned char pad25[3];
} MenuMessageCommand;
MENU_UI_FIELD(MenuMessageCommand, value, 0x04);
MENU_UI_FIELD(MenuMessageCommand, more, 0x24);
MENU_UI_CHECK(sizeof(MenuMessageCommand) == 0x28);

/* The 0x4C-byte text buffer (InitTextStringBuffer 0x0200c034); `text` is
 * the message being typed. */
typedef struct MenuTextBuffer {
    int unknown0;
    const char *text;              /* 0x04 */
    unsigned char pad8[0x4C - 0x8];
} MenuTextBuffer;
MENU_UI_FIELD(MenuTextBuffer, text, 0x04);
MENU_UI_CHECK(sizeof(MenuTextBuffer) == 0x4C);

/* Played on a text box's sound when a press ends a pause (the message
 * window and the balloon). */
#define MESSAGE_SOUND_CONTINUE 0x19

/* ---- The message window (SceneBase.messageWindow) ------------------------
 * A text window on sub BG2 that types a message one character at a time:
 * InitMessageWindow (0x020435b8) builds it, LoadMessageWindow
 * (0x02043694) loads it, UpdateMessageWindow (0x020437b0) runs it every
 * frame. It is not a control: it starts with its canvas. 0xD8 bytes. */
#define MESSAGE_WINDOW_COLUMNS 23      /* canvas width in tiles; 30 when `wide` */
#define MESSAGE_WINDOW_WIDE_COLUMNS 30
#define MESSAGE_WINDOW_ROWS 3
#define MESSAGE_WINDOW_LINE_HEIGHT 13  /* a newline moves the pen down 13 pixels */
#define MESSAGE_WINDOW_BOTTOM 20       /* no text is drawn from pen y 20 down */
#define MESSAGE_WINDOW_OPEN_STEP 4     /* columns the window grows or shrinks a frame */
/* VRAM target and offset of its canvas: sub engine, BG, BG2 (canvas.h). */
#define MESSAGE_WINDOW_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define MESSAGE_WINDOW_VRAM 0x200

/* MessageWindow.flags as bit fields (the code reads and writes them as bit
 * fields; a mask test compiles differently). */
typedef struct MessageWindowBits {
    unsigned char stopped : 1;     /* bit 0: the update does nothing */
    unsigned char open : 1;        /* bit 1: the window grows to full width; else it shrinks */
    unsigned char done : 1;        /* bit 2: the end of the text was reached */
    unsigned char paused : 1;      /* bit 3: waits for a touch or A (tag 1) */
    unsigned char skip : 1;        /* bit 4: touched or A while typing: no wait between characters */
    unsigned char bits5 : 3;
} MessageWindowBits;

typedef struct MessageWindow {
    /* 0x00 MESSAGE_WINDOW_COLUMNS (or _WIDE_COLUMNS) x 3 tiles, sent to
     * MESSAGE_WINDOW_TARGET. */
    CanvasSurface image;
    BgLayer tilemap;               /* 0x28 its frame (str_MBaseBalloon_NSCR, or str_MBaseBalloonL_NSCR when wide) */
    SceneCharCanvas charCanvas;    /* 0x3C on image.pixels */
    SceneTextCanvas textCanvas;    /* 0x54 */
    MenuTextBuffer text;           /* 0x64 */
    int unknownB0;                 /* 0xB0 -1 at construction */
    int unknownB4;                 /* 0xB4 -1 at construction */
    int position;                  /* 0xB8 bytes of text.text read so far */
    /* 0xBC frames before the window opens or closes; OpenMessageWindow
     * (open) and CloseMessageWindow (close) set it. -1 none. */
    int delay;
    int wait;                      /* 0xC0 frames until the next character */
    unsigned char speed;           /* 0xC4 frames between characters */
    unsigned char width;           /* 0xC5 columns shown while opening or closing (DrawMessageWindowFrame) */
    unsigned char color;           /* 0xC6 the text colour, changed by colour tags */
    unsigned char padC7;
    short penX;                    /* 0xC8 in pixels */
    short penY;                    /* 0xCA */
    unsigned char flags;           /* 0xCC MessageWindowBits */
    unsigned char wide;            /* 0xCD MESSAGE_WINDOW_WIDE_COLUMNS */
    unsigned char padCE[2];
    unsigned char sound[8];        /* 0xD0 */
} MessageWindow;
MENU_UI_FIELD(MessageWindow, tilemap, 0x28);
MENU_UI_FIELD(MessageWindow, charCanvas, 0x3C);
MENU_UI_FIELD(MessageWindow, textCanvas, 0x54);
MENU_UI_FIELD(MessageWindow, text, 0x64);
MENU_UI_FIELD(MessageWindow, position, 0xB8);
MENU_UI_FIELD(MessageWindow, delay, 0xBC);
MENU_UI_FIELD(MessageWindow, speed, 0xC4);
MENU_UI_FIELD(MessageWindow, penX, 0xC8);
MENU_UI_FIELD(MessageWindow, flags, 0xCC);
MENU_UI_FIELD(MessageWindow, sound, 0xD0);
MENU_UI_CHECK(sizeof(MessageWindow) == 0xD8);
#define MESSAGE_WINDOW_BITS(window) ((MessageWindowBits *)&(window)->flags)
#define MESSAGE_WINDOW_OF(scene) ((MessageWindow *)(scene)->messageWindow)

/* ---- The tutorial balloon (CTutorialBalloon, SceneBase.panel) -------------
 * Two speakers (Teacher.NCGR) that slide in from the sides, and a speech
 * balloon that opens to the width of its text and types it one character
 * at a time, with tags that move the speakers, pause for a press and call
 * back into the scene. ConstructTutorialBalloon (0x02043d54) builds it,
 * SetUpTutorialBalloon (0x020440cc) and InitTutorialBalloonCanvases
 * (0x0204436c) set it up, UpdateTutorialBalloon (0x02044578) runs it and
 * RunBalloonTag (0x02044e04) runs its tags. 0x1404 bytes, vtable
 * 020c2164, callback table data_020c210c.
 *
 * Its controls: list -> panel -> {leftSpeaker, rightSpeaker, balloon ->
 * {body, nextIcon, sprite918, pointer -> pointerSprites[2]}}, and
 * list -> groupE40 -> spritesF18[3]. */
#define BALLOON_MAX_WIDTH 24           /* the balloon's width in tiles */
#define BALLOON_TEXT_BOTTOM 20         /* no text is drawn from pen y 20 down */
#define BALLOON_OPEN_STEP 2            /* tiles the balloon grows a frame */
#define BALLOON_SCROLL_FRAMES 24
#define BALLOON_SPEAKER_X 0x80         /* the speakers slide to (128, 96) */
#define BALLOON_SPEAKER_Y 0x60
#define BALLOON_SPEAKER_MOVE_FRAMES 8  /* written to `delay` while a speaker moves */
/* The balloon list's y follows the panel's: LinearInterpolate(panel y,
 * -80, 74, -3, 9). */
#define BALLOON_PANEL_Y_MIN (-80)
#define BALLOON_PANEL_Y_MAX 74
#define BALLOON_Y_MIN (-3)
#define BALLOON_Y_MAX 9
#define BALLOON_NO_ENTRY (-1)
#define BALLOON_SOUNDS 9               /* BALLOON_TAG_SOUND's table, RunBalloonTag_data_020b8104 */

/* Speakers (TutorialBalloon.speaker, UploadSpriteFrame's second argument). */
enum BalloonSpeaker {
    BALLOON_SPEAKER_LEFT = 0,      /* leftSpeaker, speakerFrames[0] */
    BALLOON_SPEAKER_RIGHT = 1      /* rightSpeaker; the balloon's tiles are mirrored */
};

/* Commands of RunLeftSpeakerCommand/Right (one speaker each); they
 * return 1 for the commands that finish at once. */
enum BalloonSpeakerCommand {
    BALLOON_SPEAKER_HIDE = 0,
    BALLOON_SPEAKER_SHOW = 1,
    BALLOON_SPEAKER_ENTER = 2,     /* slide in from the side to x 128 */
    BALLOON_SPEAKER_LEAVE = 3,     /* slide back out */
    BALLOON_SPEAKER_FACE_0 = 4,    /* frame & 1: the frames 0-1 pair */
    BALLOON_SPEAKER_FACE_2 = 5,    /* (frame & 1) + 2: the frames 2-3 pair */
    BALLOON_SPEAKER_HOP = 6,       /* a jump on the motion's y */
    BALLOON_SPEAKER_KEYFRAMES = 7  /* PushWidgetKeyframes(motion, 2) */
};

/* Commands of RunBalloonCommand (the balloon itself). */
enum BalloonCommand {
    BALLOON_HIDE = 0,
    BALLOON_SHOW = 1,
    BALLOON_OPEN = 2,              /* size it to the text and open it */
    BALLOON_CLOSE = 3,
    BALLOON_KEYFRAMES = 4          /* PushScenePanelKeyframes(balloon motion, 4, 16) */
};

/* Message tags as the balloon runs them (MenuMessageCommand.kind,
 * RunBalloonTag). Names follow what the handler does. */
enum BalloonTag {
    BALLOON_TAG_CLEAR = 0,         /* clear the text, pen to the start */
    BALLOON_TAG_WAIT_PRESS = 1,    /* pause and show nextIcon until a press */
    BALLOON_TAG_DELAY = 2,         /* delay = value & 0xFF */
    BALLOON_TAG_SPEED = 3,         /* speed = value */
    BALLOON_TAG_CENTER = 4,        /* centre the following line in the balloon */
    BALLOON_TAG_SHOW_PANEL = 5,
    BALLOON_TAG_MOVE_PANEL = 6,
    BALLOON_TAG_SPEAKER = 7,       /* select the speaker; loads its palette */
    BALLOON_TAG_BOTH_SPEAKERS = 8, /* a BalloonSpeakerCommand on both */
    BALLOON_TAG_LEFT_SPEAKER = 9,
    BALLOON_TAG_MOVE_LEFT = 10,
    BALLOON_TAG_RIGHT_SPEAKER = 11,
    BALLOON_TAG_MOVE_RIGHT = 12,
    BALLOON_TAG_BALLOON = 13,      /* a BalloonCommand */
    BALLOON_TAG_MOVE_BALLOON = 15,
    BALLOON_TAG_POINTER = 17,      /* show or hide sprite918 and the pointer */
    BALLOON_TAG_NEXT_ENTRY = 18,   /* go on with message entry + 1 */
    BALLOON_TAG_CALLBACK = 19,     /* 19-21: call list.callbackA4 */
    BALLOON_TAG_CALLBACK_2 = 20,
    BALLOON_TAG_CALLBACK_3 = 21,
    BALLOON_TAG_SOUND = 22,        /* sound `value` (0-8) of RunBalloonTag_data_020b8104 */
    BALLOON_TAG_FLAG = 23          /* data_0219f010 byte 0xD3 = value != 0 */
};

/* TutorialBalloon.flags as bit fields. */
typedef struct BalloonBits {
    unsigned char stopped : 1;     /* bit 0: the update only updates the children */
    unsigned char open : 1;        /* bit 1: BALLOON_OPEN; the balloon grows to fullWidth */
    unsigned char done : 1;        /* bit 2: the end of the text was reached */
    unsigned char scrolling : 1;   /* bit 3: the text canvas scrolls for BALLOON_SCROLL_FRAMES, probably */
    unsigned char paused : 1;      /* bit 4: BALLOON_TAG_WAIT_PRESS */
    unsigned char skip : 1;        /* bit 5: touched or A while typing */
    unsigned char bits6 : 2;
} BalloonBits;

typedef struct TutorialBalloon {
    /* 0x000 the base class (CDisplayObjectContainer, ConstructDisplayContainer);
     * list.sound plays the balloon's sounds, list.callbackA4 runs on
     * list.receiver for BALLOON_TAG_CALLBACK. */
    MenuList list;
    /* 0x0D8 the empty balloon, 24 x 4 tiles copied from the body's tiles in
     * main OBJ VRAM. */
    CanvasSurface blankImage;
    /* 0x100 the balloon at its current width (DrawBalloonAtWidth),
     * sent to the body's tiles (UploadSpriteTilesToVram). */
    CanvasSurface image;
    CanvasSurface image128;        /* 0x128 loaded from str_Teacher_NCGR */
    CanvasSurface image150;        /* 0x150 loaded from str_TeacherW_NCGR */
    SceneCharCanvas charCanvas;    /* 0x178 the text: 24 x 4 OBJ characters at subTiles */
    SceneTextCanvas textCanvas;    /* 0x190 with gFont */
    unsigned char *subTiles;       /* 0x1A0 the body's tiles in sub OBJ VRAM */
    unsigned char *mainTiles;      /* 0x1A4 the same tiles in main OBJ VRAM */
    /* 0x1A8 the speakers and the balloon; BALLOON_TAG_SHOW_PANEL shows it,
     * BALLOON_TAG_MOVE_PANEL moves it. */
    MenuList panel;
    MenuSprite leftSpeaker;        /* 0x280 */
    MenuSprite rightSpeaker;       /* 0x3F0 */
    /* 0x560 the balloon: body, nextIcon, sprite918, pointer. Its y follows
     * the panel's (BALLOON_PANEL_Y_MIN...). */
    MenuList balloon;
    MenuSprite body;               /* 0x638 the balloon's sprite, drawn from `image` */
    MenuSprite nextIcon;           /* 0x7A8 shown at the balloon's right end while paused */
    MenuSprite sprite918;          /* 0x918 shown with the pointer (BALLOON_TAG_POINTER) */
    MenuList pointer;              /* 0xA88 */
    MenuSprite pointerSprites[2];  /* 0xB60 */
    MenuList groupE40;             /* 0xE40 attached to the balloon object itself */
    MenuSprite spritesF18[3];      /* 0xF18 */
    MenuMessageCommand command;    /* 0x1368 the tag last read; kind 24 at construction */
    MenuTextBuffer text;           /* 0x1390 the message entry's text */
    int entry;                     /* 0x13DC the message entry shown, BALLOON_NO_ENTRY */
    int nextEntry;                 /* 0x13E0 the entry to show next (ShowBalloonMessage), -1 */
    int position;                  /* 0x13E4 bytes of text.text read so far */
    int delay;                     /* 0x13E8 frames to wait (BALLOON_TAG_DELAY), -1 none */
    int wait;                      /* 0x13EC frames until the next character, -1 none */
    unsigned char speed;           /* 0x13F0 frames between characters; 1 */
    signed char width;             /* 0x13F1 the balloon's width now, in tiles */
    unsigned char fullWidth;       /* 0x13F2 its width when open, at most BALLOON_MAX_WIDTH */
    unsigned char scrollFrames;    /* 0x13F3 counts to BALLOON_SCROLL_FRAMES */
    unsigned char color;           /* 0x13F4 the text colour; 8 */
    unsigned char speaker;         /* 0x13F5 enum BalloonSpeaker */
    /* 0x13F6 each speaker's frame (UploadSpriteFrame); bit 0 toggles while
     * the speaker talks. */
    unsigned char speakerFrames[2];
    unsigned char talkTimer;       /* 0x13F8 frames since the last mouth change, 0-1 */
    unsigned char pad13F9;
    short penStartX;               /* 0x13FA the pen's x at a line start; 2 */
    short penX;                    /* 0x13FC 2 */
    short penY;                    /* 0x13FE 0 */
    unsigned char flags;           /* 0x1400 BalloonBits */
    unsigned char pad1401[3];
} TutorialBalloon;
MENU_UI_FIELD(TutorialBalloon, blankImage, 0x0D8);
MENU_UI_FIELD(TutorialBalloon, image, 0x100);
MENU_UI_FIELD(TutorialBalloon, image150, 0x150);
MENU_UI_FIELD(TutorialBalloon, charCanvas, 0x178);
MENU_UI_FIELD(TutorialBalloon, textCanvas, 0x190);
MENU_UI_FIELD(TutorialBalloon, subTiles, 0x1A0);
MENU_UI_FIELD(TutorialBalloon, panel, 0x1A8);
MENU_UI_FIELD(TutorialBalloon, leftSpeaker, 0x280);
MENU_UI_FIELD(TutorialBalloon, rightSpeaker, 0x3F0);
MENU_UI_FIELD(TutorialBalloon, balloon, 0x560);
MENU_UI_FIELD(TutorialBalloon, body, 0x638);
MENU_UI_FIELD(TutorialBalloon, nextIcon, 0x7A8);
MENU_UI_FIELD(TutorialBalloon, sprite918, 0x918);
MENU_UI_FIELD(TutorialBalloon, pointer, 0xA88);
MENU_UI_FIELD(TutorialBalloon, pointerSprites, 0xB60);
MENU_UI_FIELD(TutorialBalloon, groupE40, 0xE40);
MENU_UI_FIELD(TutorialBalloon, spritesF18, 0xF18);
MENU_UI_FIELD(TutorialBalloon, command, 0x1368);
MENU_UI_FIELD(TutorialBalloon, text, 0x1390);
MENU_UI_FIELD(TutorialBalloon, entry, 0x13DC);
MENU_UI_FIELD(TutorialBalloon, position, 0x13E4);
MENU_UI_FIELD(TutorialBalloon, delay, 0x13E8);
MENU_UI_FIELD(TutorialBalloon, speed, 0x13F0);
MENU_UI_FIELD(TutorialBalloon, fullWidth, 0x13F2);
MENU_UI_FIELD(TutorialBalloon, speaker, 0x13F5);
MENU_UI_FIELD(TutorialBalloon, speakerFrames, 0x13F6);
MENU_UI_FIELD(TutorialBalloon, penStartX, 0x13FA);
MENU_UI_FIELD(TutorialBalloon, flags, 0x1400);
MENU_UI_CHECK(sizeof(TutorialBalloon) == 0x1404);
#define BALLOON_BITS(balloon) ((BalloonBits *)&(balloon)->flags)
#define TUTORIAL_BALLOON_OF(scene) ((TutorialBalloon *)(scene)->panel)

/* ---- The mask (CMask) ----------------------------------------------------
 * A window shape made with a display window, one row of left/right bounds
 * per scanline, double buffered; while it opens or closes it scales the
 * shape and darkens the screen outside it. A CDisplayObject (the 0xC8
 * widget, RTTI 020c0544; not a CSprite): ConstructMask
 * (0x02045d24), vtable 020c2244, update UpdateMask
 * (0x02045e6c), destructors 0x02045da8 (DestructMask) and 0x02045df8.
 * 0x3F0 bytes: the screens embed it in 0x3F0-byte members. CEventProc keeps
 * one (EventProc.mask); the screens use one as the window their speech or
 * script text opens in (ov002 ShopScene.textWidget, ov003 DiyStudio.speech,
 * ov004 CompanyScene.speechWindow, ov013/ov014 scriptText), opened and
 * closed with StartMaskTransition(mask, MASK_OPENING or MASK_CLOSING,
 * frames, ...). */
#define MASK_ROWS 192                  /* scanlines */
#define MASK_BUFFERS 2
#define MASK_SCREEN_WIDTH 256
/* MenuMask.shape */
enum MaskShape {
    MASK_SHAPE_ROUNDED_RECT = 0,   /* SetupTextRowWindows: half size and corner radius */
    MASK_SHAPE_CIRCLE = 1,         /* DrawMaskCircle: radius */
    MASK_SHAPE_DIAMOND = 2,        /* DrawMaskDiamond: half size */
    MASK_SHAPE_RECT = 3,           /* DrawMaskRect: half size */
    MASK_SHAPE_NONE = 4            /* at construction */
};
/* MenuMask.mode */
enum MaskMode {
    MASK_IDLE = 0,
    MASK_OPENING = 1,              /* from `scale` times the size to 1 */
    MASK_CLOSING = 2               /* from 1 to `scale` times; hidden at the end */
};
/* MenuMask.bits as bit fields. */
typedef struct MaskBits {
    unsigned char mainScreen : 1;  /* bit 0: the main screen's windows (gScreens[0]); else the sub screen's */
    unsigned char window0 : 1;     /* bit 1: display window 0; else window 1 */
    unsigned char enabled : 1;     /* bit 2: the shape is drawn */
    unsigned char bits3 : 5;
} MaskBits;

typedef struct MenuMask {
    void *vtable;
    unsigned char pad4[0xC - 0x4];
    int timer;                     /* 0x0C 20.12 ticks since the transition started */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 the centre */
    short y;                       /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    unsigned short halfWidth;      /* 0x1A (MenuSprite.touchWidth) */
    unsigned short halfHeight;     /* 0x1C */
    unsigned char pad1E[0x20 - 0x1E];
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */
    unsigned char flags21;         /* 0x21 bit 0 cleared when a transition ends */
    unsigned char pad22[0x24 - 0x22];
    unsigned char motion[0x1C];    /* 0x24 its keyframe animation */
    unsigned char unknown40;       /* 0x40 bit 0: the update does nothing while clear */
    unsigned char pad41[0x58 - 0x41];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C */
    unsigned char pad64[0xB4 - 0x64];
    SceneCallback done;            /* 0xB4 called when a transition ends */
    /* 0xBC the widget base's id byte (MenuSprite.id); ov004 stores the
     * notice whose window closes here (FinishCompanyNotice). */
    unsigned char id;
    unsigned char padBD[0xC0 - 0xBD];
    unsigned char sound[8];        /* 0xC0 */
    unsigned char bits;            /* 0xC8 MaskBits; the screens clear MASK_ENABLED before opening */
    unsigned char mode;            /* 0xC9 enum MaskMode */
    unsigned char shape;           /* 0xCA enum MaskShape */
    unsigned char buffer;          /* 0xCB the rows buffer drawn this frame; toggles */
    unsigned short radius;         /* 0xCC corner or circle radius; 1 */
    short duration;                /* 0xCE frames of a transition */
    short scale;                   /* 0xD0 the size factor a transition starts or ends at; 4 */
    unsigned char padD2[2];
    /* 0xD4 where the rows go each frame (stored with the rows in the
     * display globals after gScreens, probably an HDMA destination); null
     * for none. */
    void *rowTarget;
    /* 0xD8 per scanline (left << 8) | right; a row of 0 is empty. */
    unsigned short rows[MASK_BUFFERS][MASK_ROWS];
    /* 0x3D8 the display settings RestoreMaskDisplay writes back
     * (MenuDisplayWindows): the three effect words and the brightness. */
    int savedBlend[4];
    int savedWindows;              /* 0x3E8 the window enable bits */
    unsigned char savedWindowLayers; /* 0x3EC its window's layer byte */
    unsigned char savedEffect;     /* 0x3ED the effect switch */
    unsigned char pad3EE[2];
} MenuMask;
MENU_UI_FIELD(MenuMask, timer, 0x0C);
MENU_UI_FIELD(MenuMask, halfWidth, 0x1A);
MENU_UI_FIELD(MenuMask, motion, 0x24);
MENU_UI_FIELD(MenuMask, unknown40, 0x40);
MENU_UI_FIELD(MenuMask, receiver, 0x58);
MENU_UI_FIELD(MenuMask, done, 0xB4);
MENU_UI_FIELD(MenuMask, id, 0xBC);
MENU_UI_FIELD(MenuMask, bits, 0xC8);
MENU_UI_FIELD(MenuMask, radius, 0xCC);
MENU_UI_FIELD(MenuMask, rowTarget, 0xD4);
MENU_UI_FIELD(MenuMask, rows, 0xD8);
MENU_UI_FIELD(MenuMask, savedBlend, 0x3D8);
MENU_UI_FIELD(MenuMask, savedWindows, 0x3E8);
MENU_UI_FIELD(MenuMask, savedWindowLayers, 0x3EC);
MENU_UI_CHECK(sizeof(MenuMask) == 0x3F0);
#define MASK_BITS(mask) ((MaskBits *)&(mask)->bits)
#define MASK_ENABLED 0x04              /* MaskBits.enabled as a mask of MenuMask.bits */

/* A view of the display globals from gScreens (scene.h) on, with the
 * window and colour effect fields the mask code sets: main screen fields
 * at 0x0D4-0x12C, the sub screen's 0x128 later, then the row transfer
 * after the two screens. The brightness words (0x12C, 0x254) lie 4 bytes
 * into the next 0x128-byte record, so ScreenSettings probably does not
 * start at gScreens (open question). Names other than the rectangles are
 * guesses from the values written. */
typedef struct MenuDisplayWindows {
    unsigned char pad0[0xD4];
    int mainWindows[2][4];         /* 0x0D4 window 0, window 1: {left, top, right, bottom} */
    unsigned char padF4[0xF8 - 0xF4];
    unsigned char mainWindow0Layers; /* 0x0F8 cleared by SetDisplaySettings for window 0 */
    unsigned char padF9[0x100 - 0xF9];
    unsigned char mainWindow1Layers; /* 0x100 the same for window 1 */
    unsigned char pad101[0x110 - 0x101];
    unsigned char mainEffectOn;    /* 0x110 1 while a mask darkens */
    unsigned char pad111[3];
    int mainWindowEnable;          /* 0x114 bit 0 window 0, bit 1 window 1 */
    int mainEffect[3];             /* 0x118 2, 0x3D, 0x3D while a mask darkens */
    unsigned char pad124[0x12C - 0x124];
    int mainBrightness;            /* 0x12C 0 to -8 while a mask opens */
    unsigned char pad130[0x1FC - 0x130];
    int subWindows[2][4];          /* 0x1FC */
    unsigned char pad21C[0x220 - 0x21C];
    unsigned char subWindow0Layers; /* 0x220 */
    unsigned char pad221[0x228 - 0x221];
    unsigned char subWindow1Layers; /* 0x228 */
    unsigned char pad229[0x238 - 0x229];
    unsigned char subEffectOn;     /* 0x238 */
    unsigned char pad239[3];
    int subWindowEnable;           /* 0x23C */
    int subEffect[3];              /* 0x240 */
    unsigned char pad24C[0x254 - 0x24C];
    int subBrightness;             /* 0x254 */
    /* 0x258 a transfer of a mask's rows each frame, probably HDMA to a
     * window register (GetScanlineWindowBounds sets it, the mask update
     * clears it). */
    unsigned char transferOn;
    unsigned char transfer259;
    unsigned char pad25A[2];
    const unsigned short *transferSource; /* 0x25C */
    void *transferTarget;          /* 0x260 MenuMask.rowTarget */
    int transferMode;              /* 0x264 2 */
} MenuDisplayWindows;
MENU_UI_FIELD(MenuDisplayWindows, mainWindows, 0x0D4);
MENU_UI_FIELD(MenuDisplayWindows, mainWindow0Layers, 0x0F8);
MENU_UI_FIELD(MenuDisplayWindows, mainWindow1Layers, 0x100);
MENU_UI_FIELD(MenuDisplayWindows, mainEffectOn, 0x110);
MENU_UI_FIELD(MenuDisplayWindows, mainWindowEnable, 0x114);
MENU_UI_FIELD(MenuDisplayWindows, mainEffect, 0x118);
MENU_UI_FIELD(MenuDisplayWindows, mainBrightness, 0x12C);
MENU_UI_FIELD(MenuDisplayWindows, subWindows, 0x1FC);
MENU_UI_FIELD(MenuDisplayWindows, subWindow0Layers, 0x220);
MENU_UI_FIELD(MenuDisplayWindows, subWindow1Layers, 0x228);
MENU_UI_FIELD(MenuDisplayWindows, subEffectOn, 0x238);
MENU_UI_FIELD(MenuDisplayWindows, subWindowEnable, 0x23C);
MENU_UI_FIELD(MenuDisplayWindows, subEffect, 0x240);
MENU_UI_FIELD(MenuDisplayWindows, subBrightness, 0x254);
MENU_UI_FIELD(MenuDisplayWindows, transferOn, 0x258);
MENU_UI_FIELD(MenuDisplayWindows, transferSource, 0x25C);
MENU_UI_FIELD(MenuDisplayWindows, transferMode, 0x264);
#define gMenuDisplayWindows (*(MenuDisplayWindows *)gScreens)
#define MASK_WINDOW_0_BIT 1            /* mainWindowEnable / subWindowEnable */
#define MASK_WINDOW_1_BIT 2

/* ---- The event processor (CEventProc) ------------------------------------
 * Runs a tutorial script (.TP files; "Tut04Put.TP" is stored next to its
 * RTTI name): every frame UpdateScriptInterpreter (0x02046f10) runs
 * commands (ExecuteScriptCommand 0x0204700c; the interpreter state is at
 * data_021cc990) until one has to wait. A widget list
 * (CDisplayObjectContainer) built by ConstructEventProc (0x02046ad8), vtable
 * 020c2860, destructors 0x02046c20 and 0x02046c60; 0x30C bytes probably.
 * It drives the scene's tutorial balloon, a mask and the controls the
 * script names. */
#define EVENT_PROC_SLOTS 5
#define EVENT_PROC_NO_SELECTION 255    /* EventProc.unknownD6 after a reset */
/* The script command that waits for input or time (ScriptCmdWait);
 * the interpreter goes on after it even when it returns 0. */
#define SCRIPT_COMMAND_WAIT 2

/* A control the script holds: locked (SCENE_CONTROL_LOCKED) while held,
 * released by EndTutorialScript. */
typedef struct EventProcSlot {
    MenuSprite *control;
    unsigned char unknown4;
    unsigned char flags;           /* 0x5 bit 0 */
    unsigned char pad6[2];
} EventProcSlot;

/* EventProc.flags as bit fields. */
typedef struct EventProcBits {
    unsigned char visible : 1;     /* bit 0: copied to the list's flags21 bit 0 every frame */
    unsigned char touchInput : 1;  /* bit 1: FollowTouchPlaybackWithHand runs */
    unsigned char bits2 : 2;
    unsigned char holdCommand : 1; /* bit 4: run the same command again (cleared once used) */
    unsigned char bits5 : 3;
} EventProcBits;

typedef struct EventProc {
    union {
        /* 0x000 the base class; list.parent is the scene. */
        MenuList list;
        /* The class's first members are in the base's tail padding (the
         * list's own fields end at 0xD5). */
        struct {
            unsigned char listPad[0xD5];
            /* 0xD5 set while the current command waits; the interpreter
             * stops for the frame. Commands set it when they start and
             * clear it when they are done. */
            unsigned char waiting;
            unsigned char unknownD6;   /* 0xD6 EVENT_PROC_NO_SELECTION after a reset */
        };
    };
    short unknownD8;               /* 0xD8 0 at construction */
    unsigned short delayFrames;    /* 0xDA frames (of list.timer) before the next command; 0 none */
    unsigned char unknownDC;       /* 0xDC 1 at construction */
    unsigned char padDD[3];
    int unknownE0;                 /* 0xE0 1 at construction */
    unsigned char flags;           /* 0xE4 EventProcBits */
    unsigned char padE5[3];
    CanvasSurface image;           /* 0xE8 loaded from str_Hand_NCGR */
    int promptTiles;                /* 0x110 */
    int promptList;                /* 0x114 */
    /* 0x118 an animated sprite the script plays (StartDisplayFade);
     * its word 0xCC is nonzero while it plays. */
    MenuSprite *animation;
    TutorialBalloon *balloon;      /* 0x11C the scene's balloon */
    /* 0x120 a control the script moves (ScriptCmdMoveHand,
     * ScriptMoveControl) and points at (ScriptCmdShowBalloonParts);
     * its word 0xF4 is cleared while it moves. */
    MenuSprite *control120;
    MenuMask *mask;                /* 0x124 RunWindowTransition */
    EventProcSlot slots[EVENT_PROC_SLOTS]; /* 0x128 */
    /* 0x150 a prompt sprite placed at screen point (EVENT_PROC_SPRITE_X, _Y)
     * (SetUpEventProcSprite). */
    MenuPromptSprite sprite;
    SceneCallback callback2E0;     /* 0x2E0 gNoCallback at construction */
    SceneCallback callback2E8;     /* 0x2E8 */
    SceneCallback callback2F0;     /* 0x2F0 */
    SceneCallback callback2F8;     /* 0x2F8 */
    unsigned char sound[8];        /* 0x300 */
    void *heap308;                 /* 0x308 a heap block, freed by ResetScriptSceneState */
} EventProc;
MENU_UI_FIELD(EventProc, waiting, 0xD5);
MENU_UI_FIELD(EventProc, unknownD6, 0xD6);
MENU_UI_FIELD(EventProc, unknownD8, 0xD8);
MENU_UI_FIELD(EventProc, delayFrames, 0xDA);
MENU_UI_FIELD(EventProc, unknownE0, 0xE0);
MENU_UI_FIELD(EventProc, flags, 0xE4);
MENU_UI_FIELD(EventProc, image, 0xE8);
MENU_UI_FIELD(EventProc, promptTiles, 0x110);
MENU_UI_FIELD(EventProc, animation, 0x118);
MENU_UI_FIELD(EventProc, balloon, 0x11C);
MENU_UI_FIELD(EventProc, control120, 0x120);
MENU_UI_FIELD(EventProc, mask, 0x124);
MENU_UI_FIELD(EventProc, slots, 0x128);
MENU_UI_FIELD(EventProc, sprite, 0x150);
MENU_UI_FIELD(EventProc, callback2E0, 0x2E0);
MENU_UI_FIELD(EventProc, sound, 0x300);
MENU_UI_FIELD(EventProc, heap308, 0x308);
MENU_UI_CHECK(sizeof(EventProc) == 0x30C);
#define EVENT_PROC_BITS(proc) ((EventProcBits *)&(proc)->flags)
#define EVENT_PROC_SPRITE_X 128
#define EVENT_PROC_SPRITE_Y 108

#endif
