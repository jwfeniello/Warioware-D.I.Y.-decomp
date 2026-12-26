/* The microgame maker's hub screen (ov012): the screen a microgame is made
 * from. Four tabs (MicrogameMaker.tabGroup, enum MakerTab) choose what to
 * work on, and each shows a preview and opens an editor
 * (OpenMakerPartEditor):
 *
 *   MAKER_TAB_ART       the background (scene 11, the paint screen) or one
 *                       of the 15 objects (scene 14, the object screen), with
 *                       the free art capacity and the object's animations
 *   MAKER_TAB_MUSIC     the song (scene 12, the music editor), with an
 *                       overview of the notes and a preview player
 *   MAKER_TAB_ASSEMBLY  the AI (scene 13, the ov019 rule editor) and the
 *                       command text
 *   MAKER_TAB_INFO      the game's title (CreationHeader + 0x1C) and its
 *                       length (short or long)
 *
 * The buttons above the tabs quit, save, test play (scene 0x13,
 * StartMakerTestPlay, gPlayMode 3) and ship (scene 0x1C). The
 * background, an object or the song can also be imported from another
 * game: the hub opens scene 4 to choose the game (OpenMakerImportSource),
 * comes back with it in workBuffers[0] and shows that game until the part
 * is chosen (gMakerImporting). The message texts quoted below are from
 * bank 10 (MesgGTHW.bmg) and bank 11 (MesgGTHB.bmg, the help bar).
 * Field notes: the ov012 notes of the readability pass (docs/game_menus.md).
 *
 * The scene derives from SceneBase (wwdiy/scene.h). Its members come from
 * ConstructMicrogameMaker and DestructMicrogameMaker, which build and
 * free every member array; the arrays tile the object without gaps, so the
 * header lists every member. Members whose use is not known keep their
 * offset in the name (sound2864, scriptSprite). Inside the member classes
 * only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MAKER_FIELD checks each named field's offset
 * when a source includes this header, so a wrong pad size fails to compile
 * instead of shifting every field after it.
 *
 * The member classes are the shared control classes of the main binary.
 * MakerWidget is the sprite control (MenuSprite in wwdiy/menu_ui.h,
 * GraphicsWidget in wwdiy/graphics_editor.h); this view names the fields
 * ov012 uses. The other Maker* types have no shared declaration yet.
 * C and C++ compatible, plain C types only. */
#ifndef WWDIY_MICROGAME_MAKER_H
#define WWDIY_MICROGAME_MAKER_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"

#define MAKER_CAT2(a, b) a##b
#define MAKER_CAT(a, b) MAKER_CAT2(a, b)
#define MAKER_FIELD(type, field, offset) \
    typedef char MAKER_CAT(maker_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MAKER_CHECK(condition) \
    typedef char MAKER_CAT(maker_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Session globals (main binary) -------------------------------------
 * What the hub shows survives the trips to the editors in these globals.
 * The names are proposals (renames file of the readability pass). */
/* data_021a2cb0: the tab shown, enum MakerTab (SelectMakerTab
 * stores tabGroup.selected into it; the setup selects it again). */
#define gMakerTab target_021a2cb0
/* data_021a2ca8: the art item: 0 the background, 1-15 object item - 1
 * (OpenMakerPartEditor; the art buttons' ids). */
#define gMakerArtItem target_021a2ca8
/* data_021a2c98: the object of the art item, gMakerArtItem - 1. */
#define gMakerObject target_021a2c98
/* data_021a2ca4: the item chosen on the assembly tab: 0 the AI, 1 the
 * command text (help text 0xB0000 + item). */
#define gMakerAssemblyItem target_021a2ca4
/* data_021a2bd4: the item chosen on the info tab: 0 the title, 1 the
 * length (help text 0xB0007 + item). */
#define gMakerInfoItem target_021a2bd4
#define MAKER_INFO_TITLE 0
#define MAKER_INFO_LENGTH 1
/* data_021a2cb4: the icon of the tab and item shown (ChooseMakerItemIcon:
 * 1/2 background/object, 3 music, 4 + assembly item, 7/8 info items); the
 * icon sprite shows animation 0x80 + it (ShowMakerItemIcon). */
#define gMakerItemIcon target_021a2cb4
/* data_021a2b66: set while a part is imported from another game: the
 * import button (PressMakerImportButton) sets it before scene 4
 * opens; ResumeMicrogameMaker finds the chosen game in workBuffers[0] and
 * the import functions (ImportMakerObject, ImportMakerBackground)
 * clear it. The same kind of flag as gComicImporting (wwdiy/comic_home.h). */
#define gMakerImporting target_021a2b66
/* While a part is imported the game shown (MAKER_GAME_SYMBOL) is the other
 * game, in workBuffers[0], and the game being edited waits in
 * workBuffers[1]; the capacity checks read it there. Both buffers are
 * linked as symbols of their own. */
#define gMakerImportSource target_021a5d24  /* gSaveManager.workBuffers[0] */
#define gMakerWorkGame target_021b5d24      /* gSaveManager.workBuffers[1] */

/* The microgame being edited: SaveManagerHigh.writeRecord (wwdiy/save.h),
 * data_021cb850. The sources reach it either through gSaveManagerHigh + 0xB2C
 * or through this symbol; each keeps the one the retail code loads. */
#define MAKER_GAME_SYMBOL target_021cb850
#define MAKER_GAME_OFFSET 0xB2C    /* gSaveManagerHigh + 0xB2C */
/* Inside the game: its song (a MusicSong of wwdiy/music.h at
 * GAME_TIMER_SETTING of wwdiy/microgame.h) has one pattern, which starts
 * 7 bytes in (MUSIC_SONG_PATTERNS_OFFSET). */
#define MAKER_GAME_SONG 0xB95A
#define MAKER_GAME_PATTERN 0xB961
/* The game length byte (GAME_LENGTH_SETTING): 0 short, 1 long. A long
 * game plays its pattern twice. */
#define MAKER_GAME_LENGTH 0xE605
#define MAKER_LENGTH_SHORT 0
#define MAKER_LENGTH_LONG 1
/* Lock bytes of the game (the hub's Is*Locked functions): under
 * MAKER_EDIT_2 and MAKER_EDIT_LESSON a part is locked while its byte is
 * set. The rules' byte is GAME_LOCKED of wwdiy/microgame.h. */
#define MAKER_LOCK_TITLE 0xE9          /* in the CreationHeader, as for comics */
#define MAKER_LOCK_BACKGROUND 0x3100
#define MAKER_LOCK_OBJECTS 0xB8FC      /* + object */
#define MAKER_LOCK_SONG 0xBA70
#define MAKER_LOCK_RULES 0xE615
#define MAKER_LOCK_COMMAND 0xE616
#define MAKER_LOCK_LENGTH 0xE618
/* The game's title: CreationHeader + 0x1C, ended by a 0 at + 0x34. */
#define MAKER_TITLE_TEXT 0x1C
#define MAKER_TITLE_END 0x34

/* gEditLock (data_021a2c24) as the hub tests it (MUSIC_EDIT_* in
 * wwdiy/music_editor.h, EDIT_SESSION_* in wwdiy/microgame_editor.h). */
#define MAKER_EDIT_FREE 0
#define MAKER_EDIT_READ_ONLY 1     /* "Quit viewing this game?"; editing buttons hidden */
#define MAKER_EDIT_2 2             /* parts locked by their lock byte; no copy button */
#define MAKER_EDIT_3 3             /* nothing locked; meaning unknown */
#define MAKER_EDIT_LESSON 4        /* as MAKER_EDIT_2 */

/* Values of the item icon (gMakerItemIcon). */
#define MAKER_ICON_BACKGROUND 1
#define MAKER_ICON_OBJECT 2
#define MAKER_ICON_MUSIC 3
#define MAKER_ICON_ASSEMBLY 4      /* + gMakerAssemblyItem */
#define MAKER_ICON_INFO 7          /* + gMakerInfoItem */
#define MAKER_ICON_ANIMATION 0x80  /* sprite animation of icon 0 */

/* The tabs (tabGroup.selected). */
enum MakerTab {
    MAKER_TAB_ART = 0,
    MAKER_TAB_MUSIC = 1,
    MAKER_TAB_ASSEMBLY = 2,
    MAKER_TAB_INFO = 3,
    MAKER_TABS = 4
};

/* The scene modes the hub requests (RequestSceneMode). */
/* Scene 4 (ov002) opened to choose the game a part is imported from
 * (OpenMakerImportSource, ReopenMakerImportSource). */
#define MAKER_SCENE_IMPORT 4
#define MAKER_SCENE_PAINT 11       /* the background */
#define MAKER_SCENE_MUSIC 12
#define MAKER_SCENE_ASSEMBLY 13
#define MAKER_SCENE_OBJECT 14
#define MAKER_SCENE_TEST_PLAY 0x13
#define MAKER_SCENE_SHIP 0x1C      /* after "Ship it?" (OpenShipScreenForGame) */

/* Art items: 0 is the background, 1-15 the objects. */
#define MAKER_ART_BACKGROUND 0
#define MAKER_OBJECTS 15
#define MAKER_NO_ITEM (-1)         /* copySourceItem when no copy runs */

/* Sound effects played on MicrogameMaker.sound (PlaySoundEffect). */
#define MAKER_SOUND_ERROR 3        /* a refused choice, before an error prompt */
#define MAKER_SOUND_TEXT_DONE 8    /* a name committed (CommitEditorTextField) */
#define MAKER_SOUND_TAB 13         /* PlaySoundAndRefreshCreationMode */
#define MAKER_SOUND_SELECT 14      /* another art item, length option or object to import */
#define MAKER_SOUND_IMPORTED 0x23  /* a part was imported */
#define MAKER_SOUND_CLEARED 0x24   /* ResetCreationModeScene */
#define MAKER_SOUND_COUNT 39       /* the import's capacity count, every other block */
#define MAKER_SOUND_SAVE 88        /* the saving window opens */
#define MAKER_SOUND_GIMME 0xF1     /* an animation marked for the import */
#define MAKER_SOUND_NAH 0xF2       /* an animation left out of the import */

/* Message ids (GetMessageString) of the prompts drawn with
 * DrawPromptTextLayer and SizePromptToText: bank 10, MesgGTHW.bmg.
 * "Points" are the free art capacity (GetFreeObjectTileCount). */
#define MAKER_MSG_IMPORT_BACKGROUND 0xA0000 /* "Import the background from <game>?" */
#define MAKER_MSG_IMPORT_OBJECT 0xA0001     /* "Import <object> from <game>?" */
#define MAKER_MSG_NO_IMPORT_SPACE 0xA0002   /* "You don't have enough points to import objects!" */
#define MAKER_MSG_IMPORTED_BACKGROUND 0xA0003
#define MAKER_MSG_IMPORTED_OBJECT 0xA0004
#define MAKER_MSG_IMPORTED_PHRASE 0xA0005   /* the song's pattern is a "phrase" */
#define MAKER_MSG_COPY_TOO_BIG 0xA0007     /* "... not enough points to make a copy of this object!" */
#define MAKER_MSG_COPY_HAS_RULES 0xA0008   /* "Do you also want to copy the AI for this object?" */
#define MAKER_MSG_QUIT_EDITING 0xA0011     /* "Quit editing this game?" */
#define MAKER_MSG_DISCARD 0xA0012          /* "Any changes you've made won't be saved. Is that OK?" */
#define MAKER_MSG_QUIT_VIEWING 0xA0013     /* "Quit viewing this game?" (MAKER_EDIT_READ_ONLY) */
#define MAKER_MSG_NAME_TAKEN 0xA0014
#define MAKER_MSG_SAVE 0xA0015             /* "Save?" */
#define MAKER_MSG_SHIP 0xA0016             /* "Ship it?" */
#define MAKER_MSG_PICK_ANIMATIONS 0xA0017  /* "Which of these do you want?" */
#define MAKER_MSG_PICK_IMPORT 0xA0018      /* "Import which object?" */
#define MAKER_MSG_PICK_COPY_TARGET 0xA0019 /* "Copy to where?" */
#define MAKER_MSG_GAME_TITLE 0xA001A       /* "Name the game." */
#define MAKER_MSG_OBJECT_NAME 0xA001B      /* "Name the object." */
#define MAKER_MSG_COMMAND 0xA001C          /* "Input a command message." */
#define MAKER_MSG_HELP_TEXT 0xB0000        /* help bar texts (bank 11), see UpdateCreationModeTabText */
#define MAKER_MSG_HELP_GIMME 0xB0002       /* "Tap any art you don't need so it displays "Nah." ..." */

/* The scene's callback table, data_021ecd00 (gMakerCallbacks): member
 * functions of the scene, stored with the adjustment lowered by
 * SCENE_CALLBACK_ADJUST (scene.h). */
#define gMakerCallbacks target_021ecd00
#define MAKER_CALLBACKS 142
/* Entries of gMakerCallbacks (142, data_ov012_021ecd00; several functions
 * have more than one entry). __sinit_ov012_021ec558 also copies entries
 * into the widget layout tables as the buttons' press handlers. The
 * entries the hub's sources name, with the function each holds: */
enum MakerCallback {
    MAKER_CB_IMPORT_TO_SOURCE_A = 4,       /* 021e4bd0 StartFadeAndSetCursor_021e4bd0 */
    MAKER_CB_SAVE_AND_QUIT = 8,            /* 021e63e0 OpenSceneModePrompt_021e63e0 */
    MAKER_CB_ASK_IMPORT_OBJECT = 19,       /* 021e51d0: "Import <object> from <game>?" */
    MAKER_CB_QUIT = 23,                    /* 021e6b58 CloseMicrogameMaker */
    MAKER_CB_REDRAW_COST = 25,             /* 021e68d8 RedrawObjectCostStep */
    MAKER_CB_QUIT_WITHOUT_SAVING = 26,     /* 021e662c ResetCursorAndCheckStack */
    MAKER_CB_ASK_DISCARD = 28,             /* 021e6554 SetupPrompt_021e6554 */
    MAKER_CB_QUIT_CONFIRMED = 30,          /* 021e62bc ShowSceneStatePrompt_021e62bc */
    MAKER_CB_COPY_STEP = 31,               /* 021e34b8 (also 77 and 138) */
    MAKER_CB_PICK_OTHER_SOURCE = 33,       /* 021e6e4c HandleCreationSceneModeRequest */
    MAKER_CB_COUNT_IMPORT = 40,            /* 021e5ff8 AnimateSelectedSlotCapacity */
    MAKER_CB_DRAW_IMPORT_COUNT = 41,       /* 021e5efc DrawObjectTileUsageCounters (also 45, 48) */
    MAKER_CB_BACK_TO_IMPORT_PICKER = 44,   /* 021e5190 HideSceneWidgetsAndRefresh */
    MAKER_CB_IMPORT_ERROR_CLOSED_B = 45,   /* 021e5efc DrawObjectTileUsageCounters */
    MAKER_CB_ASK_IMPORT_OBJECT_B = 46,     /* 021e51d0 */
    MAKER_CB_IMPORT_ERROR_CLOSED = 48,     /* 021e5efc DrawObjectTileUsageCounters */
    MAKER_CB_KEEP_EDITING = 52,            /* 021e6800 FinishMakerSave */
    MAKER_CB_LENGTH_BLINK = 54,            /* 021e3114 AnimateCreationModePanelTilemap (also 109) */
    MAKER_CB_SHIP = 55,                    /* 021e6fc8 OpenShipScreenForGame */
    MAKER_CB_ASK_QUIT = 63,                /* 021e61e0 SetupPanelState_021e61e0 */
    MAKER_CB_COPY_WITH_RULES = 64,         /* 021e613c ResetSceneAndSetPos */
    MAKER_CB_SAVED_QUIT = 67,              /* 021e6518 FinishMakerSaveAndQuit */
    MAKER_CB_OPEN_IMPORT_SOURCE = 75,      /* 021e6d6c ConfigureSceneMode */
    MAKER_CB_COPY_STEP_B = 77,             /* 021e34b8 */
    MAKER_CB_BACKGROUND_IMPORTED = 80,     /* 021e545c HandleCreationNameEntryPrompt (also 90) */
    MAKER_CB_IMPORT_TO_SOURCE_B = 83,      /* 021e5ad8 InitControlAnimAndPosition_Ov012 */
    MAKER_CB_IMPORT_BACKGROUND = 85,       /* 021e5a18 StartCreationRecordPreview */
    MAKER_CB_TEST_PLAY = 88,               /* 021e6f24 StartMakerTestPlay */
    MAKER_CB_REDRAW_OBJECT_NAME = 89,      /* 021e68a4 RedrawObjectNameStep */
    MAKER_CB_OBJECT_IMPORTED = 90,         /* 021e545c HandleCreationNameEntryPrompt */
    MAKER_CB_SCRIPT_LEAVE = 91,            /* 021e662c QuitMaker, for the scene script */
    MAKER_CB_COST_MOVED = 92,              /* 021e68d8 RedrawObjectCostStep */
    MAKER_CB_OBJECT_NAME_MOVED = 93,       /* 021e68a4 RedrawObjectNameStep */
    MAKER_CB_ICON_MOVED = 94,              /* 021e6ae4 ShowMakerItemIconIfSet */
    MAKER_CB_SELECT_TAB = 95,              /* 021e1a78 SelectMakerTab */
    MAKER_CB_IMPORT_OBJECT = 99,           /* 021e534c OpenCreationRecordPreview */
    MAKER_CB_RESTORE_PANELS = 100,         /* 021e44dc CallShowCreationModePanelB (also 118) */
    MAKER_CB_PICK_OTHER_SOURCE_B = 106,    /* 021e6e4c HandleCreationSceneModeRequest */
    MAKER_CB_LENGTH_BLINK_B = 109,         /* 021e3114 AnimateCreationModePanelTilemap */
    MAKER_CB_SHIP_CONFIRMED = 110,         /* 021e6830 ResetCreationPreviewAndSound */
    MAKER_CB_OPEN_ANIMATION_PICKER = 112,  /* 021e4ea8 TailCallLocalFunc_021e4ea8 */
    MAKER_CB_STORE_LENGTH = 119,           /* 021e43a8: writes lengthChoice into the game */
    MAKER_CB_SAVE = 120                    /* 021e66c8 OpenSceneModePrompt_021e66c8 */
};

/* ---- Member classes ----------------------------------------------------- */

/* Control flags (byte at 0x20): bit 7 locks input (SCENE_CONTROL_LOCKED);
 * set on the scene's control and the lists while a panel moves. Byte at
 * 0x2C (inside the motion): bit 0 runs the control's animation
 * (SetMotionReverse). */
#define MAKER_LOCKED SCENE_CONTROL_LOCKED
#define MAKER_ACTIVE 0x01
#define MAKER_BIT2C_4 0x04         /* songWidgets[SONG_PLAYHEAD]: cleared while the song plays */
/* OAM attribute 2 of a sprite (MakerWidget.attributes): bits 12-15 the
 * palette; palette 1 marks the chosen item, 2 greys one out. */
#define MAKER_PALETTE_MASK 0xF000
#define MAKER_PALETTE_CHOSEN 0x1000
#define MAKER_PALETTE_GREY 0x2000

/* The 0x170-byte sprite control (CSprite; MenuSprite in wwdiy/menu_ui.h;
 * ConstructSpriteB, DestructSprite): buttons, icons
 * and labels. Press handlers get the pressed widget as their second
 * argument. Its motion is 0x1C bytes from 0x24 (menu_ui.h); this view
 * names the byte at 0x2C inside it, whose bit 0 SetMotionReverse
 * writes. */
typedef struct MakerWidget {
    void *vtable;
    unsigned char pad4[0x8 - 0x4];
    int unknown08;                 /* 0x08 cleared before a preview restarts (AnimateCreationModePanels) */
    int timer;                     /* 0x0C 20.12 frames */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char order;           /* 0x18 drawing order; 1 for the script's sprite */
    unsigned char pad19[0x20 - 0x19];
    unsigned char flags;           /* 0x20 MAKER_LOCKED */
    unsigned char flags21;
    unsigned char pad22[0x24 - 0x22];
    unsigned char motion[8];       /* 0x24 its animation (UpdateAnimationTimer, PushAnimationChangeKeyframe) */
    unsigned char flags2C;         /* 0x2C MAKER_ACTIVE */
    unsigned char pad2D[0x30 - 0x2D];
    int motionSpeed;               /* 0x30 the motion's timer units per frame */
    unsigned char pad34[0x38 - 0x34];
    short motionX;                 /* 0x38 the motion's x and y (motion + 0x14, + 0x16) */
    short motionY;                 /* 0x3A; the song overview sets -16 for a long game, probably 16 pixels up */
    unsigned char pad3C[0x58 - 0x3C];
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback onPress;         /* 0x6C press handler (scene, widget) */
    unsigned char pad74[0xA4 - 0x74];
    SceneCallback callbackA4;      /* 0xA4 as MenuList's; set on the animation previews */
    unsigned char padAC[0xB4 - 0xAC];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char id;              /* 0xBC button number: the art item, length option, ... */
    unsigned char padBD[0xC0 - 0xBD];
    unsigned char sound[8];        /* 0xC0 */
    /* 0xC8 the sprite (SetSpriteAnimationIndex, GetSpriteTileNumber). */
    unsigned char image[0xF4 - 0xC8];
    int imageF4;                   /* 0xF4 cleared by ActivateScenePrompt (meaning unknown) */
    unsigned char padF8[0xFC - 0xF8];
    int imageFrameTime;            /* 0xFC 0x2000 while the song plays */
    unsigned char pad100[0x164 - 0x100];
    unsigned short attributes;     /* 0x164 OAM attribute 2: MAKER_PALETTE_* */
    unsigned char pad166[0x16C - 0x166];
    short target;                  /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h) */
    unsigned char pad16E[0x170 - 0x16E];
} MakerWidget;
MAKER_FIELD(MakerWidget, timer, 0x0C);
MAKER_FIELD(MakerWidget, x, 0x14);
MAKER_FIELD(MakerWidget, flags, 0x20);
MAKER_FIELD(MakerWidget, motion, 0x24);
MAKER_FIELD(MakerWidget, flags2C, 0x2C);
MAKER_FIELD(MakerWidget, motionSpeed, 0x30);
MAKER_FIELD(MakerWidget, motionY, 0x3A);
MAKER_FIELD(MakerWidget, receiver, 0x58);
MAKER_FIELD(MakerWidget, step, 0x5C);
MAKER_FIELD(MakerWidget, onPress, 0x6C);
MAKER_FIELD(MakerWidget, callbackA4, 0xA4);
MAKER_FIELD(MakerWidget, done, 0xB4);
MAKER_FIELD(MakerWidget, id, 0xBC);
MAKER_FIELD(MakerWidget, image, 0xC8);
MAKER_FIELD(MakerWidget, imageF4, 0xF4);
MAKER_FIELD(MakerWidget, imageFrameTime, 0xFC);
MAKER_FIELD(MakerWidget, attributes, 0x164);
MAKER_FIELD(MakerWidget, target, 0x16C);
MAKER_CHECK(sizeof(MakerWidget) == 0x170);

/* The 0xD8-byte widget list (ConstructDisplayContainerB,
 * DestructDisplayContainer) in front of each widget array: it draws and
 * moves the widgets attached to it (MoveDisplayObjectTo). The
 * same head as a widget. */
typedef struct MakerList {
    void *vtable;
    unsigned char pad4[0xC - 0x4];
    int timer;                     /* 0x0C 20.12 frames; the panel animations count in it */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 MAKER_LOCKED */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 its animation (DestructMotion) */
    unsigned char flags2C;         /* 0x2C MAKER_ACTIVE */
    unsigned char pad2D[0x38 - 0x2D];
    short motionX;                 /* 0x38 the motion's x and y (motion + 0x14, + 0x16) */
    short motionY;                 /* 0x3A; the song overview sets -16 for a long game, probably 16 pixels up */
    unsigned char pad3C[0x58 - 0x3C];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C */
    unsigned char pad64[0xB4 - 0x64];
    SceneCallback done;            /* 0xB4 */
    unsigned char padBC[0xC0 - 0xBC];
    unsigned char sound[8];        /* 0xC0 a sound handle (DestructSoundPlayer) */
    unsigned char padC8[0xD8 - 0xC8];
} MakerList;
MAKER_FIELD(MakerList, motion, 0x24);
MAKER_FIELD(MakerList, sound, 0xC0);
MAKER_FIELD(MakerList, timer, 0x0C);
MAKER_FIELD(MakerList, flags, 0x20);
MAKER_FIELD(MakerList, flags2C, 0x2C);
MAKER_FIELD(MakerList, motionY, 0x3A);
MAKER_FIELD(MakerList, receiver, 0x58);
MAKER_FIELD(MakerList, step, 0x5C);
MAKER_FIELD(MakerList, done, 0xB4);
MAKER_CHECK(sizeof(MakerList) == 0xD8);
/* The byte at 0x2C of any control (the base's widgets, the lists). */
#define MAKER_FLAGS2C(control) (((MakerList *)(control))->flags2C)

/* A 0x174-byte button (DestructDisplayButton): a widget and 4 bytes. */
typedef struct MakerButton {
    MakerWidget widget;
    unsigned char tail[4];
} MakerButton;
MAKER_CHECK(sizeof(MakerButton) == 0x174);

/* The 0xE8-byte group in front of an array of buttons (ConstructRadioButtonContainer,
 * DestructRadioButtonContainer); SelectRadioButton sets the chosen index. */
typedef struct MakerButtonGroup {
    unsigned char head[0x20];
    unsigned char flags;           /* 0x20 MAKER_LOCKED */
    unsigned char pad21[0xD6 - 0x21];
    short selected;                /* 0xD6 */
    unsigned char padD8[0xE8 - 0xD8];
} MakerButtonGroup;
MAKER_FIELD(MakerButtonGroup, flags, 0x20);
MAKER_FIELD(MakerButtonGroup, selected, 0xD6);
MAKER_CHECK(sizeof(MakerButtonGroup) == 0xE8);

/* A 0x14-byte screen tilemap (ConstructTilemap, DestructTilemap;
 * LoadScreenTilemap fills one, CopyTilemap and SizePromptToText read one). */
typedef struct MakerTilemap {
    unsigned char bytes[0x14];
} MakerTilemap;

/* A 0xC-byte tile layer that shows a canvas as sprite tiles
 * (InitTileLayer, SetTileLayer, QueueTileLayerUpload). */
typedef struct MakerTileLayer {
    CanvasSurface *surface;        /* 0x00 the canvas shown */
    unsigned char pad4[0xC - 0x4];
} MakerTileLayer;
MAKER_CHECK(sizeof(MakerTileLayer) == 0xC);

/* A tempo timing block (ConstructTempoTiming; MicrogameTiming in
 * wwdiy/microgame_engine.h has the same layout). */
typedef struct MakerTiming {
    int swingActive;
    int swing;
    int bpm;                       /* 0x08 */
    int step;                      /* 0x0C the song step being played, 0-31 */
    int stepTime;                  /* 0x10 */
    int position;                  /* 0x14 */
    unsigned char stepReached;     /* 0x18 set on the tick a new step starts */
    unsigned char pad19[3];
} MakerTiming;
MAKER_FIELD(MakerTiming, step, 0x0C);
MAKER_FIELD(MakerTiming, position, 0x14);
MAKER_FIELD(MakerTiming, stepReached, 0x18);
MAKER_CHECK(sizeof(MakerTiming) == 0x1C);

/* The text editor is the on-screen keyboard, Keyboard in wwdiy/menu_ui.h
 * (okButton, cancelButton and randomButton are animated while it is open;
 * StartMotionDelay(&keyboard, MAKER_ANIMATION_CLOSE) closes it and
 * list.done runs after that). */
/* StartMotionDelay(control, MAKER_ANIMATION_CLOSE) plays a control's
 * closing animation (the keyboard, the scene's control). */
#define MAKER_ANIMATION_CLOSE 8

/* StartDisplayFade(&scene->fade, direction, MAKER_FADE_FRAMES, 1, 1). */
#define MAKER_FADE_IN 1
#define MAKER_FADE_OUT 2
#define MAKER_FADE_FRAMES 16
/* StopMusic(data_020ca010, MAKER_MUSIC_FADE_FRAMES) fades the
 * music out before the hub leaves. */
#define MAKER_MUSIC_FADE_FRAMES 16

/* The count window on main BG1 (spendTiles, refundTiles; DrawNumber):
 * its frame at tile (3, 5), the free capacity, the cost and the result in
 * row 7 at columns 9, 17 and 25, palette 15. */
#define COUNT_X 3
#define COUNT_Y 5
#define COUNT_ROW 7
#define COUNT_POINTS 9
#define COUNT_COST 17
#define COUNT_RESULT 25
#define COUNT_PALETTE 15

/* Byte of data_0219f010 (layout unknown), COMIC_SYSTEM_BUSY in
 * wwdiy/comic_home.h: set while the saving window is open, cleared when
 * the hub leaves and when the song preview stops. */
#define MAKER_SYSTEM_BUSY 0xD3
/* The saving window (promptSprite): sprite animation 41, and the style
 * StartSaveJob takes by edit lock. */
#define MAKER_SAVING_ANIMATION 41

/* ---- Widget indexes ------------------------------------------------------ */

/* artButtons (35): [0] the background, [1]-[15] the objects (id = art
 * item), then marks. */
#define ART_BUTTON_BACKGROUND 0
#define ART_BUTTON_COPY_SOURCE 16  /* marks an object; stays on the source during a copy */
#define ART_BUTTON_CURSOR 17       /* follows the art item chosen */
#define ART_BUTTON_AI_MARK 18      /* + object: shown when the object has AI */
/* Art button animations (SetEntryAnimation): 0 made, 1 empty, 2 locked. */
#define ART_MADE 0
#define ART_EMPTY 1
#define ART_LOCKED 2
#define ART_BUTTONS 35
/* capacityDigits: the free art capacity, three digits. The digit sprites
 * are animation 0x93 + digit (ShowArtCapacityDigits) or 0xA7 + digit
 * (ShowPreviewCapacityDigits). */
#define CAPACITY_ONES 1
#define CAPACITY_TENS 2
#define CAPACITY_HUNDREDS 3
#define CAPACITY_DIGIT_ANIMATION 0x93
#define CAPACITY_PREVIEW_DIGIT_ANIMATION 0xA7
/* musicButtons: [5] plays and stops the song preview. */
#define MUSIC_BUTTON_PLAY 5
/* songWidgets (50): [0] the playhead, [44]-[47] the flash on a note of
 * tracks 0-3, [48] the flash on a rhythm hit. */
#define SONG_PLAYHEAD 0
#define SONG_TRACK_FLASH 44
#define SONG_DRUM_FLASH 48
#define SONG_TRACKS 4
#define SONG_STEPS 32
#define SONG_STEP_PIXELS 6         /* x of a flash = step * 6 + 35 */
#define SONG_FLASH_X 35
#define SONG_PLAYHEAD_STOPPED 0x73 /* playhead sprite animations */
#define SONG_PLAYHEAD_PLAYING 0x74
#define SONG_PLAYHEAD_HIT 0x75
/* songWidgets[49] moves with the playhead (PositionSongPreviewCursor). */
#define SONG_PLAYHEAD_MARK 49
#define SONG_PLAYHEAD_Y 59
#define SONG_PLAYHEAD_X 32         /* + position * 192 / 240 */
/* musicButtons: [0] shows whether the song has notes, [2] a marker that
 * moves along with the playhead, [2]-[5] are shown only with notes. */
#define MUSIC_BUTTON_EMPTY 0
#define MUSIC_BUTTON_PLAYHEAD 2
/* lengthWidgets: [0] short, [1] long (and [2]: the option buttons, id =
 * the length), [3] the cursor on the choice, [4] OK, [5] cancel. */
#define LENGTH_CURSOR 3
#define LENGTH_BUTTON_OK 4
#define LENGTH_BUTTON_CANCEL 5
/* assemblyItems: [0] the AI (its sprite tiles show smallScenePicture),
 * [1] the command text, [2] the cursor. */
#define ASSEMBLY_RULES 0
#define ASSEMBLY_COMMAND 1
#define ASSEMBLY_CURSOR 2
/* infoWidgets: [0] the title, [1] the length (its animation is the
 * length), [2] the cursor. */
#define INFO_TITLE 0
#define INFO_LENGTH 1
#define INFO_CURSOR 2
/* gameButtons, the buttons above the tabs (their press handlers come from
 * the layout table data_ov012_021ed7d0). */
#define GAME_BUTTON_QUIT 0         /* InitPanelScene: "Quit editing this game?" */
#define GAME_BUTTON_SAVE 1         /* ShowSceneConfirmation_021e1ae8: "Save?" */
#define GAME_BUTTON_TEST_PLAY 2    /* ResetSceneControlsAndCountUses */
#define GAME_BUTTON_SHIP 3         /* SetupPrompt_021e1c84: "Ship it?" */
/* newPartButtons, for a part not made yet; partButtons, for the
 * background, the song, the AI, the command text or the title;
 * objectButtons, for an object. The edit button shows animation
 * MAKER_BUTTON_VIEW under MAKER_EDIT_READ_ONLY and for a locked part. */
#define PART_BUTTON_EDIT 0         /* func_ov012_021e1d58 */
#define PART_BUTTON_IMPORT 1       /* newPartButtons: ConfigureSelectionPrompt_021e2688 */
#define PART_BUTTON_DELETE 1       /* partButtons: func_ov012_021e2290 */
#define OBJECT_BUTTON_COPY 1       /* CheckSelectedEntryCapacity */
#define OBJECT_BUTTON_DELETE 2     /* func_ov012_021e2290 */
#define OBJECT_BUTTON_NAME 3       /* UpdateSceneControls_021e2994 */
#define MAKER_BUTTON_VIEW 2        /* entry animation; also a greyed-out button */
/* copyPanelWidgets: [0] confirm the copy target (ConfirmObjectCopyTarget),
 * [1] cancel (PressMakerCopyCancelButton). Their timer and step run
 * the copy afterwards. */
#define COPY_BUTTON_OK 0
#define COPY_BUTTON_CANCEL 1
/* importWidgets (19): the object picker of an object import, showing the
 * other game's objects: [0]-[14] the objects (id = object), [15] the
 * cursor, whose id is the object chosen, [17] OK, [18] back. */
#define IMPORT_CURSOR 15
#define IMPORT_BUTTON_OK 17
#define IMPORT_BUTTON_BACK 18
/* importAnimationWidgets (30): the animations of the object to import,
 * four of each: [0 + a] the "Gimme"/"Nah" toggle of animation a, [4 + a]
 * its picture, [8 + a] its name, [12 + a] its label, [16 + a] its frame
 * count, [20 + a] and [24 + a] the tens and ones of its art blocks; [28] OK,
 * [29] back. */
#define IMPORT_TOGGLE 0
#define IMPORT_PICTURE 4
#define IMPORT_NAME 8
#define IMPORT_LABEL 12
#define IMPORT_FRAMES 16
#define IMPORT_TENS 20
#define IMPORT_ONES 24
#define IMPORT_ANIMATION_OK 28
#define IMPORT_ANIMATION_BACK 29
#define IMPORT_DIGIT_GREY 10       /* digit animation + 10: the animation is left out */
#define IMPORT_PRESSED_SHIFT 4     /* a marked animation's sprites move 4 pixels */
/* The object's animations: four, up to four frames each. */
#define MAKER_ANIMATIONS 4
#define MAKER_FRAMES 4
/* frameMarks sprite animations: 222 + i for an existing frame i, 230 + i
 * for a missing one, 226 + i for the frame shown. */
#define FRAME_MARK_USED 222
#define FRAME_MARK_SHOWN 226
#define FRAME_MARK_EMPTY 230

/* Song preview state (MicrogameMaker.songState). */
enum MakerSongState {
    SONG_STOPPED = 0,
    SONG_PLAYING = 1,              /* SetupPanelState_021e2bc4 */
    SONG_PAUSED = 2                /* probably: ActivateScenePrompt stops the playhead and
                                    * the test play button calls it on a playing song */
};

/* ---- The scene -------------------------------------------------------- */

/* The text widget of the scene script (ConstructSceneTextWidget,
 * DestructMask). */
typedef struct MakerSceneText {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0x3F0 - 0x5C];
} MakerSceneText;
MAKER_CHECK(sizeof(MakerSceneText) == 0x3F0);

/* The script panel (ConstructEventProc, DestructEventProc; JobScriptPanel in
 * wwdiy/job_editor.h is the same class): set up only when
 * ResumeTutorialScript says a script runs. */
typedef struct MakerScriptPanel {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x058 */
    unsigned char pad5C[0xD8 - 0x5C];
    unsigned short unknownD8;      /* 0x0D8 0x260 */
    unsigned char padDA[0x110 - 0xDA];
    void *promptFrame;             /* 0x110 MicrogameMaker.promptTiles */
    void *promptList;              /* 0x114 SceneBase.promptList */
    void *fade;                    /* 0x118 MicrogameMaker.fade */
    void *panel;                   /* 0x11C SceneBase.panel */
    void *sprite;                  /* 0x120 MicrogameMaker.scriptSprite */
    void *text;                    /* 0x124 MicrogameMaker.sceneText */
    unsigned char pad128[0x2E0 - 0x128];
    SceneCallback leave;           /* 0x2E0 */
    unsigned char pad2E8[0x30C - 0x2E8];
} MakerScriptPanel;
MAKER_FIELD(MakerScriptPanel, unknownD8, 0xD8);
MAKER_FIELD(MakerScriptPanel, promptFrame, 0x110);
MAKER_FIELD(MakerScriptPanel, text, 0x124);
MAKER_FIELD(MakerScriptPanel, leave, 0x2E0);
MAKER_CHECK(sizeof(MakerScriptPanel) == 0x30C);

typedef struct MicrogameMaker {
    SceneBase base;                          /* 0x00000 */
    void *paletteFile;                       /* 0x024C8 LoadCellBankFile (heap block) */
    void *textureFile;                       /* 0x024CC LoadAnimationBankFile (heap block) */
    int spritePalette;                       /* 0x024D0 the sprites' palette and characters */
    int spriteCharacters;                    /* 0x024D4 (SetSpriteAnimParams) */
    /* 0x024D8 frame pictures of the four animations of the object shown
     * (CycleObjectAnimationPreview unpacks a frame into one). */
    CanvasSurface animationFrames[4];
    CanvasSurface promptImage;               /* 0x02578 DrawPromptTextLayer */
    /* 0x025A0 / 0x025C8 192 x 128 pictures of the game's start
     * (DrawMicrogameThumbnail, DrawGameStartPictures): the
     * background alone and the whole scene. */
    CanvasSurface backgroundPicture;
    CanvasSurface scenePicture;
    CanvasSurface smallBackgroundPicture;    /* 0x025F0 64 x 64, quarter size */
    CanvasSurface smallScenePicture;         /* 0x02618 */
    CanvasSurface image2640;                 /* 0x02640 copied to sprite VRAM every frame */
    CanvasSurface commandImage;              /* 0x02668 the command text (DrawRemappedSpriteText) */
    CanvasSurface overviewBlank1;            /* 0x02690 the song overview's blank picture, steps 0-15 (read back from VRAM) */
    CanvasSurface overviewBlank2;            /* 0x026B8 the same for steps 16-31 */
    CanvasSurface overview1;                 /* 0x026E0 the song overview, steps 0-15 (DrawSongOverviewNotes) */
    CanvasSurface overview2;                 /* 0x02708 steps 16-31 */
    MakerTilemap frameTiles;                 /* 0x02730 the frame around the background or scene picture (DrawTiledWindow) */
    MakerTilemap panelTilemap;               /* 0x02744 loaded into sub BG0 by AnimateCreationModePanels */
    MakerTilemap tilemap2758;                /* 0x02758 copied to sub BG2 (rows 4) */
    MakerTilemap tilemap276C;                /* 0x0276C */
    MakerTilemap tabTilemaps[4];             /* 0x02780 */
    MakerTilemap tilemap27D0;                /* 0x027D0 */
    MakerTilemap promptTiles;                /* 0x027E4 the prompt window's frame (SizePromptToText) */
    MakerTilemap errorPromptTiles;           /* 0x027F8 the frame of the error prompts */
    MakerTilemap spendTiles;                 /* 0x0280C the count window "points - cost = left" (copy, import) */
    MakerTilemap refundTiles;                /* 0x02820 the count window "points + cost" (delete) */
    MakerTilemap blinkTilemaps[2];           /* 0x02834 alternated every 0x4000 ticks (AnimateCreationModePanelTilemap) */
    unsigned char sound[8];                  /* 0x0285C the effects (MAKER_SOUND_*) */
    unsigned char sound2864[8];              /* 0x02864 */
    unsigned char trackSounds[4][8];         /* 0x0286C the preview notes of tracks 0-3 (StartSongTrackPreview) */
    unsigned char drumSound[8];              /* 0x0288C the preview drums (ApplyMusicTrackParams) */
    MakerButtonGroup tabGroup;               /* 0x02894 selected: enum MakerTab */
    MakerButton tabButtons[MAKER_TABS];      /* 0x0297C */
    MakerList gameButtonList;                /* 0x02F4C */
    MakerWidget gameButtons[4];              /* 0x03024 GAME_BUTTON_*: quit, save, test play, ship */
    MakerList newPartPanel;                  /* 0x035E4 shown for a part not made yet */
    MakerWidget newPartButtons[2];           /* 0x036BC PART_BUTTON_EDIT (make it), PART_BUTTON_IMPORT */
    MakerList partPanel;                     /* 0x0399C shown for a made part other than an object */
    MakerWidget partButtons[2];              /* 0x03A74 PART_BUTTON_EDIT, PART_BUTTON_DELETE */
    MakerList objectPanel;                   /* 0x03D54 shown for a made object; hidden while a copy target is picked */
    MakerWidget objectButtons[4];            /* 0x03E2C PART_BUTTON_EDIT, OBJECT_BUTTON_* */
    MakerList copyPanel;                     /* 0x043EC shown while a copy target is picked */
    MakerWidget copyPanelWidgets[2];         /* 0x044C4 COPY_BUTTON_* */
    MakerList importList;                    /* 0x047A4 the object picker of an object import */
    MakerWidget importWidgets[19];           /* 0x0487C IMPORT_CURSOR, IMPORT_BUTTON_* */
    MakerList importAnimationList;           /* 0x063CC the animation chooser of an object import */
    MakerWidget importAnimationWidgets[30];  /* 0x064A4 IMPORT_*; [28] and [29] slide in on the list */
    MakerList fadeList;                      /* 0x08FC4 slid down 32 pixels and back (FadeOutScreen/FadeInScreen) */
    MakerWidget fadeWidgets[4];              /* 0x0909C [1] the game's title, [2] and [3] hidden while importing */
    MakerList iconList;                      /* 0x0965C */
    MakerWidget icon;                        /* 0x09734 the item icon (gMakerItemIcon) */
    MakerList artPanel;                      /* 0x098A4 holds the art list, capacity and animations */
    MakerList artList;                       /* 0x0997C slid 36 pixels left while a copy target is picked */
    MakerWidget artButtons[ART_BUTTONS];     /* 0x09A54 ART_BUTTON_* */
    MakerList objectNameList;                /* 0x0CCA4 */
    MakerWidget objectNameWidgets[2];        /* 0x0CD7C [1] the object's name */
    MakerList costList;                      /* 0x0D05C the art blocks the object or the import costs */
    MakerWidget costDigits[4];               /* 0x0D134 [0] the label (1 during an import), CAPACITY_* digits */
    MakerList capacityList;                  /* 0x0D6F4 shown for an object, not the background */
    MakerWidget capacityDigits[4];           /* 0x0D7CC CAPACITY_* */
    MakerList animationPanel;                /* 0x0DD8C the four animation rows */
    MakerList animationRows[4];              /* 0x0DE64 */
    MakerWidget widgetsE1C4[4];              /* 0x0E1C4 animation 0x91 */
    MakerWidget widgetsE784[4];              /* 0x0E784 animation 0x8D */
    MakerWidget animationPreviews[4];        /* 0x0ED44 show animationFrames[i] */
    MakerWidget frameMarks[4][4];            /* 0x0F304 [animation][frame] */
    MakerList musicPanel;                    /* 0x10A04 holds the song overview */
    MakerList musicList;                     /* 0x10ADC */
    MakerWidget musicButtons[6];             /* 0x10BB4 MUSIC_BUTTON_* */
    MakerList songList;                      /* 0x11454 */
    MakerWidget songWidgets[50];             /* 0x1152C SONG_* */
    MakerList barList;                       /* 0x15D0C */
    MakerWidget barMarks[9];                 /* 0x15DE4 [1]-[8] flash every 4 steps, first pass */
    MakerList secondBarList;                 /* 0x16AD4 */
    MakerWidget secondBarMarks[9];           /* 0x16BAC the same in the second pass of a long game */
    MakerList assemblyList;                  /* 0x1789C */
    MakerWidget assemblyItems[3];            /* 0x17974 ASSEMBLY_* */
    MakerList infoList;                      /* 0x17DC4 */
    MakerWidget infoWidgets[3];              /* 0x17E9C INFO_* */
    /* 0x182EC the length picker: its timer runs the preview animations,
     * its done callback steps them. */
    MakerList lengthPicker;
    MakerWidget lengthWidgets[6];            /* 0x183C4 LENGTH_* */
    MakerList shortPreviewList;              /* 0x18C64 shown for the short length */
    MakerWidget shortPreview[19];            /* 0x18D3C */
    MakerList longPreviewList;               /* 0x1A88C shown for the long length */
    MakerWidget longPreview[35];             /* 0x1A964 */
    MakerWidget commandSprite;               /* 0x1DBB4 shows commandImage */
    MenuPromptSprite promptSprite;           /* 0x1DD24 the saving window (ConstructSavingWindow) */
    MakerWidget scriptSprite;                /* 0x1DEB4 used by the scene script */
    MakerSceneText sceneText;                /* 0x1E024 used by the scene script */
    /* 0x1E414 the screen fade: StartDisplayFade(&fade, 2, 16, 1, 1)
     * before leaving, (.., 1, 16, 1, 1) after arriving; its done callback
     * (fade + 0xB4) runs at the end. */
    SceneFade fade;
    MakerScriptPanel scriptPanel;            /* 0x1E4F0 */
    int previousArtItem;                     /* 0x1E7FC SwitchCreationMode */
    int copySourceItem;                      /* 0x1E800 art item a copy starts from; MAKER_NO_ITEM */
    int previewFrame[4];                     /* 0x1E804 frame shown per animation */
    int copyCost;                            /* 0x1E814 art blocks of the copied object; 1 otherwise */
    unsigned char copyRules;                 /* 0x1E818 1 when a copy takes the object's AI too (ResetSceneAndSetPos) */
    unsigned char pad1E819[3];
    int songState;                           /* 0x1E81C enum MakerSongState */
    int songPass;                            /* 0x1E820 pass of the preview (two in a long game) */
    int lengthChoice;                        /* 0x1E824 the length picked: GAME_LENGTH_SETTING */
    unsigned char importAnimations[4];       /* 0x1E828 per animation: 1 "Gimme" (imported), 0 "Nah" */
    MakerTileLayer previewLayer;             /* 0x1E82C shows backgroundPicture or scenePicture */
    MakerTiming songTiming;                  /* 0x1E838 */
    Keyboard textEditor;                     /* 0x1E854 names and the command text */
    void *fontFile;                          /* 0x29EA0 */
    unsigned char font[8];                   /* 0x29EA4 NNS font of the command text */
    void *vtable29EAC;                       /* 0x29EAC the virtual base's vtable */
} MicrogameMaker;
MAKER_FIELD(MicrogameMaker, paletteFile, 0x024C8);
MAKER_FIELD(MicrogameMaker, animationFrames, 0x024D8);
MAKER_FIELD(MicrogameMaker, promptImage, 0x02578);
MAKER_FIELD(MicrogameMaker, backgroundPicture, 0x025A0);
MAKER_FIELD(MicrogameMaker, overview2, 0x02708);
MAKER_FIELD(MicrogameMaker, frameTiles, 0x02730);
MAKER_FIELD(MicrogameMaker, tabTilemaps, 0x02780);
MAKER_FIELD(MicrogameMaker, promptTiles, 0x027E4);
MAKER_FIELD(MicrogameMaker, blinkTilemaps, 0x02834);
MAKER_FIELD(MicrogameMaker, sound, 0x0285C);
MAKER_FIELD(MicrogameMaker, drumSound, 0x0288C);
MAKER_FIELD(MicrogameMaker, tabGroup, 0x02894);
MAKER_FIELD(MicrogameMaker, tabGroup.selected, 0x0296A);
MAKER_FIELD(MicrogameMaker, tabButtons, 0x0297C);
MAKER_FIELD(MicrogameMaker, gameButtonList, 0x02F4C);
MAKER_FIELD(MicrogameMaker, newPartPanel, 0x035E4);
MAKER_FIELD(MicrogameMaker, partPanel, 0x0399C);
MAKER_FIELD(MicrogameMaker, objectPanel, 0x03D54);
MAKER_FIELD(MicrogameMaker, copyPanel, 0x043EC);
MAKER_FIELD(MicrogameMaker, copyPanelWidgets, 0x044C4);
MAKER_FIELD(MicrogameMaker, importList, 0x047A4);
MAKER_FIELD(MicrogameMaker, importWidgets[IMPORT_CURSOR].id, 0x05EC8);
MAKER_FIELD(MicrogameMaker, importAnimationWidgets, 0x064A4);
MAKER_FIELD(MicrogameMaker, importAnimationList, 0x063CC);
MAKER_FIELD(MicrogameMaker, fadeList, 0x08FC4);
MAKER_FIELD(MicrogameMaker, iconList, 0x0965C);
MAKER_FIELD(MicrogameMaker, icon, 0x09734);
MAKER_FIELD(MicrogameMaker, artPanel, 0x098A4);
MAKER_FIELD(MicrogameMaker, artList, 0x0997C);
MAKER_FIELD(MicrogameMaker, artButtons, 0x09A54);
MAKER_FIELD(MicrogameMaker, objectNameList, 0x0CCA4);
MAKER_FIELD(MicrogameMaker, costList, 0x0D05C);
MAKER_FIELD(MicrogameMaker, costDigits, 0x0D134);
MAKER_FIELD(MicrogameMaker, capacityList, 0x0D6F4);
MAKER_FIELD(MicrogameMaker, capacityDigits, 0x0D7CC);
MAKER_FIELD(MicrogameMaker, animationPanel, 0x0DD8C);
MAKER_FIELD(MicrogameMaker, animationRows, 0x0DE64);
MAKER_FIELD(MicrogameMaker, animationPreviews, 0x0ED44);
MAKER_FIELD(MicrogameMaker, frameMarks, 0x0F304);
MAKER_FIELD(MicrogameMaker, musicPanel, 0x10A04);
MAKER_FIELD(MicrogameMaker, musicButtons, 0x10BB4);
MAKER_FIELD(MicrogameMaker, songList, 0x11454);
MAKER_FIELD(MicrogameMaker, songWidgets, 0x1152C);
MAKER_FIELD(MicrogameMaker, barList, 0x15D0C);
MAKER_FIELD(MicrogameMaker, secondBarList, 0x16AD4);
MAKER_FIELD(MicrogameMaker, assemblyList, 0x1789C);
MAKER_FIELD(MicrogameMaker, infoList, 0x17DC4);
MAKER_FIELD(MicrogameMaker, infoWidgets, 0x17E9C);
MAKER_FIELD(MicrogameMaker, lengthPicker, 0x182EC);
MAKER_FIELD(MicrogameMaker, lengthWidgets, 0x183C4);
MAKER_FIELD(MicrogameMaker, shortPreviewList, 0x18C64);
MAKER_FIELD(MicrogameMaker, longPreviewList, 0x1A88C);
MAKER_FIELD(MicrogameMaker, longPreview, 0x1A964);
MAKER_FIELD(MicrogameMaker, commandSprite, 0x1DBB4);
MAKER_FIELD(MicrogameMaker, promptSprite, 0x1DD24);
MAKER_FIELD(MicrogameMaker, scriptSprite, 0x1DEB4);
MAKER_FIELD(MicrogameMaker, sceneText, 0x1E024);
MAKER_FIELD(MicrogameMaker, fade, 0x1E414);
MAKER_FIELD(MicrogameMaker, fade.done, 0x1E4C8);
MAKER_FIELD(MicrogameMaker, scriptPanel, 0x1E4F0);
MAKER_FIELD(MicrogameMaker, previousArtItem, 0x1E7FC);
MAKER_FIELD(MicrogameMaker, copySourceItem, 0x1E800);
MAKER_FIELD(MicrogameMaker, previewFrame, 0x1E804);
MAKER_FIELD(MicrogameMaker, copyCost, 0x1E814);
MAKER_FIELD(MicrogameMaker, copyRules, 0x1E818);
MAKER_FIELD(MicrogameMaker, songState, 0x1E81C);
MAKER_FIELD(MicrogameMaker, lengthChoice, 0x1E824);
MAKER_FIELD(MicrogameMaker, importAnimations, 0x1E828);
MAKER_FIELD(MicrogameMaker, previewLayer, 0x1E82C);
MAKER_FIELD(MicrogameMaker, songTiming, 0x1E838);
MAKER_FIELD(MicrogameMaker, songTiming.step, 0x1E844);
MAKER_FIELD(MicrogameMaker, textEditor, 0x1E854);
MAKER_FIELD(MicrogameMaker, textEditor.okButton, 0x29484);
MAKER_FIELD(MicrogameMaker, textEditor.onConfirm, 0x29E84);
MAKER_FIELD(MicrogameMaker, fontFile, 0x29EA0);
MAKER_FIELD(MicrogameMaker, font, 0x29EA4);
MAKER_FIELD(MicrogameMaker, vtable29EAC, 0x29EAC);

/* Shorthands for the scene base's members the hub uses. */
#define MAKER_CONTROL(scene) (&(scene)->base.control)
/* The base's first widget: bit 0 of its byte 0x2C is cleared when a text
 * editor closes. */
#define MAKER_BASE_WIDGET_FLAGS_OFFSET 0xCB0  /* base.widgets[0] + 0x2C */
MAKER_CHECK(MAKER_BASE_WIDGET_FLAGS_OFFSET == 0xC84 + 0x2C);
/* Addressed as a byte of the scene: written through the widget the
 * compiler keeps the widget's address in a register and the code differs. */
#define MAKER_BASE_WIDGET_FLAGS(scene) (((unsigned char *)(scene))[MAKER_BASE_WIDGET_FLAGS_OFFSET])
/* The base's help text (SceneBase.helpText, wwdiy/scene.h): SetHelpText
 * and RestartHelpText take it (UpdateMakerHelpText). */
#define MAKER_HELP_BAR(scene) SCENE_HELP_TEXT(&(scene)->base)

#endif
