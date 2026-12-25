/* dwcutilui, the Nintendo Wi-Fi Connection settings screens of the network
 * overlay (ov030 0x02229794-0x0223ef00): what the screens ("scenes") and the
 * parts they are put together from share.
 *
 * DWC_StartUtility (0x0222d96c) runs the whole program until the player
 * leaves. It calls one function each frame, gDwcUtilMain.update; the scenes
 * move on by putting the next function there (DWCi_ChangeScene). Nearly every
 * scene is the same chain, named by what each link does:
 *
 *   DWCi_Scene...   loads the graphics, draws the texts
 *   procInit        fades the page in
 *   procInit1       fade over: the buttons come in
 *   procInit2       buttons in place: they are enabled
 *   procScene       each frame: input (keys press buttons), draw, button
 *                   (what was pressed)
 *   endScene        buttons off; DWCi_EFFlWait lets the press be seen
 *   endScene1       fades the page out
 *   endScene2       fade over: frees the page and starts the next scene
 *
 * "isFold" is the test for a closed lid; a closed lid cancels the scenes
 * that wait for an access point.
 *
 * The functions are declared by address, so that a source calls them under
 * the name its NAMES block gives; the comment beside each is that name.
 * Only fields that the code uses are named. DWC_UTIL_FIELD checks their
 * offsets. C and C++ compatible. */
#ifndef WWDIY_DWC_UTIL_H
#define WWDIY_DWC_UTIL_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL 0
#endif

#define DWC_UTIL_CAT2(a, b) a##b
#define DWC_UTIL_CAT(a, b) DWC_UTIL_CAT2(a, b)
#define DWC_UTIL_FIELD(type, field, offset) \
    typedef char DWC_UTIL_CAT(dwc_util_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]

/* ---- Values -------------------------------------------------------------- */

/* Screens, as DWCi_EFFlFade and the others count them. */
enum { DWC_UTIL_MAIN, DWC_UTIL_SUB };

/* Layers for DWCi_EFFlFade, DWCi_GXlVisible and DWCi_GXlInvisible. */
#define DWC_UTIL_BG0 0x01
#define DWC_UTIL_BG1 0x02
#define DWC_UTIL_BG2 0x04
#define DWC_UTIL_BG3 0x08
#define DWC_UTIL_OBJ 0x10
#define DWC_UTIL_EVERY_LAYER 0x3F                                          /* with the backdrop */
#define DWC_UTIL_MENU_LAYERS (DWC_UTIL_BG2 | DWC_UTIL_OBJ)                 /* a page of buttons */
#define DWC_UTIL_PAGE_LAYERS (DWC_UTIL_BG0 | DWC_UTIL_BG2 | DWC_UTIL_OBJ)  /* with a text */
#define DWC_UTIL_LIST_LAYERS (DWC_UTIL_PAGE_LAYERS | DWC_UTIL_BG3)         /* with a list */

/* Kinds of DWCi_EFFlFade. */
enum {
    DWC_UTIL_FADE_FROM_BLACK,
    DWC_UTIL_FADE_TO_BLACK,
    DWC_UTIL_FADE_FROM_WHITE,
    DWC_UTIL_FADE_TO_WHITE
};
#define DWC_UTIL_FADE_FRAMES 8                        /* between two pages */

/* What DWCi_BTNlGet returns, and which button DWCi_BTNlSet presses. */
enum {
    DWC_UTIL_BUTTON_HIDDEN = -2,                      /* still sliding in */
    DWC_UTIL_BUTTON_NONE = -1,
    DWC_UTIL_BUTTON_CANCEL,                           /* also the only button of a page */
    DWC_UTIL_BUTTON_CONFIRM
};

/* What DWCi_WINlGet returns: the button pressed in the message window. */
enum {
    DWC_UTIL_WINDOW_HIDDEN = -2,
    DWC_UTIL_WINDOW_NONE = -1,
    DWC_UTIL_WINDOW_FIRST,
    DWC_UTIL_WINDOW_SECOND
};

/* Keys, as in the pad register. */
enum {
    DWC_UTIL_KEY_A = 0x001,
    DWC_UTIL_KEY_B = 0x002,
    DWC_UTIL_KEY_RIGHT = 0x010,
    DWC_UTIL_KEY_LEFT = 0x020,
    DWC_UTIL_KEY_UP = 0x040,
    DWC_UTIL_KEY_DOWN = 0x080,
    DWC_UTIL_KEY_R = 0x100,
    DWC_UTIL_KEY_L = 0x200
};

/* Directions of a cursor (the moveFocus functions). */
enum { DWC_UTIL_LEFT, DWC_UTIL_UP, DWC_UTIL_RIGHT, DWC_UTIL_DOWN };

/* Sounds (DWCi_SNDlPlay). The names say when the screens play them. */
enum {
    DWC_UTIL_SOUND_CONFIRM = 6,
    DWC_UTIL_SOUND_CANCEL = 7,
    DWC_UTIL_SOUND_REFUSE = 9,                        /* end of a list, a key without effect, time out */
    DWC_UTIL_SOUND_SEARCHING = 10,                    /* 10-12 go on until DWCi_SNDlStop */
    DWC_UTIL_SOUND_WAITING = 11,
    DWC_UTIL_SOUND_TESTING = 12,
    DWC_UTIL_SOUND_ERASE = 14,
    DWC_UTIL_SOUND_FOUND = 15,
    DWC_UTIL_SOUND_SUCCESS = 16,
    DWC_UTIL_SOUND_FAILURE = 18,
    DWC_UTIL_SOUND_SCROLL = 19,
    DWC_UTIL_SOUND_KEYBOARD_OPEN = 20,
    DWC_UTIL_SOUND_KEYBOARD_CLOSE = 21
};

/* The two lists of tasks (DWCi_TSKlForm): one is run by the main loop, one
 * by the vertical blank. */
enum { DWC_UTIL_TASKS_FRAME, DWC_UTIL_TASKS_VBLANK };
#define DWC_UTIL_TASK_PRIORITY 120

/* DwcUtilSettingsPage.setType: how the connection was set up. */
#define DWC_UTIL_SET_TYPE_AOSS 1                      /* probably: 1 and 2 are the two button setups */
#define DWC_UTIL_SET_TYPE_RAKU 2
#define DWC_UTIL_SET_TYPE_UNUSED 0xFF                 /* no settings saved */

/* Notices without a button stay this many frames. */
#define DWC_UTIL_NOTICE_FRAMES 120

/* ---- Registers ------------------------------------------------------------ */
#define DWC_UTIL_REG16(address) (*(volatile u16 *)(address))
#define DWC_UTIL_REG32(address) (*(volatile u32 *)(address))
#define DWC_UTIL_MAIN_BG0CNT 0x04000008
#define DWC_UTIL_MAIN_BG1CNT 0x0400000A
#define DWC_UTIL_MAIN_BG2CNT 0x0400000C
#define DWC_UTIL_MAIN_BG3CNT 0x0400000E
#define DWC_UTIL_SUB_BG0CNT 0x04001008
#define DWC_UTIL_SUB_BG1CNT 0x0400100A
#define DWC_UTIL_MAIN_BG0OFS DWC_UTIL_REG32(0x04000010)   /* x in the low half, y in the high half */
#define DWC_UTIL_MAIN_BG2OFS DWC_UTIL_REG32(0x04000018)
#define DWC_UTIL_SUB_DISPCNT DWC_UTIL_REG32(0x04001000)
#define DWC_UTIL_DISPLAY_ON 0x10000                       /* in DISPCNT */
/* Puts a background at a priority, 0 (front) to 3 (back). */
#define DWC_UTIL_SET_BG_PRIORITY(control, priority) \
    (DWC_UTIL_REG16(control) = (u16)((DWC_UTIL_REG16(control) & ~3) | (priority)))
/* The keys and flags the ARM7 writes; bit 15 is the closed lid. */
#define DWC_UTIL_LID_STATE (*(u16 *)0x027FFFA8)
#define DWC_UTIL_LID_CLOSED (((s32)(DWC_UTIL_LID_STATE & 0x8000) >> 15) != 0)

/* ---- Sprites, texts, tasks -------------------------------------------------- */

typedef struct DwcUtilTask DwcUtilTask;               /* a function called every frame */
typedef struct DwcUtilCells DwcUtilCells;             /* a group of sprites (DWCi_CELLl...) */
typedef struct DwcUtilText DwcUtilText;               /* a canvas for text (DWCi_FNTl...) */

/* One sprite in the copy of the sprite memory. */
typedef struct DwcUtilSprite {
    u32 position;                                     /* attributes 0 and 1: y, shape, x, size */
    u16 tile;                                         /* 0x04 attribute 2: tile, priority, palette */
} DwcUtilSprite;
DWC_UTIL_FIELD(DwcUtilSprite, tile, 0x04);
#define DWC_UTIL_SPRITE_X(sprite) (((sprite)->position & 0x01FF0000) >> 16)
#define DWC_UTIL_SPRITE_Y(sprite) ((sprite)->position & 0xFF)
#define DWC_UTIL_SPRITE_TILE 0x3FF                    /* in tile */
#define DWC_UTIL_SPRITE_SHOWN 0xC1FFFCFF              /* mask: clears "hidden" and the effect bits */

typedef struct DwcUtilPoint {
    u16 x, y;
} DwcUtilPoint;

typedef void (*DwcUtilScene)(void);
typedef void (*DwcUtilUpload)(const void *data, u32 offset, u32 size);
typedef void (*DwcUtilMoveCallback)(int event);

/* ---- The program ------------------------------------------------------------ */

typedef struct DwcUtilMain {
    u8 language;
    u8 finished;                                      /* DWCi_EndUtility sets it */
    u8 unused02[2];
    void *work;                                       /* memory given by the game */
    u32 entry : 4;                                    /* 0x08 the first scene: 0 menu, 1 connections */
    u32 flags : 28;
    DwcUtilScene update;
    u32 stepLayout, buttonLayout;                     /* 0x10 DWCi_SetParam_: how the step marks and the
                                                         buttons of the next scene come in */
    int value2, value3;                               /* 0x18 DWCi_SetParam2_: for the next scene itself */
} DwcUtilMain;
DWC_UTIL_FIELD(DwcUtilMain, update, 0x0C);
DWC_UTIL_FIELD(DwcUtilMain, value3, 0x1C);

/* A message file in memory. */
typedef struct DwcUtilMessageFile {
    u32 *offsets;                                     /* of each message in texts */
    u8 *texts;
    void *data;
} DwcUtilMessageFile;
typedef struct DwcUtilMessages {
    DwcUtilMessageFile files[8];
    void *freeFiles;                                  /* 0x60 stack of the unused ones */
} DwcUtilMessages;
DWC_UTIL_FIELD(DwcUtilMessages, freeFiles, 0x60);

/* ---- Keyboards ---------------------------------------------------------------- */

/* The keyboard for names and keys (keyboard.c). Keys are counted 0-46
 * characters, 47-50 caps, shift, space and backspace, 51-52 the buttons. */
typedef struct DwcUtilKeyboard {
    u8 unused000[0x118];
    DwcUtilTask *task;                                /* 0x118 */
    u8 code;                                          /* 0x11C the key entered this frame */
    u8 mode;
    s8 touched;                                       /* 0x11E the key the touch began on, or -1 */
    s8 pressed;                                       /* 0x11F the key drawn pressed, or -1 */
    s8 lastFocus, focus;
    u8 repeatFrames;                                  /* 0x122 frames the backspace was held */
    u8 eraseEnabled;                                  /* 0x123 DWCi_KBlSetErase */
    u8 inputEnabled;                                  /* 0x124 DWCi_KBlSetInput */
} DwcUtilKeyboard;
DWC_UTIL_FIELD(DwcUtilKeyboard, code, 0x11C);
DWC_UTIL_FIELD(DwcUtilKeyboard, inputEnabled, 0x124);
enum {
    DWC_UTIL_CHAR_KEYS = 47,
    DWC_UTIL_KEYBOARD_BUTTONS = 51,
    DWC_UTIL_CODE_BACKSPACE = 0x80
};

/* The number pad for addresses (keyboard10.c). Keys: 0-9 digits, 10 and 11
 * the arrows, 12 and 13 the buttons. */
typedef struct DwcUtilNumberPad {
    DwcUtilText *rowTexts[4];                         /* 0x00 the digits, a canvas for each row */
    DwcUtilSprite *keys[10];                          /* 0x10 */
    DwcUtilSprite *arrows[2];                         /* 0x38 */
    DwcUtilCells *buttons[2];                         /* 0x40 */
    DwcUtilCells *rowCells[4];                        /* 0x48 the sprites showing rowTexts */
    DwcUtilCells *cursor;                             /* 0x58 */
    DwcUtilTask *task;                                /* 0x5C */
    u8 code;                                          /* 0x60 the key entered this frame */
    s8 touched, pressed;                              /* 0x61 as in DwcUtilKeyboard */
    s8 focus, lastFocus;                              /* 0x63 */
    u8 repeatFrames;                                  /* 0x65 frames the left arrow was held */
    u8 eraseEnabled, inputEnabled, shiftEnabled;      /* 0x66 left arrow, digits, right arrow */
} DwcUtilNumberPad;
DWC_UTIL_FIELD(DwcUtilNumberPad, cursor, 0x58);
DWC_UTIL_FIELD(DwcUtilNumberPad, shiftEnabled, 0x68);
enum {
    DWC_UTIL_ARROW_KEYS = 10,
    DWC_UTIL_PAD_BUTTONS = 12,
    DWC_UTIL_CODE_LEFT_ARROW = 0x10
};
/* What DWCi_KBlGet and DWCi_KB10lGet return while the keys still come in. */
#define DWC_UTIL_CODE_KEYBOARD_IDLE 0xFF
#define DWC_UTIL_CODE_PAD_IDLE 0x1F

/* A held key waits this many frames before it repeats, then these between
 * repeats. */
#define DWC_UTIL_REPEAT_DELAY 40
#define DWC_UTIL_REPEAT_FRAMES 7

/* ---- Settings ------------------------------------------------------------------- */

/* The settings of one connection, as in the console's memory. */
typedef struct DwcUtilSettingsPage {
    u8 unused00[0x40];
    u8 ssid[0x20];                                    /* 0x40 */
    u8 unused60[0x60];
    u8 ip[4], gateway[4], dns[2][4];                  /* 0xC0 */
    u8 maskBits;                                      /* 0xD0 the net mask as a number of bits */
    u8 unusedD1[0x16];
    u8 setType;                                       /* 0xE7 DWC_UTIL_SET_TYPE_... */
    u8 unusedE8[8];
    u8 wifiId[14];                                    /* 0xF0 of the console, in the first two pages */
    u8 unusedFE[2];
} DwcUtilSettingsPage;
DWC_UTIL_FIELD(DwcUtilSettingsPage, ssid, 0x40);
DWC_UTIL_FIELD(DwcUtilSettingsPage, maskBits, 0xD0);
DWC_UTIL_FIELD(DwcUtilSettingsPage, setType, 0xE7);
DWC_UTIL_FIELD(DwcUtilSettingsPage, wifiId, 0xF0);

/* The settings being edited: a page, then what the page does not hold. */
typedef struct DwcUtilSettingsEdit {
    u8 unused00[0x40];
    u8 ssid[0x20];
    u8 unused60[0x60];
    u8 ip[4], gateway[4], dns[2][4];                  /* 0xC0 */
    u8 maskBits;                                      /* 0xD0 */
    u8 unusedD1[0x16];
    u8 setType;                                       /* 0xE7 */
    u8 unusedE8[8];
    u8 netMask[4];                                    /* 0xF0 */
    u8 connection;                                    /* 0xF4 0-2 */
    u8 autoIp, autoDns;                               /* 0xF5 get them by DHCP */
} DwcUtilSettingsEdit;
DWC_UTIL_FIELD(DwcUtilSettingsEdit, netMask, 0xF0);
DWC_UTIL_FIELD(DwcUtilSettingsEdit, autoDns, 0xF6);

typedef struct DwcUtilSettings {
    DwcUtilSettingsPage pages[4];
    DwcUtilSettingsEdit edit;                         /* 0x400 DWCi_SETTINGlGet */
} DwcUtilSettings;
DWC_UTIL_FIELD(DwcUtilSettings, edit, 0x400);

/* ---- Access points ----------------------------------------------------------------- */

/* An access point the search found (DWCi_SEARCHlGetApInfo). */
typedef struct DwcUtilAccessPoint {
    u8 unused00[0x26];
    u16 signal;                                       /* 0x26 strength, 0-3 */
    u8 security;                                      /* 0x28 */
    u8 unused29;
} DwcUtilAccessPoint;
DWC_UTIL_FIELD(DwcUtilAccessPoint, security, 0x28);
enum { DWC_UTIL_SECURITY_NONE, DWC_UTIL_SECURITY_WEP, DWC_UTIL_SECURITY_OTHER /* cannot be used */ };

/* The list of access points (scenesetaplist.c). */
#define DWC_UTIL_AP_ROWS 5                            /* rows of sprites; four fit the window */
#define DWC_UTIL_AP_ROW_HEIGHT 28
typedef struct DwcUtilApList {
    DwcUtilAccessPoint *entries;
    void *backScreen, *palette;
    DwcUtilText *text;                                /* 0x0C */
    DwcUtilSprite *securityIcons[DWC_UTIL_AP_ROWS];   /* 0x10 */
    DwcUtilSprite *signalIcons[DWC_UTIL_AP_ROWS];     /* 0x24 */
    DwcUtilTask *scrollTask, *vblankTask;             /* 0x38 */
    u16 scrollMax;                                    /* 0x40 */
    u16 securityTiles[3], signalTiles[4];             /* 0x42 */
    s8 touched;                                       /* 0x50 */
    u8 count;                                         /* 0x51 access points in entries */
    u8 chosen, barLength;                             /* 0x52 */
    u8 confirmed;                                     /* 0x54 an access point was chosen */
    u8 dragDelay;
    u8 moved;                                         /* 0x56 the scroll position must be written out */
    u8 dragging, barAtEnd;
    u8 atEnd;                                         /* 0x59 the end's sound was played for this press */
} DwcUtilApList;
DWC_UTIL_FIELD(DwcUtilApList, securityIcons, 0x10);
DWC_UTIL_FIELD(DwcUtilApList, scrollMax, 0x40);
DWC_UTIL_FIELD(DwcUtilApList, atEnd, 0x59);
typedef struct DwcUtilApListPage {
    u8 focus;                                         /* 0-3 rows, then the buttons */
    u8 unused01;
    u16 scroll;                                       /* 0x02 in pixels */
    DwcUtilApList *list;
} DwcUtilApListPage;
DWC_UTIL_FIELD(DwcUtilApListPage, list, 0x04);

/* ---- Entry pages ---------------------------------------------------------------------- */

/* Entering the SSID or the WEP key (scenesetedit32.c). */
#define DWC_UTIL_TEXT_ENTRY_MAX 32
typedef struct DwcUtilTextEntry {
    DwcUtilText *text;
    DwcUtilSprite *caret;
    u8 characters[DWC_UTIL_TEXT_ENTRY_MAX + 1];       /* 0x08 */
    u8 length;                                        /* 0x29 */
    u8 result;                                        /* 0x2A */
} DwcUtilTextEntry;
DWC_UTIL_FIELD(DwcUtilTextEntry, length, 0x29);

/* Entering an address (sceneseteditaddress.c), three digits for each of the
 * four numbers. */
typedef struct DwcUtilAddressEntry {
    DwcUtilText *text;
    DwcUtilSprite *caret;
    u8 digits[12];                                    /* 0x08 characters, blanks in front */
    u8 group;                                         /* 0x14 the number being entered */
    u8 result;                                        /* 0x15 0 back, 2 the address is not valid */
} DwcUtilAddressEntry;
DWC_UTIL_FIELD(DwcUtilAddressEntry, group, 0x14);

/* ---- The list of settings (scenesetlist.c) ---------------------------------------------- */

enum {                                                /* its rows and buttons */
    DWC_UTIL_ITEM_SSID = 0,
    DWC_UTIL_ITEM_KEY = 1,
    DWC_UTIL_ITEM_IP = 4,
    DWC_UTIL_ITEM_NET_MASK = 5,
    DWC_UTIL_ITEM_GATEWAY = 6,
    DWC_UTIL_ITEM_AUTO_DNS = 7,
    DWC_UTIL_ITEM_DNS1 = 9,
    DWC_UTIL_ITEM_DNS2 = 10,
    DWC_UTIL_ITEM_TEST = 11,
    DWC_UTIL_ITEM_SAVE = 12,
    DWC_UTIL_ITEM_BACK = 13
};
#define DWC_UTIL_SETTINGS_ROW_HEIGHT 29
#define DWC_UTIL_SETTINGS_SCROLL_MAX 145              /* five rows */
typedef struct DwcUtilSettingsList {
    DwcUtilTask *task;
    u8 litFrames[4];                                  /* 0x04 frames each yes/no answer stays lit */
    void *backScreen;                                 /* 0x08 */
    void *palettes[2];                                /* 0x0C */
    DwcUtilText *text;
    DwcUtilSprite *marks[7];                          /* 0x18 answers and arrows of the rows */
    DwcUtilSprite *setupIcon;                         /* 0x34 */
    DwcUtilTask *scrollTask, *vblankTask;             /* 0x38 */
    u8 chosen;                                        /* 0x40 DWC_UTIL_ITEM_... */
    u8 dragDelay, lastButton;
    u8 savedAutoDns;                                  /* 0x43 autoDns as it was before autoIp went off */
    u8 moved;                                         /* 0x44 the scroll position must be written out */
    u8 dragging, barAtEnd;                            /* 0x45 */
    u8 atEnd;                                         /* 0x47 */
} DwcUtilSettingsList;
DWC_UTIL_FIELD(DwcUtilSettingsList, marks, 0x18);
DWC_UTIL_FIELD(DwcUtilSettingsList, chosen, 0x40);
DWC_UTIL_FIELD(DwcUtilSettingsList, atEnd, 0x47);
typedef struct DwcUtilSettingsListPage {
    u8 focus;
    s8 returnTo;                                      /* 0x01 DWCi_SetListReturn: scene "back" leads to */
    u8 row;
    u8 unused03;
    u16 scroll;                                       /* 0x04 in pixels */
    u8 unused06[2];
    DwcUtilSettingsList *list;                        /* 0x08 */
} DwcUtilSettingsListPage;
DWC_UTIL_FIELD(DwcUtilSettingsListPage, scroll, 0x04);
DWC_UTIL_FIELD(DwcUtilSettingsListPage, list, 0x08);

/* ---- Other pages --------------------------------------------------------------------------- */

typedef struct DwcUtilTopMenu {                       /* scenemenu.c */
    u8 selection;                                     /* 0 connection settings, 1 options */
    u8 unused01[3];
    void *palette;
} DwcUtilTopMenu;

typedef struct DwcUtilOptionMenu {                    /* sceneoptmenu.c */
    u8 selection;                                     /* 0 information, 1 erase, 2 move */
    u8 chosen;                                        /* 0: going back instead */
    u8 unused02[2];
    void *palette;                                    /* 0x04 */
    DwcUtilSprite *cursor;
} DwcUtilOptionMenu;
DWC_UTIL_FIELD(DwcUtilOptionMenu, cursor, 0x08);

typedef struct DwcUtilMoveFailurePage {               /* sceneoptmovfailure.c */
    u8 commentShown;                                  /* the comment is new: fade the upper screen too */
    u8 retry;
} DwcUtilMoveFailurePage;

typedef struct DwcUtilMoveUserPage {                  /* sceneoptmovuser.c */
    u8 ended;                                         /* the other console went away */
    u8 confirmed;
} DwcUtilMoveUserPage;

/* gDwcUtilMoveResult: how the transfer ended. gDwcUtilMoveWaitResult: why the
 * page before it stopped waiting for another console. */
enum { DWC_UTIL_MOVE_RESULT_FAILED, DWC_UTIL_MOVE_RESULT_DONE, DWC_UTIL_MOVE_RESULT_CANCELLED };
enum { DWC_UTIL_MOVE_WAIT_CANCELLED, DWC_UTIL_MOVE_WAIT_ENTERED, DWC_UTIL_MOVE_WAIT_FAILED };

/* gDwcUtilUsbState: the search for the USB Connector. */
enum { DWC_UTIL_USB_LOOKING, DWC_UTIL_USB_FOUND, DWC_UTIL_USB_CANCELLED, DWC_UTIL_USB_NOT_FOUND };

typedef struct DwcUtilAossPage {                      /* scenesetaossbutton.c */
    u8 done;
    u8 unused01;
    u16 frames;                                       /* 0x02 */
    DwcUtilTask *vblankTask;
} DwcUtilAossPage;
DWC_UTIL_FIELD(DwcUtilAossPage, frames, 0x02);

typedef struct DwcUtilSearchPage {                    /* scenesetsearch.c */
    u8 result;                                        /* DWC_UTIL_SEARCH_... */
    u8 unused01;
    u16 frames;                                       /* 0x02 */
} DwcUtilSearchPage;
DWC_UTIL_FIELD(DwcUtilSearchPage, frames, 0x02);
enum {
    DWC_UTIL_SEARCH_CANCELLED,
    DWC_UTIL_SEARCH_FOUND,
    DWC_UTIL_SEARCH_NOTHING,
    DWC_UTIL_SEARCH_NONE_USABLE
};

typedef struct DwcUtilSelectAp {                      /* scenesetselectap.c */
    void *palette;
    DwcUtilCells *buttons[3];                         /* 0x04 the connections */
    DwcUtilCells *eraseButtons[3];                    /* 0x10 only of those in use */
    u8 column;
    u8 end;                                           /* 0x1D 1 something was chosen, 2 back */
} DwcUtilSelectAp;
DWC_UTIL_FIELD(DwcUtilSelectAp, end, 0x1D);
enum { DWC_UTIL_SELECT_AP_CHOSEN = 1, DWC_UTIL_SELECT_AP_BACK = 2 };
#define DWC_UTIL_USB_BUTTON 3                         /* the focus below the three connections */
typedef struct DwcUtilSelectApPage {
    u8 focus;                                         /* 0-2 connections, 3 the USB connector */
    u8 unused01[3];
    DwcUtilSelectAp *page;
} DwcUtilSelectApPage;

typedef struct DwcUtilSelectWayPage {                 /* scenesetselectway.c */
    s8 lastFocus, focus;
    u8 chosen;                                        /* 0x02 */
    u8 unused03;
    void *palette;
} DwcUtilSelectWayPage;

typedef struct DwcUtilTestPage {                      /* scenesettest.c */
    u8 connected;
    u8 unused01[3];
    int started;                                      /* 0x04 what DWC_AC_Create returned */
} DwcUtilTestPage;

/* AOSS setup (libaoss.c). */
typedef struct DwcUtilAossInfo {
    u8 unused000[0x116];
    u8 status;                                        /* 0x116 */
    u8 security[1];                                   /* 0x117 for DWCi_SETTINGlSetAoss */
} DwcUtilAossInfo;
DWC_UTIL_FIELD(DwcUtilAossInfo, security, 0x117);
typedef struct DwcUtilAoss {
    u8 done;
    u8 unused01[3];
    DwcUtilAossInfo *info;                            /* 0x04 */
} DwcUtilAoss;
DWC_UTIL_FIELD(DwcUtilAoss, info, 0x04);

/* Moving the settings to another console (move.c). */
typedef struct DwcUtilMove {
    u8 context[0x1E280];
    u8 user[0x18];                                    /* 0x1E280 MBUserInfo of the other console */
    DwcUtilMoveCallback callback;                     /* 0x1E298 */
    DwcUtilTask *task;
    u8 pending;
    u8 ended;                                         /* 0x1E2A1 */
} DwcUtilMove;
DWC_UTIL_FIELD(DwcUtilMove, callback, 0x1E298);
DWC_UTIL_FIELD(DwcUtilMove, ended, 0x1E2A1);
enum {                                                /* events passed to the callback */
    DWC_UTIL_MOVE_ENTERED,                            /* the other console downloaded the program */
    DWC_UTIL_MOVE_LEFT,
    DWC_UTIL_MOVE_DONE,
    DWC_UTIL_MOVE_ENDED,                              /* probably: the other console went away */
    DWC_UTIL_MOVE_FAILED
};

/* The copy of a background that the lists write to (screen.c). */
#define DWC_UTIL_SCREEN_SIZE 0x600
typedef struct DwcUtilScreenBuffer {
    DwcUtilTask *task;
    u16 tiles[DWC_UTIL_SCREEN_SIZE / 2];              /* 0x004 */
    u8 changed;                                       /* 0x604 to be loaded in the vertical blank */
} DwcUtilScreenBuffer;
DWC_UTIL_FIELD(DwcUtilScreenBuffer, changed, 0x604);
typedef struct DwcUtilScreen {
    DwcUtilScreenBuffer *buffer;
    const u8 *palette;                                /* 0x04 for the two palette tasks */
    u8 *paletteTarget;
} DwcUtilScreen;

typedef struct DwcUtilScrollBar {                     /* scrollbar.c */
    DwcUtilCells *handle;
    u8 unused04[0x0C];
    u16 x, y;                                         /* 0x10 of the top */
    u8 unused14[6];
    u8 position;                                      /* 0x1A */
    u8 unused1B[2];
    u8 state;                                         /* 0x1D */
    u8 disabled;                                      /* 0x1E */
} DwcUtilScrollBar;
DWC_UTIL_FIELD(DwcUtilScrollBar, position, 0x1A);
DWC_UTIL_FIELD(DwcUtilScrollBar, disabled, 0x1E);

typedef struct DwcUtilWindow {                        /* window.c */
    u8 unused00[0x14];
    DwcUtilTask *task;
} DwcUtilWindow;
DWC_UTIL_FIELD(DwcUtilWindow, task, 0x14);

typedef struct DwcUtilUsbAp {                         /* usbap.c */
    u8 unused0000[0x1370];
    void (*callback)();
} DwcUtilUsbAp;
DWC_UTIL_FIELD(DwcUtilUsbAp, callback, 0x1370);

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Variables --------------------------------------------------------------- */
extern DwcUtilCells **target_022556b0;                  /* gDwcUtilFocusCells */
extern DwcUtilKeyboard *target_022556bc;                /* gDwcUtilKeyboard */
extern DwcUtilNumberPad *target_022556c0;               /* gDwcUtilNumberPad */
extern DwcUtilAoss target_022556c4;                     /* gDwcUtilAoss */
extern DwcUtilMain target_022556cc;                     /* gDwcUtilMain */
extern DwcUtilMessages *target_022556ec;                /* gDwcUtilMessages */
extern DwcUtilMove *target_022556f0;                    /* gDwcUtilMove */
extern void *target_022556f4;                           /* gDwcUtilRakuMemory */
extern DwcUtilMessageFile *target_022556f8;             /* gDwcUtilMessageFile */
extern DwcUtilTopMenu target_022556fc;                  /* gDwcUtilTopMenu */
extern u8 target_02255704;                              /* gDwcUtilEraseConfirmed */
extern DwcUtilOptionMenu target_02255708;               /* gDwcUtilOptionMenu */
extern u8 target_02255714;                              /* gDwcUtilMoveResult */
extern u8 target_02255718;                              /* gDwcUtilMoveConfirmed */
extern u8 target_0225571c;                              /* gDwcUtilMoveNoticeFrames */
extern DwcUtilMoveFailurePage target_02255720;          /* gDwcUtilMoveFailurePage */
extern DwcUtilMoveUserPage target_02255724;             /* gDwcUtilMoveUserPage */
extern u8 target_02255728;                              /* gDwcUtilMoveWaitResult */
extern DwcUtilAossPage target_0225572c;                 /* gDwcUtilAossPage */
extern u8 target_02255734;                              /* gDwcUtilAossDoneFrames */
extern DwcUtilApListPage target_02255738;               /* gDwcUtilApListPage */
extern DwcUtilTextEntry *target_02255740;               /* gDwcUtilTextEntry */
extern DwcUtilAddressEntry *target_02255744;            /* gDwcUtilAddressEntry */
extern int target_02255748;                             /* gDwcUtilErrorCode */
extern DwcUtilSettingsListPage target_0225574c;         /* gDwcUtilSettingsList */
extern u8 target_02255758;                              /* gDwcUtilRakuButtonDone */
extern u8 target_0225575c;                              /* gDwcUtilRakuConnectDone */
extern u8 target_02255760;                              /* gDwcUtilRakuDoneFrames */
extern u8 target_02255764;                              /* gDwcUtilRakuReadyDone */
extern DwcUtilSearchPage target_02255768;               /* gDwcUtilSearchPage */
extern DwcUtilSelectApPage target_0225576c;             /* gDwcUtilSelectApPage */
extern DwcUtilSelectWayPage target_02255774;            /* gDwcUtilSelectWayPage */
extern DwcUtilTestPage target_0225577c;                 /* gDwcUtilTestPage */
extern u8 target_02255784;                              /* gDwcUtilTestDoneFrames */
extern u8 target_02255788;                              /* gDwcUtilUsbDoneFrames */
extern u8 target_0225578c;                              /* gDwcUtilUsbReadyConfirmed */
extern u8 target_02255790;                              /* gDwcUtilUsbState */
extern DwcUtilScreen target_02255794;                   /* gDwcUtilScreen */
extern DwcUtilScrollBar *target_022557a0;               /* gDwcUtilScrollBar */
extern void *target_022557a4;                           /* gDwcUtilApScan */
extern DwcUtilSettings *target_022557a8;                /* gDwcUtilSettings */
extern void *target_022557b0;                           /* gDwcUtilStepScreen */
extern DwcUtilUsbAp *target_022557b8;                   /* gDwcUtilUsbAp */
extern DwcUtilWindow *target_022557bc;                  /* gDwcUtilWindow */

/* ---- Functions --------------------------------------------------------------- */

/* main.c, sound.c, heap.c */
void target_0222de28(DwcUtilScene scene);                                            /* DWCi_ChangeScene */
void target_0222de38(int stepLayout, int buttonLayout);                              /* DWCi_SetParam_ */
void target_0222de74(int value2, int value3);                                        /* DWCi_SetParam2_ */
void target_0222de88(int *value2, int *value3);                                      /* DWCi_GetParam2_ */
int target_0222deb0(void);                                                           /* DWCi_Language */
int target_0222dec0(void);                                                           /* DWCi_Entry */
void target_0222def4(void);                                                          /* DWCi_EndUtility */
void target_0223d1e0(int sound);                                                     /* DWCi_SNDlPlay */
void target_0223d248(void);                                                          /* DWCi_SNDlStop */
void *target_022438b4(int size, int align);                                          /* DWCi_HEAPlAllocEx */
void target_022438d8(void *pointer);                                                 /* DWCi_HEAPlFree_ */
void target_0224391c(void *block);                                                   /* DWCi_HEAPlFree2 */

/* task.c, input.c */
DwcUtilTask *target_02244b80(int list, void (*update)(), void *argument, int priority); /* DWCi_TSKlForm */
void target_02244ad0(int list);                                                      /* DWCi_TSKlAct */
void target_02244c20(DwcUtilTask *task, void (*update)());                           /* DWCi_TSKlChangeFunc */
void target_02244c28(int list, DwcUtilTask *task);                                   /* DWCi_TSKlDelete */
void target_02244c48(int list, DwcUtilTask *task);                                   /* DWCi_TSKlDeleteEx */
void target_02244c98(int list, int active);                                          /* DWCi_TSKlOperate */
void target_02243a0c(void);                                                          /* DWCi_IPTlRead */
int target_02243cbc(int keys);                                                       /* DWCi_IPTlCheckTrigger */
int target_02243cfc(int keys);                                                       /* DWCi_IPTlCheckRepeat */
int target_02243d3c(int keys);                                                       /* DWCi_IPTlCheckRelease */
int target_02243d7c(const void *rectangle);                                          /* DWCi_TPlCheck */
void target_0224349c(const DwcUtilPoint *position, const DwcUtilPoint *size, void *rectangle); /* DWCi_Coord2Rect */

/* effect.c, graphics.c */
int target_022429bc(int screen);                                                     /* DWCi_EFFlCheck */
void target_022429e0(int kind, int screen, int layers, int frames);                  /* DWCi_EFFlFade */
void target_02242be0(int frames);                                                    /* DWCi_EFFlWait */
void target_022434d0(int screen, int layers);                                        /* DWCi_GXlVisible */
void target_02243524(int screen, int layers);                                        /* DWCi_GXlInvisible */

/* button.c, focus.c, window.c, step.c, icon.c, anime.c */
int target_02229794(void);                                                           /* DWCi_BTNlGet */
void target_022297a8(int button);                                                    /* DWCi_BTNlSet */
void target_02229808(void);                                                          /* DWCi_BTNlEnable */
void target_02229820(void);                                                          /* DWCi_BTNlDisable */
void target_02229764(void);                                                          /* DWCi_BTNlEnd */
int target_022297dc(void);                                                           /* DWCi_BTNlIsEnd */
void target_0222a090(void);                                                          /* DWCi_FOCUSlEnd */
void target_0222a0a8(int pair, int left, int right, int y);                          /* DWCi_FOCUSlDisp */
void target_0222a254(void);                                                          /* DWCi_FOCUSlDelete */
void target_0223e494(int message, int layout, int fade, int slot, int value);        /* DWCi_WINlInitEx */
void target_0223e7c0(void);                                                          /* DWCi_WINlEnd */
int target_0223e804(void);                                                           /* DWCi_WINlGet */
int target_0223e818(void);                                                           /* DWCi_WINlIsInit */
void target_0223d7c8(void);                                                          /* DWCi_STEPlEnd */
int target_0223dcf0(void);                                                           /* DWCi_STEPlIsEnd */
int target_0223d8d0(void);                                                           /* DWCi_STEPlGet */
void target_0222a3ec(int kind);                                                      /* DWCi_ICONlInit */
void target_0222a4a4(void);                                                          /* DWCi_ICONlEnd */
void target_02229494(int kind);                                                      /* DWCi_ANIMElInitEx */
void target_02229564(void);                                                          /* DWCi_ANIMElEnd */

/* common.c, comment.c, headline.c, message.c */
char *target_02229e00(const void *path);                                             /* DWCi_Char */
void target_02229e60(const void *path, DwcUtilUpload upload);                        /* DWCi_CMNlLoadResource */
void target_02229ea0(int step);                                                      /* DWCi_CMNlStep */
void target_02229ef0(int layout);                                                    /* DWCi_CMNlButton */
void target_02229f28(int message);                                                   /* DWCi_CMNlMsgDraw */
int target_0222a058(void);                                                           /* DWCi_CMNlFontFlag */
int target_02229cf4(int message, int slot, int value);                               /* DWCi_COMMENTlDispEx */
void target_02229dc8(void);                                                          /* DWCi_COMMENTlDelete */
void target_0222a320(int headline);                                                  /* DWCi_HLlLoad */
void target_0222a37c(void);                                                          /* DWCi_HLlLoadSet */
void target_0222a30c(void);                                                          /* DWCi_HLlEnd */
void *target_0222e01c(DwcUtilMessageFile *file, int message);                        /* DWCi_MSGlGet */
void target_0222dff0(DwcUtilMessageFile *file);                                      /* DWCi_MSGlRelease */
void target_0222df84(void);                                                          /* DWCi_MSGlEnd */

/* archive.c, deque.c */
void *target_02241f84(const void *path, u32 *size, int align);                       /* DWCi_ARClReadEx */
void target_02242078(void *data);                                                    /* DWCi_ARClRelease */
void *target_02242854(int count, void *first, int size);                             /* DWCi_QUElFormEx */
void target_022428b0(void *stack, void *item);                                       /* DWCi_QUElPushBack */
void *target_02242908(void *stack);                                                  /* DWCi_QUElPopBack */

/* cell.c, cellinfo.c, obj.c, font.c, str.c */
void target_02242388(DwcUtilCells *cells);                                           /* DWCi_CELLlDelete */
DwcUtilSprite *target_02242408(DwcUtilCells *cells, int index);                      /* DWCi_CELLlGetObj */
void target_0224241c(DwcUtilCells *cells, int index, int effect, int parameter);     /* DWCi_CELLlSetEffect */
void target_02242540(DwcUtilCells *cells, int index, int x, int y);                  /* DWCi_CELLlSetPosition */
void target_02242630(DwcUtilCells *cells, int index, int priority);                  /* DWCi_CELLlSetPriority */
void target_02242718(int screen, int cell, DwcUtilSprite *sprite);                   /* DWCi_CEINlSet */
DwcUtilSprite *target_022427ac(int screen, int cell);                                /* DWCi_CEINlSetExObj */
DwcUtilCells *target_022427d8(int screen, int cell, int fromFront);                  /* DWCi_CEINlSetExCell */
void target_022426f0(int screen);                                                    /* DWCi_CEINlRelease */
void target_022443c0(DwcUtilSprite *sprite);                                         /* DWCi_OBJlDelete */
DwcUtilText *target_02242ec8(int screen, int font);                                  /* DWCi_FNTlFormBgEx */
void target_0224312c(int screen);                                                    /* DWCi_FNTlDeleteBgLcd */
void target_022433a8(DwcUtilText *text, int color);                                  /* DWCi_FNTlClear */
void target_022433bc(DwcUtilText *text, int x, int y, DwcUtilCells *cells, int priority); /* DWCi_FNTlDisp */
/* DWCi_FNTlDrawStringEx */
void target_0224323c(DwcUtilText *text, int x, int y,
                     int color, int width, const u16 *string, int font);
/* DWCi_FNTlDrawRect */
void target_022432e8(DwcUtilText *text, int x, int y, int width, int height,
                     int color, int flags, const void *string);
void target_02243454(DwcUtilText *text);                                             /* DWCi_FNTlRenewBg */
int target_022446c8(u16 *target, const char *source, int size);                      /* DWCi_STRlConvertStringAsciiToUnicode */

/* screen.c, scrollbar.c */
void target_0223b810(const void *tiles);                                             /* DWCi_SCREENlInit */
void target_0223b870(void);                                                          /* DWCi_SCREENlEnd */
void target_0223b89c(void);                                                          /* DWCi_SCREENlRenew */
void target_0223b9c8(const void *palette);                                           /* DWCi_SCREENlSetPalette */
void target_0223bb6c(void);                                                          /* DWCi_SBlEnable */
void target_0223bb84(void);                                                          /* DWCi_SBlDisable */
void target_0223bafc(void);                                                          /* DWCi_SBlEnd */

/* keyboard.c, keyboard10.c */
void target_0222a590(void);                                                          /* DWCi_KBlInit */
void target_0222a8f4(void);                                                          /* DWCi_KBlEnd */
int target_0222a928(void);                                                           /* DWCi_KBlGet */
void target_0222a93c(int enabled);                                                   /* DWCi_KBlSetErase */
void target_0222a950(int enabled);                                                   /* DWCi_KBlSetInput */
void target_0222c23c(void);                                                          /* DWCi_KB10lInit */
void target_0222c578(void);                                                          /* DWCi_KB10lEnd */
int target_0222c5ac(void);                                                           /* DWCi_KB10lGet */
void target_0222c5c0(int enabled);                                                   /* DWCi_KB10lSetErase */
void target_0222c5d4(int enabled);                                                   /* DWCi_KB10lSetInput */
void target_0222c5e8(int enabled);                                                   /* DWCi_KB10lSetShift */
int target_0222c5fc(void);                                                           /* DWCi_KB10lIsInit */

/* setting.c, search.c */
void target_02237858(int returnTo);                                                  /* DWCi_SetListReturn */
void target_0223c5c4(void);                                                          /* DWCi_SETTINGlEnd */
DwcUtilSettingsEdit *target_0223c5d8(void);                                          /* DWCi_SETTINGlGet */
DwcUtilSettings *target_0223cddc(void);                                              /* DWCi_SETTINGlGetMemMap */
int target_0223c9e4(int connection);                                                 /* DWCi_SETTINGlGetSetType */
void target_0223c5ec(int enabled);                                                   /* DWCi_SETTINGlSetIpAuto */
void target_0223c600(int enabled);                                                   /* DWCi_SETTINGlSetDnsAuto */
void target_0223cccc(const void *security);                                          /* DWCi_SETTINGlSetAoss */
void target_0223ce28(void);                                                          /* DWCi_SETTINGlEraseAll */
void target_0223c9fc(int connection);                                                /* DWCi_SETTINGlSetSetting */
void target_0223cadc(void);                                                          /* DWCi_SETTINGlSet */
void target_0223c0e8(void);                                                          /* DWCi_SEARCHlInit */
void target_0223c150(void);                                                          /* DWCi_SEARCHlBegin */
int target_0223c250(void);                                                           /* DWCi_SEARCHlStop */
void target_0223c11c(void);                                                          /* DWCi_SEARCHlEnd */
int target_0223c2ec(DwcUtilAccessPoint **entries);                                   /* DWCi_SEARCHlGetApInfo */

/* libaoss.c, rakuraku.c, usbap.c: setups at the push of a button */
void target_0222d790(void);                                                          /* DWCi_AOSSlInit */
void target_0222d8a0(int save);                                                      /* DWCi_AOSSlEnd */
void target_0222e4a0(void);                                                          /* DWCi_RAKUlInit */
void target_0222e50c(void);                                                          /* DWCi_RAKUlEnd */
int target_0222e530(void);                                                           /* DWCi_RAKUlGetState */
void target_0222e5ec(void);                                                          /* DWCi_RAKUlSetResult */
void target_0223df68(void);                                                          /* DWCi_USBAPlEnd */
void target_0223e04c(void (*callback)());                                            /* DWCi_USBAPlSetCallback */

/* move.c */
void target_0222e060(DwcUtilMoveCallback callback);                                  /* DWCi_MOVlInit */
void target_0222e14c(void);                                                          /* DWCi_MOVlEnd */
int target_0222e1a8(void);                                                           /* DWCi_MOVlIsEnd */
void target_0222e1c4(DwcUtilMoveCallback callback);                                  /* DWCi_MOVlChangeCallback */
void target_0222e1dc(void);                                                          /* DWCi_MOVlAdmitChild */

/* the scenes */
void target_0222e6fc(void);    /* DWCi_SceneInit: first, fades to the menu or the connections */
void target_0222e64c(void);    /* DWCi_SceneEnd: fades out, leaves */
void target_0222e98c(void);    /* DWCi_SceneMenu: menu: connections, options */
void target_0222f9c4(void);    /* DWCi_SceneOptMenu: options menu */
void target_0222f514(void);    /* DWCi_SceneOptInfo: console information */
void target_0222ef04(void);    /* DWCi_SceneOptErase: "erase all settings?" */
void target_0222f2e8(void);    /* DWCUtilInfoMenu_EraseSettings: erases, then power off */
void target_02230790(void);    /* DWCi_SceneOptMovConfirm1: "do you want to proceed?" */
void target_02230564(void);    /* DWCi_SceneOptMovConfirm: explains the transfer */
void target_02231424(void);    /* DWCi_SceneOptMovWait: waits for the other console */
void target_0223102c(void);    /* DWCi_SceneOptMovUser: "move to this console?" */
void target_022300dc(void);    /* DWCi_SceneOptMovComm: moving */
void target_02230354(void);    /* DWCi_SceneOptMovComplete: moved, then power off */
void target_02230cc4(void);    /* DWCi_SceneOptMovFailure: failed, again? */
void target_02230adc(void);    /* DWCi_SceneOptMovDisconnect: cancelled by the other console */
void target_02238e70(void);    /* DWCi_SceneSetSelectAp: the three connections */
void target_02239bb0(void);    /* DWCi_SceneSetSelectWay: the ways to set one up */
void target_0223898c(void);    /* DWCi_SceneSetSearch: searches access points */
void target_02231fac(void);    /* DWCi_SceneSetApList: those found */
void target_0223538c(void);    /* DWCUtilAddressSettings_Init: the list of settings */
void target_02233548(void);    /* DWCi_SceneSetEdit32: entry of SSID and key */
void target_02234088(void);    /* DWCi_SceneSetEditAddress: entry of the addresses */
void target_02237868(void);    /* DWCi_SceneSetListSave: saves */
void target_0223181c(void);    /* DWCi_SceneSetAossButton: AOSS, waits for the access point */
void target_02231db8(void);    /* DWCi_SceneSetAossComplete: AOSS worked */
void target_02238518(void);    /* DWCUtilTestStart_Init: Rakuraku, waits for the access point */
void target_02237aa8(void);    /* DWCi_SceneSetRakuButton: Rakuraku, second button press */
void target_02237ec0(void);    /* DWCi_SceneSetRakuButton1: Rakuraku, receives the settings */
void target_022382f0(void);    /* DWCi_SceneSetRakuComplete: Rakuraku worked */
void target_0223aa28(void);    /* DWCi_SceneSetTestConfirm: "test the connection" */
void target_0223a368(void);    /* DWCi_SceneSetTest: tests it */
void target_0223a7b4(void);    /* DWCi_SceneSetTestComplete: it worked */
void target_02234d50(void);    /* DWCi_SceneSetError: it did not, with the error code */
void target_0223ae88(void);    /* DWCi_SceneSetUsbReady: USB Connector, "ready?" */
void target_0223b234(void);    /* DWCi_SceneSetUsbReady1: USB Connector, looks for it */
void target_0223ac7c(void);    /* DWCi_SceneSetUsbComplete: USB Connector, registered */

/* Loaders for DWCi_CMNlLoadResource. */
void target_02091e44(const void *data, u32 offset, u32 size);                        /* GX_LoadBG2Char */
void target_02091ea4(const void *data, u32 offset, u32 size);                        /* GX_LoadBG3Char */
void target_02091c04(const void *data, u32 offset, u32 size);                        /* GX_LoadBG2Scr */
void target_02091c64(const void *data, u32 offset, u32 size);                        /* GX_LoadBG3Scr */
void target_020918d8(const void *data, u32 offset, u32 size);                        /* GX_LoadOBJPltt */
void target_0209182c(const void *data, u32 offset, u32 size);                        /* GX_LoadBGPltt */

#ifdef __cplusplus
}
#endif

#endif
