/* The record home screen (ov013, class CRTHome, files in Menu/RTH): the
 * screen of one record (song) between the record list and the music
 * editor. It has two pages, chosen with two tabs:
 *
 *   song page   the 24 patterns of the song in two rows of 12, with a
 *               playhead, play and rewind buttons, the elapsed time and
 *               the song length; the Make button opens the music editor
 *               (scene mode 17), and a Delete button asks to delete the
 *               song.
 *   title page  the record's title; its button opens the keyboard
 *               ("Name the record.").
 *
 * Under both pages are four buttons: Quit, Save, a button that calls scene
 * mode 25 (meaning unknown), and Ship. While gEditLock is
 * RECORD_HOME_EDIT_READ_ONLY ("Quit viewing record?") the Save, scene 25,
 * Ship, Delete and title buttons are hidden. Notes: the ov013 notes file (later
 * docs/game_menus.md).
 *
 * The scene object derives from SceneBase (wwdiy/scene.h); its members
 * come from the constructor (ConstructMusicArrangeScene) and the
 * destructors (DestructMusicArrangeScene, ...Deleting). The record shown
 * is the save manager's write record (data_021cb850, RecordFile of
 * wwdiy/record_player.h). Only fields that matched code uses are named;
 * the gaps are padding named after their start offset. RECORD_HOME_FIELD
 * checks each named field's offset when a source includes this header.
 * C and C++ compatible, plain C types only. */
#ifndef WWDIY_RECORD_HOME_H
#define WWDIY_RECORD_HOME_H
#include "wwdiy/menu_ui.h"
#include "wwdiy/record_player.h"
#include "wwdiy/save.h"

#define RECORD_HOME_CAT2(a, b) a##b
#define RECORD_HOME_CAT(a, b) RECORD_HOME_CAT2(a, b)
#define RECORD_HOME_FIELD(type, field, offset) \
    typedef char RECORD_HOME_CAT(record_home_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define RECORD_HOME_CHECK(condition) \
    typedef char RECORD_HOME_CAT(record_home_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Globals ---------------------------------------------------------------
 * The record shown is SaveManager.writeRecord (wwdiy/save.h), a RecordFile
 * (wwdiy/record_player.h). The code reaches it through gSaveManagerHigh or
 * through its own symbol, data_021cb850 (name proposed in the renames
 * file); sources keep the symbol the retail code uses. */
#define gSaveWriteRecord target_021cb850

/* gEditLock (wwdiy/music_editor.h, wwdiy/microgame_editor.h) as this
 * screen tests it. */
#define RECORD_HOME_EDIT_FREE 0
#define RECORD_HOME_EDIT_READ_ONLY 1   /* "Quit viewing record?"; editing buttons hidden */
/* 2: the title button is hidden when byte RECORD_HOME_LOCK_BYTE of the
 * record is set (ShowPreviewEntryAnimations); 2 also picks saving window style 11. */
#define RECORD_HOME_EDIT_2 2
/* 3: the header sprite is hidden, topSprites[3] shows animation 0x46 and
 * sub BG1 is turned off (InitPreviewSceneDisplay). */
#define RECORD_HOME_EDIT_3 3
#define RECORD_HOME_EDIT_LESSON 4      /* EDIT_SESSION_LESSON; RunSequence tests it */

/* A signed char member of the song read as an unsigned byte, as the retail
 * code reads them. Where the value is only tested against 0, a (u8) cast
 * still compiles to a signed load; this form gives the unsigned one. */
#define HOME_UBYTE(member) (*(unsigned char *)&(member))

/* CreationHeader.titleLock (wwdiy/save.h), read as above. */
#define RECORD_HOME_LOCK_BYTE 0xE9

/* Bytes of the global at data_0219f010 (layout unknown). */
#define HOME_SYSTEM_SOUND_ON 0xD0      /* the notes are previewed only while it is set */
/* Set while the song plays and while the saving window is open, cleared
 * when playback stops or the screen leaves; meaning unknown. */
#define HOME_SYSTEM_BUSY 0xD3
/* data_020ca010, probably the menu music player: ResetMenuSoundState(.., 16)
 * before the screen fades out. */
#define HOME_MUSIC_FADE_FRAMES 16

/* ---- Messages --------------------------------------------------------------
 * Bank 12 holds the prompt texts and bank 13 the help texts of the message
 * bar; the texts match MesgRTHW.bmg and MesgRTHB.bmg. A message id is
 * bank << 16 | index. */
#define RECORD_HOME_PROMPT_BANK 12
#define RECORD_HOME_HELP_BANK 13
#define RECORD_HOME_MSG_DELETE 0xC0000          /* "Delete this music?" */
#define RECORD_HOME_MSG_QUIT_EDITING 0xC0001    /* "Quit record editing?" */
#define RECORD_HOME_MSG_SAVE_AND_RETURN 0xC0002 /* "Save and return?" (not used by matched code) */
#define RECORD_HOME_MSG_DISCARD 0xC0003         /* "Your changes will not be saved. OK?" */
#define RECORD_HOME_MSG_QUIT_VIEWING 0xC0004    /* "Quit viewing record?" */
#define RECORD_HOME_MSG_SAVE 0xC0005            /* "Save?" */
#define RECORD_HOME_MSG_SHIP 0xC0006            /* "Ship it?" */
#define RECORD_HOME_MSG_NAME 0xC0007            /* "Name the record." */
#define RECORD_HOME_MSG_TITLE_HELP 0xD0000      /* "Change the record title. ..." */
#define RECORD_HOME_MSG_SONG_HELP 0xD0001       /* "Put phrases together to create a record. ..." */
/* The saving window's text, from bank 0 (MesgCommonW.bmg): "Saving
 * record!", or after half an hour (RECORD_HOME_BREAK_TIME frames of the
 * counter at data_021a2cd4 + 0x18) one of three break reminders
 * (PickRandomSceneVariant_021e20ac). */
#define RECORD_HOME_MSG_SAVING 1
#define RECORD_HOME_MSG_FIRST_BREAK 5
#define RECORD_HOME_BREAK_MESSAGES 3
#define RECORD_HOME_BREAK_TIME 108000   /* 30 * 60 * 60 */

/* ---- Callbacks -------------------------------------------------------------
 * The scene's handler table (data_ov013_021e3440): entries are copied with
 * the adjustment lowered by SCENE_CALLBACK_ADJUST (wwdiy/scene.h) and
 * stored in a control or passed to the prompt. Entry 4 is not a handler
 * but the two page background file names (RTHB0.NSCR, RTHB1.NSCR). */
#define gRecordHomeHandlers target_021e3440
enum RecordHomeHandler {
    HOME_HANDLER_HEADER_SHOWN = 0,    /* 021e1d04 StartAnimationAndSetFrame_021e1d04 */
    HOME_HANDLER_ASK_QUIT_EDITING = 1, /* 021e10ac SetupPrompt_021e10ac */
    HOME_HANDLER_NAME_CONFIRMED = 2,  /* 021e0ae0 CommitEditedSceneText_021e0ae0 */
    HOME_HANDLER_SAVED = 3,           /* 021e1a04 RestoreSaveDataBufferSlot1 */
    HOME_PAGE_BACKGROUND_FILES = 4,   /* not a handler */
    HOME_HANDLER_DELETE = 5,          /* 021e0a10 SetupPrompt_021e0a10, editButtons[1] */
    HOME_HANDLER_MAKE_6 = 6,          /* 021e08d8 ActivatePreviewPageButton, editButtons[0] */
    HOME_HANDLER_LEAVE_NOW = 7,       /* 021e13d8 ShowSaveRestorePrompt */
    HOME_HANDLER_LEAVE = 8,           /* 021e19b8 ExitSceneAndCommitSave_021e19b8 */
    HOME_HANDLER_NAME = 9,            /* 021e08d8, the title page's button */
    HOME_HANDLER_ASK_DISCARD = 10,    /* 021e1470 SetupPrompt_021e1470 */
    HOME_HANDLER_PLAY_11 = 11,        /* 021e0784 */
    HOME_HANDLER_SHIP = 12,           /* 021e05d0 SetupPrompt_021e05d0 */
    HOME_HANDLER_SAVE = 13,           /* 021e0430 ShowSceneConfirmation_021e0430 */
    HOME_HANDLER_OPEN_EDITOR = 14,    /* 021e1a84 ExitSceneToMode17 */
    HOME_HANDLER_KEYBOARD_CLOSED = 15, /* 021e0cf0 LoadPreviewScreenResources (not matched) */
    HOME_HANDLER_REWIND_16 = 16,      /* 021e06a0 ResetPreviewPlayback */
    HOME_HANDLER_PLAY_17 = 17,        /* 021e0784 */
    HOME_HANDLER_NAME_CANCELLED = 18, /* 021e0c78 UpdateSceneControls_021e0c78 */
    HOME_HANDLER_REWIND = 19,         /* 021e06a0, bars[HOME_BAR_REWIND] */
    HOME_HANDLER_GO_SHIP = 20,        /* 021e1a38 ExitSceneWithAnimationMode1 */
    HOME_HANDLER_LESSON_STEP = 21,    /* 021e1cf0 RunSequence, titleSprites[0] */
    HOME_HANDLER_PLAY = 22,           /* 021e0784, bars[HOME_BAR_PLAY] */
    HOME_HANDLER_NAME_DONE = 23,      /* 021e0b98 LoadPreviewScenePage (not matched) */
    HOME_HANDLER_SAVED_LEAVE = 24,    /* 021e1398 RestoreSaveDataAndExit */
    HOME_HANDLER_SAVE_AND_LEAVE = 25, /* 021e128c OpenSceneActionPrompt_021e128c */
    HOME_HANDLER_HEADER_SHOWN_26 = 26, /* 021e1d04 */
    HOME_HANDLER_MAKE = 27,           /* 021e08d8, makeButton */
    HOME_HANDLER_ASK_SAVE_28 = 28,    /* 021e116c ShowSceneStatePrompt_021e116c */
    HOME_HANDLER_QUIT = 29,           /* 021e0304 SetupPrompt_021e0304 */
    HOME_HANDLER_SCENE_25 = 30,       /* 021e0548 UpdateSceneControls_021e0548 */
    HOME_HANDLER_PAGE_TAB = 31,       /* 021e00a0 SetPanelModeAndRefresh (not matched) */
    HOME_HANDLER_DELETE_CONFIRMED = 32, /* 021e0dc0 func_ov013_021e0dc0 (not matched) */
    HOME_HANDLER_ASK_SAVE = 33,       /* 021e116c ShowSceneStatePrompt_021e116c */
    HOME_HANDLER_OPEN_KEYBOARD = 34,  /* 021e1af8 OpenSceneTextEditor_021e1af8 */
    HOME_HANDLER_PLAY_35 = 35,        /* 021e0784, set by the pause handler */
    HOME_HANDLER_PAUSE = 36,          /* 021e0828 ResetSceneControls_021e0828 */
    HOME_HANDLER_PLAY_37 = 37,        /* 021e0784, set by the rewind handler */
    HOME_HANDLER_SHIP_CONFIRMED = 38, /* 021e161c StartFadeSetCursorAndResetSound_021e161c */
    HOME_HANDLER_OPEN_SCENE_25 = 39,  /* 021e1ae4 SetSpriteFrame19 */
    HOME_HANDLER_SAVE_CONFIRMED = 40  /* 021e1544 OpenSceneActionPrompt_021e1544 */
};

/* Scene modes this screen goes to (the scene manager at SceneBase.manager).
 * RequestSceneMode keeps this screen on the manager's stack, so it comes
 * back; SetSpriteAnimation (0x02002288) replaces it; SetSceneDirtyFlag
 * returns to the screen below. */
#define RECORD_HOME_SCENE_MUSIC_EDITOR 17
#define RECORD_HOME_SCENE_25 25          /* meaning unknown */
#define RECORD_HOME_SCENE_SHIP 28        /* probably shipping: set after "Ship it?" */

/* The scene manager's fields this screen reads, from UpdateSceneStack
 * (0x020022d0): the modes of the screens below the current one (a stack of
 * `depth` entries) and the current mode. */
typedef struct RecordHomeManager {
    unsigned char pad0[0x4C];
    int stackModes[8];             /* 0x4C */
    int depth;                     /* 0x6C */
    int nextMode;                  /* 0x70 the argument of RequestSceneMode */
    int mode;                      /* 0x74 the current mode */
} RecordHomeManager;
RECORD_HOME_FIELD(RecordHomeManager, depth, 0x6C);
RECORD_HOME_FIELD(RecordHomeManager, mode, 0x74);

/* ---- Sprites ---------------------------------------------------------------
 * The 0x170-byte sprite control (MenuSprite in wwdiy/menu_ui.h), with the
 * fields of its image that this screen uses. */
typedef struct RecordHomeSprite {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char unknown18;       /* 0x18 set to 1 on scriptSprite */
    unsigned char pad19[0x20 - 0x19];
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[0x1C];    /* 0x24 its keyframe animation (UpdateAnimationTimer) */
    unsigned char pad40[0x58 - 0x40];
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback press;           /* 0x6C called when it is touched */
    unsigned char pad74[0xB4 - 0x74];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char padBC[0xC8 - 0xBC];
    /* 0xC8 the sprite image (SetSpriteAnimationIndex), up to 0x164. */
    unsigned char image[0xDE - 0xC8];
    unsigned char priority;        /* 0xDE probably a draw priority, as MusicWidget.priority */
    unsigned char imageDF[0x140 - 0xDF];
    short animation;               /* 0x140 the image's animation index */
    unsigned char image142[0x164 - 0x142];
    /* 0x164 OAM attribute 2: the tile, the priority and the palette. */
    unsigned short tile : 10;
    unsigned short objPriority : 2;
    unsigned short palette : 4;
    unsigned char pad166[0x170 - 0x166];
} RecordHomeSprite;
RECORD_HOME_FIELD(RecordHomeSprite, x, 0x14);
RECORD_HOME_FIELD(RecordHomeSprite, unknown18, 0x18);
RECORD_HOME_FIELD(RecordHomeSprite, flags, 0x20);
RECORD_HOME_FIELD(RecordHomeSprite, motion, 0x24);
RECORD_HOME_FIELD(RecordHomeSprite, receiver, 0x58);
RECORD_HOME_FIELD(RecordHomeSprite, press, 0x6C);
RECORD_HOME_FIELD(RecordHomeSprite, done, 0xB4);
RECORD_HOME_FIELD(RecordHomeSprite, image, 0xC8);
RECORD_HOME_FIELD(RecordHomeSprite, priority, 0xDE);
RECORD_HOME_FIELD(RecordHomeSprite, animation, 0x140);
RECORD_HOME_CHECK(sizeof(RecordHomeSprite) == 0x170);

/* A page tab: a 0x174-byte button (ConstructDerivedObject,
 * DestructWidget_020129c0). */
typedef struct RecordHomeTab {
    RecordHomeSprite sprite;
    unsigned char pad170[4];
} RecordHomeTab;
RECORD_HOME_CHECK(sizeof(RecordHomeTab) == 0x174);

/* The 0xE8-byte group in front of the tabs (InitCallbackWidget,
 * DestructWidgetBase_02012a18): `selected` is the tab chosen. */
typedef struct RecordHomeTabGroup {
    unsigned char head[0xD6];
    short selected;                /* 0xD6 */
    unsigned char padD8[0xE8 - 0xD8];
} RecordHomeTabGroup;
RECORD_HOME_CHECK(sizeof(RecordHomeTabGroup) == 0xE8);

/* The saving window (MenuPromptSprite, wwdiy/menu_ui.h), placed at (128, 108)
 * and opened by ConfigurePromptWindow_020386ec; the screen's frame update calls
 * IncrementCounter only while its state is 0. */

/* The screen fade (SceneFade, wwdiy/menu_ui.h): ShowControlWithParams(&fade,
 * 1, ...) fades in and (&fade, 2, ...) fades out, after which `done` runs. */
#define RECORD_HOME_FADE_IN 1
#define RECORD_HOME_FADE_OUT 2
#define RECORD_HOME_FADE_FRAMES 16

/* The lesson script's text box is a MenuMask (wwdiy/menu_ui.h). */

/* The lesson script (InitPromptSprite, DestructTextPanel): set up only
 * when CheckScriptSceneReady says a script runs; it gets pointers to the
 * scene's prompt parts. */
typedef struct RecordHomeScript {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0xD8 - 0x5C];
    unsigned short unknownD8;      /* 0xD8 0x200 at setup */
    unsigned char padDA[0x110 - 0xDA];
    void *windowFrame;             /* 0x110 RecordHome.windowFrame */
    void *promptList;              /* 0x114 SceneBase.promptList */
    void *fade;                    /* 0x118 RecordHome.fade */
    void *panel;                   /* 0x11C SceneBase.panel */
    void *sprite;                  /* 0x120 RecordHome.scriptSprite */
    void *text;                    /* 0x124 RecordHome.scriptText */
    unsigned char pad128[0x30C - 0x128];
} RecordHomeScript;
RECORD_HOME_FIELD(RecordHomeScript, unknownD8, 0xD8);
RECORD_HOME_FIELD(RecordHomeScript, windowFrame, 0x110);
RECORD_HOME_FIELD(RecordHomeScript, text, 0x124);
RECORD_HOME_CHECK(sizeof(RecordHomeScript) == 0x30C);

/* The scene's help text (SceneBase.helpText, wwdiy/scene.h); ResetScrollState
 * restarts it. */
#define RECORD_HOME_HELP(home) SCENE_HELP_TEXT(&(home)->base)

/* ---- Indexes and animations ------------------------------------------------ */
enum RecordHomePage {
    RECORD_HOME_PAGE_SONG = 0,
    RECORD_HOME_PAGE_TITLE = 1
};
#define RECORD_HOME_PAGES 2

/* menuButtons, left to right at y 180. */
enum RecordHomeMenuButton {
    HOME_BUTTON_QUIT = 0,
    HOME_BUTTON_SAVE = 1,
    HOME_BUTTON_SCENE_25 = 2,
    HOME_BUTTON_SHIP = 3
};
#define RECORD_HOME_MENU_BUTTONS 4

/* bars: a small bar per pattern at y 72, 8 pixels apart, then three more. */
#define HOME_BAR_24 24                 /* at (128, 72), animation 95; use unknown */
#define HOME_BAR_PLAY 25               /* play / pause */
#define HOME_BAR_REWIND 26
#define RECORD_HOME_BARS 27
/* Bar animations: a pattern with notes, a blank one, and both while it plays. */
#define HOME_BAR_FILLED 0x61
#define HOME_BAR_FILLED_PLAYING 0x62
#define HOME_BAR_BLANK 0x63
#define HOME_BAR_BLANK_PLAYING 0x64

/* topSprites. */
enum RecordHomeTopSprite {
    HOME_TOP_HEADER = 0,           /* slides in; animation 0x4A + page */
    HOME_TOP_TITLE = 2,            /* the record's title (DrawSpriteText_0203753c) */
    HOME_TOP_3 = 3,                /* entry animation SaveManager.pairSlot[1] (2 when read-only) */
    HOME_TOP_LOCK = 4,             /* entry animation gEditLock */
    HOME_TOP_GOAL = 5,             /* placed after the last pattern played */
    HOME_TOP_PLAYHEAD = 6,         /* moves with playback; bounces when notes play */
    HOME_TOP_MARKER = 7            /* moves with the playhead, 32 pixels lower */
};
#define RECORD_HOME_TOP_SPRITES 8
/* Playhead animations: stopped and playing, and with the song's option set. */
#define HOME_PLAYHEAD_STOPPED 76
#define HOME_PLAYHEAD_PLAYING 77
#define HOME_PLAYHEAD_OPTION_STOPPED 79
#define HOME_PLAYHEAD_OPTION_PLAYING 80
#define HOME_HEADER_ANIMATION 0x4A     /* + page */

/* timeDigits: minutes, tens and seconds of the time played and of the
 * song's length, animation HOME_DIGIT_ANIMATION + digit. */
#define HOME_TIME_ELAPSED 0
#define HOME_TIME_LENGTH 3
#define RECORD_HOME_TIME_DIGITS 6
#define HOME_DIGIT_ANIMATION 0xCA
#define HOME_DIGIT_BLANK 0xD4          /* shown for an empty song */

/* patternSprites: a label per pattern (highlighted while it plays), a
 * thumbnail per pattern, then the tempo and the option sign. Two rows of 12. */
#define HOME_PATTERN_LABELS 0
#define HOME_PATTERN_THUMBNAILS 24
#define HOME_PATTERN_TEMPO 50          /* animation HOME_TEMPO_ANIMATION + tempo */
#define HOME_PATTERN_OPTION 51         /* shown with HOME_OPTION_ANIMATION when song.option is set */
#define RECORD_HOME_PATTERN_SPRITES 52
#define HOME_THUMBNAIL_ANIMATION 0xAC  /* + pattern */
#define HOME_THUMBNAIL_BLANK 0xAA
#define HOME_TEMPO_ANIMATION 0x65
#define HOME_OPTION_ANIMATION 0x78

/* The timeline the playhead moves on: two rows of 12 patterns, 236 pixels
 * wide from x 10, the second row 72 pixels lower. */
#define HOME_ROW_PATTERNS 12
#define HOME_ROW_TIME (HOME_ROW_PATTERNS * MUSIC_PATTERN_TIME)
#define HOME_ROW_WIDTH 236
#define HOME_ROW_LEFT 10
#define HOME_ROW_HEIGHT 72
#define HOME_PLAYHEAD_Y 43
#define HOME_MARKER_Y 75

/* The arguments every prompt of this screen passes to SizePromptToText:
 * the first BG1 character of the text (SceneBase.textFirstTile), 1, the
 * open and close sounds (SceneBase.openSound, closeSound) and the padding
 * around the text in pixels. */
#define HOME_PROMPT_FIRST_TILE 0x200
#define HOME_PROMPT_OPEN_SOUND 11
#define HOME_PROMPT_CLOSE_SOUND 12
#define HOME_PROMPT_PADDING 20

#define HOME_SOUND_SAVING 88          /* on effectSound when the saving window opens */
#define HOME_SAVING_ANIMATION 196      /* the saving window's image */
/* SceneBase.widgets[0] byte 0x2C, bit 0 of which SetAnimationActive
 * writes: cleared when the keyboard closes. Addressed from the scene; the
 * form through &widgets[0] compiles differently. */
#define HOME_WIDGET_ACTIVE_BYTE 0x2C
#define HOME_WIDGET_ACTIVE_FLAGS(home)     (((unsigned char *)(home))[OFFSET_OF(SceneBase, widgets[0]) + HOME_WIDGET_ACTIVE_BYTE])

/* ---- The scene -------------------------------------------------------------
 * Each SceneList is followed by the sprites attached to it; each list is
 * shown or hidden as a whole (SetControlVisibility). */
typedef struct RecordHome {
    SceneBase base;
    SceneSpriteSet sprites;        /* 0x24C8 RTHO.NCER / RTHO.NANR */
    CanvasSurface windowImage;     /* 0x24D8 MBaseBWindow0.NCGR, the prompt window's characters */
    /* 0x2500 the prompt window frame (MBaseWindow1.NSCR), passed to
     * SizePromptToText; windowFrameAlt (MBaseWindow2.NSCR) frames the
     * delete prompt. 0x14-byte tilemaps (ConstructSceneControlBase). */
    unsigned char windowFrame[0x14];
    unsigned char windowFrameAlt[0x14]; /* 0x2514 */
    unsigned char pageBackgrounds[RECORD_HOME_PAGES][0x14]; /* 0x2528 RTHB0.NSCR, RTHB1.NSCR on main BG0 */
    MusicSound trackSounds[MUSIC_MELODIC_TRACKS]; /* 0x2550 plays a melodic note of each track */
    MusicSound rhythmSound;        /* 0x2570 plays the drum notes */
    MusicSound effectSound;        /* 0x2578 PlaySoundEffect */
    MusicSound sound2580;          /* 0x2580 */
    RecordHomeTabGroup pageTabGroup; /* 0x2588 its selection is the page */
    RecordHomeTab pageTabs[RECORD_HOME_PAGES]; /* 0x2670 */
    SceneList menuList;            /* 0x2958 */
    RecordHomeSprite menuButtons[RECORD_HOME_MENU_BUTTONS]; /* 0x2A30 enum RecordHomeMenuButton */
    SceneList barList;             /* 0x2FF0 song page */
    RecordHomeSprite bars[RECORD_HOME_BARS]; /* 0x30C8 MUSIC_PATTERNS bars, then HOME_BAR_* */
    SceneList titleList;           /* 0x5798 title page */
    RecordHomeSprite titleSprites[2]; /* 0x5870 [0] the title (DrawSpriteText_0203779c) */
    /* 0x5B50 song page while the song is blank: the Make button alone. */
    SceneList makeList;
    RecordHomeSprite makeButton;   /* 0x5C28 */
    /* 0x5D98 song page otherwise: [0] Make, [1] Delete. */
    SceneList editList;
    RecordHomeSprite editButtons[2]; /* 0x5E70 */
    SceneList nameList;            /* 0x6150 title page */
    RecordHomeSprite nameButton;   /* 0x6228 opens the keyboard */
    SceneList topList;             /* 0x6398 */
    RecordHomeSprite topSprites[RECORD_HOME_TOP_SPRITES]; /* 0x6470 enum RecordHomeTopSprite */
    SceneList timeList;            /* 0x6FF0 */
    RecordHomeSprite timeDigits[RECORD_HOME_TIME_DIGITS]; /* 0x70C8 */
    SceneList patternList;         /* 0x7968 */
    RecordHomeSprite patternSprites[RECORD_HOME_PATTERN_SPRITES]; /* 0x7A40 HOME_PATTERN_* */
    MenuPromptSprite savingWindow; /* 0xC500 */
    SceneFade fade;                /* 0xC690 */
    RecordHomeSprite scriptSprite; /* 0xC76C */
    MenuMask scriptText;           /* 0xC8DC */
    RecordHomeScript script;       /* 0xCCCC */
    Keyboard keyboard;             /* 0xCFD8 the title keyboard (wwdiy/menu_ui.h) */
    int page;                      /* 0x18624 enum RecordHomePage */
    unsigned char playing;         /* 0x18628 the song plays (UpdateMusicArrangementPlayback) */
    unsigned char pad18629[3];
    MusicTiming timing;            /* 0x1862C the playback position (wwdiy/music_editor.h) */
    unsigned char pad18648[0x1864C - 0x18648];
    /* 0x1864C the virtual base (ConstructResourceHandle, built first): its
     * vtable. The code finds it through vtable[-3]. */
    void *virtualBase;
} RecordHome;
RECORD_HOME_FIELD(RecordHome, sprites, 0x24C8);
RECORD_HOME_FIELD(RecordHome, windowImage, 0x24D8);
RECORD_HOME_FIELD(RecordHome, windowFrame, 0x2500);
RECORD_HOME_FIELD(RecordHome, windowFrameAlt, 0x2514);
RECORD_HOME_FIELD(RecordHome, pageBackgrounds, 0x2528);
RECORD_HOME_FIELD(RecordHome, trackSounds, 0x2550);
RECORD_HOME_FIELD(RecordHome, rhythmSound, 0x2570);
RECORD_HOME_FIELD(RecordHome, effectSound, 0x2578);
RECORD_HOME_FIELD(RecordHome, sound2580, 0x2580);
RECORD_HOME_FIELD(RecordHome, pageTabGroup, 0x2588);
RECORD_HOME_FIELD(RecordHome, pageTabGroup.selected, 0x265E);
RECORD_HOME_FIELD(RecordHome, pageTabs, 0x2670);
RECORD_HOME_FIELD(RecordHome, menuList, 0x2958);
RECORD_HOME_FIELD(RecordHome, menuButtons, 0x2A30);
RECORD_HOME_FIELD(RecordHome, barList, 0x2FF0);
RECORD_HOME_FIELD(RecordHome, bars, 0x30C8);
RECORD_HOME_FIELD(RecordHome, bars[HOME_BAR_PLAY], 0x54B8);
RECORD_HOME_FIELD(RecordHome, titleList, 0x5798);
RECORD_HOME_FIELD(RecordHome, titleSprites, 0x5870);
RECORD_HOME_FIELD(RecordHome, makeList, 0x5B50);
RECORD_HOME_FIELD(RecordHome, makeButton, 0x5C28);
RECORD_HOME_FIELD(RecordHome, editList, 0x5D98);
RECORD_HOME_FIELD(RecordHome, editButtons, 0x5E70);
RECORD_HOME_FIELD(RecordHome, nameList, 0x6150);
RECORD_HOME_FIELD(RecordHome, nameButton, 0x6228);
RECORD_HOME_FIELD(RecordHome, topList, 0x6398);
RECORD_HOME_FIELD(RecordHome, topSprites, 0x6470);
RECORD_HOME_FIELD(RecordHome, topSprites[HOME_TOP_PLAYHEAD], 0x6D10);
RECORD_HOME_FIELD(RecordHome, timeList, 0x6FF0);
RECORD_HOME_FIELD(RecordHome, timeDigits, 0x70C8);
RECORD_HOME_FIELD(RecordHome, patternList, 0x7968);
RECORD_HOME_FIELD(RecordHome, patternSprites, 0x7A40);
RECORD_HOME_FIELD(RecordHome, patternSprites[HOME_PATTERN_TEMPO].image, 0xC2E8);
RECORD_HOME_FIELD(RecordHome, savingWindow, 0xC500);
RECORD_HOME_FIELD(RecordHome, fade, 0xC690);
RECORD_HOME_FIELD(RecordHome, fade.done, 0xC744);
RECORD_HOME_FIELD(RecordHome, scriptSprite, 0xC76C);
RECORD_HOME_FIELD(RecordHome, scriptText, 0xC8DC);
RECORD_HOME_FIELD(RecordHome, script, 0xCCCC);
RECORD_HOME_FIELD(RecordHome, keyboard, 0xCFD8);
RECORD_HOME_FIELD(RecordHome, keyboard.randomText, 0x18620);
RECORD_HOME_FIELD(RecordHome, page, 0x18624);
RECORD_HOME_FIELD(RecordHome, playing, 0x18628);
RECORD_HOME_FIELD(RecordHome, timing, 0x1862C);
RECORD_HOME_FIELD(RecordHome, timing.step, 0x18638);
RECORD_HOME_FIELD(RecordHome, timing.position, 0x18640);
RECORD_HOME_FIELD(RecordHome, virtualBase, 0x1864C);
RECORD_HOME_FIELD(RecordHome, base.helpText, 0x22E4);

#endif
