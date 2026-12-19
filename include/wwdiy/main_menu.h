/* The main menu (ov001, scene mode 2): the town map with five buildings,
 * reached from the title screen (ov000). The texts are banks 1
 * (MesgMainMenuW.bmg) and 2 (MesgMainMenuB.bmg); the graphics come from
 * Menu/MainMenu. The selected building is shown on the top screen as a
 * picture that scrolls in (sub BG1) with a sign below it, and a short
 * description is drawn next to it (sub BG2/BG3, which zoom when a building
 * is opened).
 *
 * On the first start (SaveRecord.flags without SAVE_FLAG_STARTED) the menu
 * asks whether the system date and time are right and then warns about
 * changing them; later starts warn when the date went back or the save
 * was last used on another console.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MAIN_MENU_FIELD checks each named field's
 * offset when a source includes this header. To add a field: split the pad
 * that covers its offset and add a check. C and C++ compatible; it
 * includes wwdiy/scene.h (and wwdiy/canvas.h through it) and wwdiy/menu_ui.h. */
#ifndef WWDIY_MAIN_MENU_H
#define WWDIY_MAIN_MENU_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"

#define MAIN_MENU_CAT2(a, b) a##b
#define MAIN_MENU_CAT(a, b) MAIN_MENU_CAT2(a, b)
#define MAIN_MENU_FIELD(type, field, offset) \
    typedef char MAIN_MENU_CAT(main_menu_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MAIN_MENU_CHECK(condition) \
    typedef char MAIN_MENU_CAT(main_menu_check_, __LINE__)[(condition) ? 1 : -1]

/* Scene modes (RequestSceneMode; the scene factory at 0x02026e10 and the
 * overlay loader at 0x02027794 map them to overlays). */
#define SCENE_MODE_TITLE 1             /* ov000 */
#define SCENE_MODE_MAIN_MENU 2         /* ov001 */
#define SCENE_MODE_SHOP 4              /* ov002 and ov029 */
#define SCENE_MODE_STUDIO 5            /* ov003 */
#define SCENE_MODE_COMPANY 6           /* ov004 */
#define SCENE_MODE_CENTER 7            /* ov005 */
#define SCENE_MODE_FACTORY 9           /* ov006 */

/* The buildings, in gMainMenuSelection and in SceneSprite.id of the
 * building buttons. The names are those of their files (MainMenuHouse.NSCR,
 * MesgHouseW.bmg, ...); the descriptions are bank 1 messages. */
enum MainMenuOption {
    MAIN_MENU_HOUSE = 0,    /* D.I.Y. Studio: make games (scene mode 5, ov003) */
    MAIN_MENU_SHOP = 1,     /* play games, read comics, listen to music (mode 4, ov002) */
    MAIN_MENU_CENTER = 2,   /* connect to Wii or DS systems, NinSoft Store (mode 7, ov005) */
    MAIN_MENU_COMPANY = 3,  /* WarioWare, Inc.: lessons, tips, jobs (mode 6, ov004) */
    MAIN_MENU_FACTORY = 4,  /* settings, credits, microphone test (mode 9, ov006) */
    MAIN_MENU_OPTIONS = 5
};

/* Messages: bank 1, MesgMainMenuW.bmg. */
#define MAIN_MENU_MESSAGE_BANK 1
#define MAIN_MENU_MESSAGE_BANK_B 2
#define MAIN_MENU_MESSAGE(index) (0x10000 + (index))
#define MAIN_MENU_MESSAGE_CENTER 0         /* descriptions 0-4: Center, Company, */
#define MAIN_MENU_MESSAGE_HOUSE 3          /* Factory, House, Shop */
#define MAIN_MENU_MESSAGE_DATE_CORRECT 5   /* "Is the current date/time of ... accurate?" */
#define MAIN_MENU_MESSAGE_DATE_WARNING 6   /* "-IMPORTANT!- This game uses the ... calendar" */
#define MAIN_MENU_MESSAGE_SET_DATE 7       /* "Please set the ... date/time. Tap OK to turn off" */
#define MAIN_MENU_MESSAGE_DATE_BEHIND 8    /* "set to a date older than that of the game" */
#define MAIN_MENU_MESSAGE_OTHER_SYSTEM 9   /* "different than the one last played on" */

/* Message arguments of MAIN_MENU_MESSAGE_DATE_CORRECT (SetMessageArg). */
#define MAIN_MENU_ARG_YEAR 6
#define MAIN_MENU_ARG_MONTH 7
#define MAIN_MENU_ARG_DAY 13
#define MAIN_MENU_ARG_HOUR 14
#define MAIN_MENU_ARG_MINUTE 15

/* The buttons (layout records at data_ov001_021e0c94). */
enum MainMenuButton {
    MAIN_MENU_BUTTON_BUILDING = 0,   /* 0-4: the buildings, one per MainMenuOption */
    MAIN_MENU_BUTTON_HIGHLIGHT = 5,  /* 5-9: their animations; animation 1 when selected */
    MAIN_MENU_BUTTON_CURSOR = 10,    /* moves to the selected building; its animation is the option */
    MAIN_MENU_BUTTONS = 11
};
/* The sign's sprite animation: MAIN_MENU_SIGN_ANIMATIONS[option]
 * (ShowMainMenuSign_data_021e035c: 0x30, 0x31, 0x33, 0x32, 0x34). */

/* The callback table data_ov001_021e0580 (21 entries). The entries hold
 * scene member functions; a stored copy has its adjustment lowered by
 * SCENE_CALLBACK_ADJUST. */
enum MainMenuCallback {
    MAIN_MENU_CALLBACK_SET_DATE = 0,       /* SetupPrompt_021dff7c */
    MAIN_MENU_CALLBACK_OPEN = 1,           /* OpenAvailableMenuOption */
    MAIN_MENU_CALLBACK_ENTER_OPTION = 2,   /* RequestSceneModeChange_021dfbe4 */
    MAIN_MENU_CALLBACK_SELECT = 3,         /* SwitchMenuOption (also 9, 15, 16, 17) */
    MAIN_MENU_CALLBACK_SCROLL_PICTURE = 4, /* LoadSceneTilesWithAnimation */
    MAIN_MENU_CALLBACK_BACK = 5,           /* ActivateButtonAndResetCursor_Ov001 */
    MAIN_MENU_CALLBACK_POWER_OFF = 6,      /* CallTerminateAndHalt */
    MAIN_MENU_CALLBACK_SHOW_SIGN = 7,      /* ShowBackgroundMessageForSelection */
    MAIN_MENU_CALLBACK_SHOW_SIGN_AGAIN = 8, /* the same, after a pending selection */
    MAIN_MENU_CALLBACK_DATE_WARNING = 10,  /* UpdateSceneControls_021dfec4 */
    MAIN_MENU_CALLBACK_ZOOM = 11,          /* ApplyMathOpField */
    MAIN_MENU_CALLBACK_SAVE = 12,          /* Call_0202c25c_021a2d24 */
    MAIN_MENU_CALLBACK_ASK_DATE = 13,      /* UpdateSceneControls_021e0080 */
    MAIN_MENU_CALLBACK_SET_DATE_2 = 14,    /* SetupPrompt_021dff7c */
    MAIN_MENU_CALLBACK_SCRIPT_MODE = 18,   /* ApplySceneSettingByte_021e0120 */
    MAIN_MENU_CALLBACK_LEAVE = 19,         /* FreeField10_021df9e4 */
    MAIN_MENU_CALLBACK_FADE_TO_OFF = 20,   /* InitControlAnimAndPosition_Ov001 */
    MAIN_MENU_CALLBACKS = 21
};

/* The prompt window's size and position as the menu passes them to
 * SizePromptToText (frame tilemap MainMenu.windowTilemap). */
#define MAIN_MENU_PROMPT_WIDTH 512
#define MAIN_MENU_PROMPT_ARGS 1, 11, 12, 20

/* The picture scroll (ScrollMainMenuPicture): sub BG1 scrolls by
 * pictureSpeed a frame; at MAIN_MENU_PICTURE_SWAP the new building's
 * picture is loaded, at MAIN_MENU_PICTURE_END the scroll ends. */
#define MAIN_MENU_PICTURE_SWAP 0x100
#define MAIN_MENU_PICTURE_END 0x200
#define MAIN_MENU_PICTURE_SPEED 0x20

/* The sub screen's BG2 and BG3 affine matrices (pa, pb, pc, pd, 20.12;
 * ZoomMainMenuPictures), probably: ScreenSettings 0x74 and 0x94, which
 * wwdiy/scene.h pads. Byte offsets from gScreens[SCREEN_SUB]. */
#define MAIN_MENU_BG2_MATRIX 0x74
#define MAIN_MENU_BG3_MATRIX 0x94

/* The step callback of a SceneSprite (offset 0x5C, as SceneList.step),
 * which wwdiy/scene.h pads. */
#define MAIN_MENU_SPRITE_STEP(sprite) (*(SceneCallback *)((unsigned char *)(sprite) + 0x5C))

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* A 0x14-byte tilemap (ConstructTilemap / DestructTilemap,
 * LoadScreenTilemap), as SceneBase.barTilemap. */
typedef struct MainMenuTilemap {
    unsigned char bytes[0x14];
} MainMenuTilemap;

/* The text panel (ConstructEventProc / DestructEventProc, 0x30C bytes). When
 * ResumeTutorialScript says so at set-up, the menu starts the scene's
 * script controls (SetUpSceneBalloon) with it; its done callback
 * then requests the scene mode of the button it was given
 * (MAIN_MENU_CALLBACK_SCRIPT_MODE). Probably the tutorial events. */
typedef struct MainMenuScriptPanel {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x058 */
    unsigned char pad5C[0x118 - 0x5C];
    SceneFade *fade;               /* 0x118 MainMenu.fade */
    void *panel;                   /* 0x11C SceneBase.panel */
    unsigned char pad120[0x2E8 - 0x120];
    SceneCallback done;            /* 0x2E8 */
    unsigned char pad2F0[0x30C - 0x2F0];
} MainMenuScriptPanel;
MAIN_MENU_FIELD(MainMenuScriptPanel, receiver, 0x58);
MAIN_MENU_FIELD(MainMenuScriptPanel, fade, 0x118);
MAIN_MENU_FIELD(MainMenuScriptPanel, done, 0x2E8);
MAIN_MENU_CHECK(sizeof(MainMenuScriptPanel) == 0x30C);

typedef struct MainMenu {
    SceneBase base;                /* 0x0000 */
    /* 0x24C8 the files of the menu's sprites (MainMenuO_00.NCER, .NANR). */
    SceneSpriteSet sprites;
    /* 0x24D8 the buildings' pictures for the top screen, one per option
     * (character files SetUpMainMenu_data_021e0628, LoadCanvasCharFileWithFormat). */
    CanvasSurface pictures[MAIN_MENU_OPTIONS];
    /* 0x25A0 their tilemaps (SetUpMainMenu_data_021e063c). */
    MainMenuTilemap pictureTilemaps[MAIN_MENU_OPTIONS];
    MainMenuTilemap signTilemap;   /* 0x2604 MainMenuSignBoard.NSCR */
    MainMenuTilemap windowTilemap; /* 0x2618 MBaseWindow2.NSCR, the prompt's frame */
    unsigned char sounds[2][8];    /* 0x262C sound handles */
    SceneList buttonList;          /* 0x263C */
    SceneSprite buttons[MAIN_MENU_BUTTONS]; /* 0x2714 enum MainMenuButton */
    SceneList list36E4;            /* 0x36E4 (SetUpMainMenu_data_021e03f0) */
    SceneSprite sprites37BC[2];
    SceneList list3A9C;            /* 0x3A9C (data_ov001_021e0994) */
    SceneSprite sprites3B74[2];
    SceneList signList;            /* 0x3E54 (SetUpMainMenu_data_021e03b0) */
    /* 0x3F2C the sign under the picture: it slides in when a building is
     * selected (its animation ends with MAIN_MENU_CALLBACK_SHOW_SIGN), its
     * sprite animation names the building, and the sub screen's BG0
     * scrolls with it (UpdateMainMenuScene). */
    SceneSprite sign[1];
    SceneFade fade;                /* 0x409C */
    MainMenuScriptPanel scriptPanel; /* 0x4178 */
    /* 0x4484 set once the picture scroll has loaded the new picture
     * (halfway). */
    unsigned char pictureLoaded;
    unsigned char pad4485[3];
    int pictureFrames;             /* 0x4488 frames of the picture scroll */
    /* 0x448C and 0x4490 the zoom of the sub screen's BG2 and BG3
     * (ZoomMainMenuPictures; 20.12, 0x13E0 and 0x1000 at construction): each
     * grows by 0x800 - zoomStep * 0x80 a frame while a building opens. */
    int zoomBg2;
    int zoomBg3;
    int zoomStep;                  /* 0x4494 */
    /* 0x4498 the building selected while the picture scroll was in its
     * second half, -1 none: the scroll then runs again for it. */
    int pendingSelection;
    int previousSelection;         /* 0x449C the selection before the last change */
    int pictureSpeed;              /* 0x44A0 sub BG1 scroll a frame */
    /* 0x44A4 the scene's virtual base (ConstructTask); its field
     * +0x1C (MAIN_MENU_VIRTUAL_BASE_TIME, probably the frame time) goes to
     * the control's slot 3. */
    void *virtualBaseVtable;
    unsigned char virtualBase[0x44C8 - 0x44A8];
} MainMenu;
MAIN_MENU_FIELD(MainMenu, sprites, 0x24C8);
MAIN_MENU_FIELD(MainMenu, pictures, 0x24D8);
MAIN_MENU_FIELD(MainMenu, pictureTilemaps, 0x25A0);
MAIN_MENU_FIELD(MainMenu, signTilemap, 0x2604);
MAIN_MENU_FIELD(MainMenu, windowTilemap, 0x2618);
MAIN_MENU_FIELD(MainMenu, sounds, 0x262C);
MAIN_MENU_FIELD(MainMenu, buttonList, 0x263C);
MAIN_MENU_FIELD(MainMenu, buttons, 0x2714);
MAIN_MENU_FIELD(MainMenu, buttons[MAIN_MENU_BUTTON_CURSOR], 0x3574);
MAIN_MENU_FIELD(MainMenu, list36E4, 0x36E4);
MAIN_MENU_FIELD(MainMenu, list3A9C, 0x3A9C);
MAIN_MENU_FIELD(MainMenu, signList, 0x3E54);
MAIN_MENU_FIELD(MainMenu, sign, 0x3F2C);
MAIN_MENU_FIELD(MainMenu, fade, 0x409C);
MAIN_MENU_FIELD(MainMenu, fade.step, 0x40F8);
MAIN_MENU_FIELD(MainMenu, fade.done, 0x4150);
MAIN_MENU_FIELD(MainMenu, scriptPanel, 0x4178);
MAIN_MENU_FIELD(MainMenu, pictureLoaded, 0x4484);
MAIN_MENU_FIELD(MainMenu, zoomBg2, 0x448C);
MAIN_MENU_FIELD(MainMenu, pendingSelection, 0x4498);
MAIN_MENU_FIELD(MainMenu, pictureSpeed, 0x44A0);
MAIN_MENU_FIELD(MainMenu, virtualBaseVtable, 0x44A4);
MAIN_MENU_CHECK(sizeof(MainMenu) == 0x44C8);
#define MAIN_MENU_VIRTUAL_BASE_TIME 0x1C
#define MAIN_MENU_NO_SELECTION (-1)

/* Globals. */
#define gMainMenuSelection target_021a2b88  /* data_021a2b88: enum MainMenuOption */
#define gMainMenuCallbacks target_021e0580  /* data_ov001_021e0580 */
/* OpenMainMenuBuilding_bss_021a5840 = gSaveManager + 0x2B1C, SaveRecord.progressFlags: a
 * building can be opened while its byte is set. data_ov001_021e037c maps
 * an option to its byte ({1, 0, 3, 2, 4}). */
#define gBuildingOpen target_021a5840
#define gMainMenuOpenFlag target_021e037c
/* DrawMainMenuDescription_data_021e0368: the description message of each option. */
#define gMainMenuDescriptions target_021e0368
/* ShowMainMenuSign_data_021e035c: the sign's sprite animation of each option. */
#define gMainMenuSignAnimations target_021e035c

#endif
