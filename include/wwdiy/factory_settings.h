/* The settings screen of ov006, class CFactory (its RTTI name "8CFactory";
 * its files are in Menu/Factory, Fact*.N*). From one menu the player edits
 * the name and the brand (the label of their games, records and comics),
 * picks the sound mode, tests the microphone and erases all save data; a
 * sixth item, shown once a save flag is set, leaves for scene mode 32.
 * Field notes: the ov006 section of the menu notes (docs/game_menus.md).
 *
 * FactoryScene derives from SceneBase (wwdiy/scene.h); its own members
 * start at 0x24C8. The members come from the constructor
 * (ConstructOverlay06Scene) and the destructors; inside them only the
 * fields that matched code uses are named, and the gaps are padding named
 * after their start offset. FACTORY_FIELD checks each named field's offset
 * when a source includes this header. C and C++ compatible.
 *
 * The name entry uses the shared keyboard (Keyboard in wwdiy/menu_ui.h).
 * FactorySprite is MenuSprite of wwdiy/menu_ui.h with the fields this
 * screen uses; the fade and the prompt sprite are local types. */
#ifndef WWDIY_FACTORY_SETTINGS_H
#define WWDIY_FACTORY_SETTINGS_H
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

#define FACTORY_FIELD(type, field, offset) \
    typedef char SCENE_CAT(factory_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define FACTORY_CHECK(condition) \
    typedef char SCENE_CAT(factory_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Step callbacks ------------------------------------------------------
 * gFactorySteps (data_ov006_021e17a0, 40 entries): the scene's member
 * functions that buttons, the fade, the prompt and the text editor call.
 * A stored copy has the adjustment lowered by SCENE_CALLBACK_ADJUST (see
 * SceneCallback in wwdiy/scene.h). */
enum FactoryStep {
    FACTORY_STEP_RESTART = 0,           /* 021e0dc4 SetSpriteFieldA4Zero: after the erase */
    FACTORY_STEP_PRESS_MENU_ITEM = 1,   /* 021df664 InitProfileMenuScene (also 7, 16, 19, 23, 26) */
    FACTORY_STEP_OPEN_ITEM = 2,         /* 021df6c0 DispatchProfileSelection (also 9) */
    FACTORY_STEP_OPEN_BRAND = 3,        /* 021dfa3c ShowSceneTextEditorPrompt */
    FACTORY_STEP_PROMPT_SECOND = 4,     /* 02035f44, the prompt pair's second button (also 6) */
    FACTORY_STEP_PREVIEW_BRAND = 5,     /* 021e03f4 RefreshEditedTextLabels */
    FACTORY_STEP_CHECK_ERASE_DROP = 8,  /* 021e0940 CheckProfileDialAlignment */
    FACTORY_STEP_CANCEL_TEXT = 10,      /* 021e02d8 InitControlAnimAndPosition */
    FACTORY_STEP_ERASE_RESULT = 11,     /* 021e0ac0 ShowProfileMenuPrompt */
    FACTORY_STEP_ASK_ERASE_AGAIN = 12,  /* 021e0600 SetupPrompt_021e0600 */
    FACTORY_STEP_MIC_METER = 13,        /* 021e0174 UpdateAveragedSceneMeter */
    FACTORY_STEP_PRESS_SOUND = 14,      /* 021dff00 InitProfileSubScene (also 24) */
    FACTORY_STEP_CLOSE_PROMPT = 15,     /* 021e0ab4 HideTransferPromptControlsThunk_021e0ab4 */
    FACTORY_STEP_OPEN_SOUND = 17,       /* 021dfbfc OpenProfileSettings */
    FACTORY_STEP_OPEN_NAME = 18,        /* 021df89c OpenSceneTextInputPrompt */
    FACTORY_STEP_CONFIRM_TEXT = 20,     /* 021e0334 WriteEditedTextAndShowPromptState */
    FACTORY_STEP_PRESS_BACK = 21,       /* 021df690 OpenSceneAndActivate (also 32) */
    FACTORY_STEP_DROP_ERASE_PIECE = 22, /* 021e0894 UpdateAnimatedButtonPress */
    FACTORY_STEP_AFTER_ERASE = 25,      /* 021e0c5c DismissScenePanel */
    FACTORY_STEP_OPEN_ERASE_GAME = 27,  /* 021e06c4 OpenProfileDialPrompt */
    FACTORY_STEP_END = 28,              /* 021e0db4 FreeField10_021e0db4: SetSceneDirtyFlag */
    FACTORY_STEP_PRESS_BACK_MENU = 32,  /* 021df690 OpenSceneAndActivate, the menu's back button */
    /* 021df47c OpenProfileSelectionScreen, the menu, after each sub-screen: */
    FACTORY_STEP_MENU_AFTER_TEXT = 29,
    FACTORY_STEP_MENU_AFTER_CANCEL = 30,
    FACTORY_STEP_MENU_AFTER_MIC = 31,
    FACTORY_STEP_CLOSE_MIC = 33,        /* 021e023c CloseSceneMeterControl */
    FACTORY_STEP_MENU_AFTER_SOUND = 34,
    FACTORY_STEP_MENU_AFTER_SOUND_CANCEL = 35,
    FACTORY_STEP_CONFIRM_SOUND = 36,    /* 021dfe78 UpdateSceneControls_021dfe78 */
    FACTORY_STEP_CANCEL_SOUND = 37,     /* 021dfde4 OpenSceneMeterControl */
    FACTORY_STEP_LEAVE_MODE_32 = 38,    /* 021e0ce4 FinishProfileMenu */
    FACTORY_STEP_OPEN_MIC_TEST = 39     /* 021dff2c OpenProfileEntryScreen */
};
#define FACTORY_STEPS 40
#define gFactorySteps target_021e17a0      /* data_ov006_021e17a0 */
#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback gFactorySteps[];
#ifdef __cplusplus
}
#endif

/* The menu items (FactoryScene.menuItem, the menuItems sprites). */
enum FactoryMenuItem {
    FACTORY_ITEM_NAME = 0,             /* OpenSceneTextInputPrompt; hidden while unlockStage[0] is 0 */
    FACTORY_ITEM_BRAND = 1,            /* ShowSceneTextEditorPrompt; hidden while save byte 0x6B6 is 0 */
    FACTORY_ITEM_SOUND = 2,            /* OpenProfileSettings */
    FACTORY_ITEM_MIC_TEST = 3,         /* OpenProfileEntryScreen */
    FACTORY_ITEM_ERASE = 4,            /* SetupPrompt_021e053c: erase all data */
    FACTORY_ITEM_MODE_32 = 5           /* FinishProfileMenu; hidden while progressFlags[8] is 0 */
};
#define FACTORY_MENU_ITEMS 6
#define FACTORY_MENU_CURSOR 6          /* menuItems[6] marks the selected item */

/* Main BG3 is gMainBg3 of wwdiy/scene.h. */

/* ScreenSettings.layers bit of BG1 (wwdiy/scene.h names the others). */
#define FACTORY_LAYER_BG1 0x02

/* FactoryScene.buttons, from which screens show them and the press
 * handlers they get. */
enum FactoryButton {
    FACTORY_BUTTON_BACK = 0,           /* menu: FACTORY_STEP_PRESS_BACK, leaves the scene */
    FACTORY_BUTTON_CANCEL = 1,         /* sound screen: FACTORY_STEP_CANCEL_SOUND */
    FACTORY_BUTTON_MIC_BACK = 2,       /* microphone test: FACTORY_STEP_CLOSE_MIC */
    FACTORY_BUTTON_OK = 3              /* menu: FACTORY_STEP_OPEN_ITEM; sound screen:
                                        * FACTORY_STEP_CONFIRM_SOUND */
};
#define FACTORY_BUTTON_OK_Y 32         /* SetControlOffsetY of the OK button */

/* Messages of bank 24 (LoadMessageBank(gMessageBank, 24)). */
#define FACTORY_MESSAGE_BANK 24
#define FACTORY_MSG_BRAND_HELP 0x180000      /* message bar on the brand screen */
#define FACTORY_MSG_ITEM_HELP 0x180001       /* + FactoryMenuItem: message bar on the menu */
#define FACTORY_MSG_MIC_HELP 0x180007
#define FACTORY_MSG_NAME_HELP 0x180008
#define FACTORY_MSG_SOUND_HELP 0x180009      /* + sound mode */
#define FACTORY_MSG_ERASE_ASK 0x18000B
#define FACTORY_MSG_ERASE_ASK_AGAIN 0x18000C
#define FACTORY_MSG_ERASE_GAME 0x18000D      /* the prompt of the timing game */
#define FACTORY_MSG_ERASED 0x18000E
#define FACTORY_MSG_NOT_ERASED 0x18000F
#define FACTORY_MSG_BRAND_TITLE 0x180011     /* prompt text of the brand screen */
#define FACTORY_MSG_NAME_TITLE 0x180012      /* prompt text of the name screen */

/* Animations of titleSprites[2], the heading of each sub-screen. */
#define FACTORY_TITLE_NAME 0x21
#define FACTORY_TITLE_BRAND 0x22
#define FACTORY_TITLE_SOUND 0x23
#define FACTORY_TITLE_MIC 0x24

/* The microphone test: micHistory holds the last 8 levels; a level is 0
 * for the first 180 frames (micFrames), then 128 + (mic level >> 8). The
 * mean picks the meter animation 0-4 above these thresholds. */
#define FACTORY_MIC_HISTORY 8
#define FACTORY_MIC_SETTLE_FRAMES 180
#define FACTORY_MIC_BASE 128
#define FACTORY_MIC_LEVEL_1 150
#define FACTORY_MIC_LEVEL_2 162
#define FACTORY_MIC_LEVEL_3 176
#define FACTORY_MIC_LEVEL_4 197
#define FACTORY_MIC_VOLUME 50          /* SetMasterVolume while the test runs */
#define FACTORY_MENU_VOLUME 127        /* SetMasterVolume on the menu */

/* The erase timing game: eraseSprites[2] swings left and right around
 * FACTORY_ERASE_TARGET_X, eraseSprites[1] is launched with the button
 * eraseSprites[0]; a hit within FACTORY_ERASE_TOLERANCE pixels confirms
 * the erase. The animation of eraseSprites[2] then shows the result. */
#define FACTORY_ERASE_TARGET_X 128
#define FACTORY_ERASE_TOLERANCE 8
#define FACTORY_ERASE_SWING 25         /* pixels each way */
#define FACTORY_ERASE_DROP (-28)       /* eraseSprites[1] motion in y */
enum FactoryEraseResult {
    FACTORY_ERASE_MISS_LEFT = 1,       /* the piece is left of the target */
    FACTORY_ERASE_MISS_RIGHT = 2,
    FACTORY_ERASE_HIT = 3
};
#define FACTORY_SOUND_ERASE_HIT 329
#define FACTORY_SOUND_ERASE_MISS 330
#define FACTORY_SOUND_ERASED 88

/* The fade (ShowControlWithParams on FactoryScene.fade): mode 1 fades in,
 * mode 2 out; the third argument is the colour, the fourth the speed. */
#define FACTORY_FADE_IN 1
#define FACTORY_FADE_OUT 2
#define FACTORY_FADE_COLOR 16

/* Save data the screen reads, as offsets in SaveRecord (wwdiy/save.h). */
#define FACTORY_NAME_SIZE 19
#define FACTORY_SAVE_BRAND 0x28        /* SaveRecord.brand[19]: the brand */
#define FACTORY_SAVE_NAME 0x3B         /* SaveRecord.playerName[19]: the name */
/* Offsets from gSaveRecord2000 (gSaveManager + SAVE_RECORD_2000, wwdiy/save.h): */
#define FACTORY_SAVE_PROGRESS_8 (0x2B24 - SAVE_RECORD_2000) /* progressFlags[8]: 0 hides item 5;
                                                               * FinishProfileMenu moves 1 to 2 */
#define FACTORY_SAVE_FLAGS (0x2B2C - SAVE_RECORD_2000)      /* flags: SAVE_FLAG_SOUND_MODE */
#define FACTORY_SAVE_UNLOCK_0 (0x2C31 - SAVE_RECORD_2000)   /* unlockStage[0]: 0 hides the name item */

/* A 0x40-byte layout record: AttachSpriteWidgetToVector places each sprite
 * of an array by one record of a table (data_ov006_021e136c and others). */
typedef struct FactoryLayout {
    short unknown0;
    short x;                       /* 0x2 */
    short y;                       /* 0x4 */
    short unknown6;
    short animations[4];           /* 0x8 by state; CheckProfileDialAlignment reads [3] */
    unsigned char pad10[0x40 - 0x10];
} FactoryLayout;
FACTORY_CHECK(sizeof(FactoryLayout) == 0x40);

/* The menu sprites: the 0x170-byte sprite control (MenuSprite in
 * wwdiy/menu_ui.h), with the fields this screen uses: the layout record
 * and fields of the keyframe animation `motion`. */
typedef struct FactorySprite {
    void *vtable;
    const FactoryLayout *layout;   /* 0x04 its record of the layout table (AttachSpriteWidgetToVector) */
    unsigned char pad8[0x14 - 0x8];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE; SCENE_CONTROL_LOCKED on the selected
                                    *      menu item and on a pressed button */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 its keyframe animation, 0x1C bytes (StartWidgetMotionDefault) */
    unsigned char motionFlags;     /* 0x2C motion + 8; bit 1 set for the looping swing
                                    *      (OpenProfileDialPrompt) */
    unsigned char pad2D[0x38 - 0x2D];
    short motionX;                 /* 0x38 the motion's x and y (motion + 0x14, + 0x16) */
    short motionY;                 /* 0x3A */
    unsigned char pad3C[0x58 - 0x3C];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0x6C - 0x5C];
    SceneCallback press;           /* 0x6C press handler (scene, sprite) */
    unsigned char pad74[0xB4 - 0x74];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char id;              /* 0xBC the index passed to the press handlers */
    unsigned char padBD[0xC8 - 0xBD];
    unsigned char image[0xDE - 0xC8]; /* 0xC8 the sprite image (SetSpriteAnimationIndex) */
    unsigned char unknownDE;       /* 0xDE 0 when the erase game opens, 1 after a miss */
    unsigned char padDF[0x170 - 0xDF];
} FactorySprite;
FACTORY_FIELD(FactorySprite, x, 0x14);
FACTORY_FIELD(FactorySprite, flags, 0x20);
FACTORY_FIELD(FactorySprite, motion, 0x24);
FACTORY_FIELD(FactorySprite, motionFlags, 0x2C);
FACTORY_FIELD(FactorySprite, motionX, 0x38);
FACTORY_FIELD(FactorySprite, receiver, 0x58);
FACTORY_FIELD(FactorySprite, press, 0x6C);
FACTORY_FIELD(FactorySprite, done, 0xB4);
FACTORY_FIELD(FactorySprite, id, 0xBC);
FACTORY_FIELD(FactorySprite, image, 0xC8);
FACTORY_FIELD(FactorySprite, unknownDE, 0xDE);
FACTORY_CHECK(sizeof(FactorySprite) == sizeof(MenuSprite));

/* The screen fade (SceneFade, wwdiy/menu_ui.h): each sub-screen starts it
 * with FACTORY_FADE_IN and leaves with FACTORY_FADE_OUT, storing the next
 * step in `done`. */

/* The prompt sprite (MenuPromptSprite, wwdiy/menu_ui.h):
 * OpenSceneActionPrompt_021e0b70 shows animation 68 on it after the erase. */
#define FACTORY_ERASED_ANIMATION 68

/* The 0x1038-byte microphone input (ConstructWaveChannel, DestructMicInput;
 * MusicEditor's micInput in wwdiy/music_editor.h). */
typedef struct FactoryMicInput {
    unsigned char pad0[0x30];
    unsigned char pitchDetector[0xFC0 - 0x30]; /* 0x30 CallResetPitchDetector */
    int level;                     /* 0xFC0 probably the input level (UpdateMicPitchLevel) */
    unsigned char padFC4[0x1038 - 0xFC4];
} FactoryMicInput;
FACTORY_FIELD(FactoryMicInput, pitchDetector, 0x30);
FACTORY_FIELD(FactoryMicInput, level, 0xFC0);
FACTORY_CHECK(sizeof(FactoryMicInput) == 0x1038);

typedef struct FactoryScene {
    SceneBase base;                          /* 0x00000 */
    SceneSpriteSet sprites;                  /* 0x024C8 FactO.NCER and FactO.NANR */
    /* 0x024D8 MBaseBWindow0.NCGR: the prompt window's text image
     * (DrawPromptText). */
    CanvasSurface windowImage;
    /* 0x02500 MBaseWindow1.NSCR and MBaseWindow2.NSCR (ConstructSceneControlBase,
     * ReleaseTileBuffer): [1] is the frame of the prompt windows. */
    unsigned char windowFrames[2][0x14];
    SceneList menuList;                      /* 0x02528 */
    FactorySprite menuItems[7];              /* 0x02600 enum FactoryMenuItem, then the cursor */
    SceneList brandList;                     /* 0x03010 the brand screen */
    FactorySprite brandSprites[6];           /* 0x030E8 [3]-[5] the brand on games, records, comics */
    SceneList soundList;                     /* 0x03988 the sound screen */
    FactorySprite soundOptions[3];           /* 0x03A60 [0] and [1] the modes, [2] the cursor */
    SceneList micList;                       /* 0x03EB0 the microphone test */
    FactorySprite micMeter;                  /* 0x03F88 animation = level 0-4 */
    SceneList eraseList;                     /* 0x040F8 the erase timing game, in a prompt */
    FactorySprite eraseSprites[3];           /* 0x041D0 button, piece, swinging target */
    SceneList buttonList;                    /* 0x04620 */
    /* 0x046F8 enum FactoryButton */
    FactorySprite buttons[4];
    SceneList titleList;                     /* 0x04CB8 */
    FactorySprite titleSprites[3];           /* 0x04D90 [2] the heading (FACTORY_TITLE_*) */
    SceneWidget widget51E0;                  /* 0x051E0 */
    MenuPromptSprite promptSprite;           /* 0x052A8 */
    SceneFade fade;                          /* 0x05438 */
    /* 0x05514 the keyboard of the name and brand screens (ActivateSceneTextEditor). */
    Keyboard keyboard;
    char name[FACTORY_NAME_SIZE];            /* 0x10B60 SaveRecord + FACTORY_SAVE_NAME */
    char brand[FACTORY_NAME_SIZE];           /* 0x10B73 SaveRecord + FACTORY_SAVE_BRAND */
    unsigned char pad10B86[2];
    FactoryMicInput micInput;                /* 0x10B88 */
    int micHistory[FACTORY_MIC_HISTORY];     /* 0x11BC0 newest first */
    unsigned char savedSoundMode;            /* 0x11BE0 SAVE_FLAG_SOUND_MODE; the sound screen's OK sets it */
    unsigned char eraseConfirmed;            /* 0x11BE1 set when the timing game is won */
    unsigned char pad11BE2[2];
    int menuItem;                            /* 0x11BE4 enum FactoryMenuItem */
    int soundMode;                           /* 0x11BE8 0 or 1, as shown on the sound screen */
    /* 0x11BEC counted up every frame; reset while bit 1 of input byte 5
     * (data_021a2b3c) is set. */
    int micFrames;
    void *resourceVtable;                    /* 0x11BF0 third vtable (ConstructResourceHandle) */
} FactoryScene;
FACTORY_FIELD(FactoryScene, sprites, 0x24C8);
FACTORY_FIELD(FactoryScene, windowImage, 0x24D8);
FACTORY_FIELD(FactoryScene, windowFrames, 0x2500);
FACTORY_FIELD(FactoryScene, menuList, 0x2528);
FACTORY_FIELD(FactoryScene, menuItems, 0x2600);
FACTORY_FIELD(FactoryScene, menuItems[FACTORY_MENU_CURSOR], 0x2EA0);
FACTORY_FIELD(FactoryScene, brandList, 0x3010);
FACTORY_FIELD(FactoryScene, brandSprites, 0x30E8);
FACTORY_FIELD(FactoryScene, soundList, 0x3988);
FACTORY_FIELD(FactoryScene, soundOptions, 0x3A60);
FACTORY_FIELD(FactoryScene, micList, 0x3EB0);
FACTORY_FIELD(FactoryScene, micMeter, 0x3F88);
FACTORY_FIELD(FactoryScene, eraseList, 0x40F8);
FACTORY_FIELD(FactoryScene, eraseSprites, 0x41D0);
FACTORY_FIELD(FactoryScene, buttonList, 0x4620);
FACTORY_FIELD(FactoryScene, buttons, 0x46F8);
FACTORY_FIELD(FactoryScene, titleList, 0x4CB8);
FACTORY_FIELD(FactoryScene, titleSprites, 0x4D90);
FACTORY_FIELD(FactoryScene, widget51E0, 0x51E0);
FACTORY_FIELD(FactoryScene, promptSprite, 0x52A8);
FACTORY_FIELD(FactoryScene, fade, 0x5438);
FACTORY_FIELD(FactoryScene, keyboard, 0x5514);
FACTORY_FIELD(FactoryScene, name, 0x10B60);
FACTORY_FIELD(FactoryScene, brand, 0x10B73);
FACTORY_FIELD(FactoryScene, micInput, 0x10B88);
FACTORY_FIELD(FactoryScene, micHistory, 0x11BC0);
FACTORY_FIELD(FactoryScene, savedSoundMode, 0x11BE0);
FACTORY_FIELD(FactoryScene, eraseConfirmed, 0x11BE1);
FACTORY_FIELD(FactoryScene, menuItem, 0x11BE4);
FACTORY_FIELD(FactoryScene, soundMode, 0x11BE8);
FACTORY_FIELD(FactoryScene, micFrames, 0x11BEC);
FACTORY_FIELD(FactoryScene, resourceVtable, 0x11BF0);

#endif
