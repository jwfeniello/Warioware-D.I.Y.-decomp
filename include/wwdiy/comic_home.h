/* The comic home screen (ov014, scene mode 18, class CMTHome: its RTTI
 * string "7CMTHome"; files in Menu/MTH): the screen of one comic between
 * the comic list and the paint screen. Its texts are message banks 0x1A
 * (MesgMTHW.bmg: "Import this panel?", "Delete this panel?", "Quit comic
 * editing?", "Copy to where?", "Name the comic.") and 0x1B (MesgMTHB.bmg,
 * the help: "Use four panels to create a comic."). It fits the other tool
 * homes: GTH (ov012, games) and RTH (ov013, records; wwdiy/record_home.h).
 *
 * A comic is four panels of 192 x 128 pixels, one bit per pixel
 * (COMIC_PANEL_BYTES each, after the 0x100-byte creation header) and a
 * title. The screen has two tabs:
 *
 *   panels  the four panels as thumbnails, the chosen one drawn large on
 *           the sub screen. An empty panel offers Draw and Import (from
 *           another comic, chosen in the shop, scene mode 4); a drawn one
 *           offers Edit, Copy (to an empty panel) and Delete. Draw and
 *           Edit open the paint screen (scene mode 11) on the panel
 *           (GRAPHICS_EDIT_COMIC_PANEL of wwdiy/graphics_editor.h).
 *   title   the title; its button opens the keyboard ("Name the comic.").
 *
 * Under both tabs are four menu buttons: Quit, Save, View (the comic
 * player, scene mode 27, ov028) and Ship (scene mode 28). The shop (ov002,
 * StartSelectedMenuSequence) opens the screen read-only (gEditLock 1,
 * "Quit viewing comic?") on a comic it loaded into work buffer 0; the
 * Super MakerMatic 21 (ov008, EnterSceneMode18WithDefaultRecord) opens it
 * on the comic in work buffer 1.
 *
 * Old names of this overlay ("record tabs", "record slot", "transfer
 * channel") were guesses: "record slot" is a comic panel. Function names
 * in the comments are the proposed renames (renames file of the ov014
 * menu pass); notes: the ov014 notes (to become docs/game_menus.md).
 *
 * The scene object derives from SceneBase (wwdiy/scene.h); its members
 * come from the constructor (ConstructOverlay14Scene) and the destructors.
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. COMIC_HOME_FIELD checks each named field's
 * offset when a source includes this header. C and C++ compatible, plain C
 * types only; it includes wwdiy/menu_ui.h (and wwdiy/scene.h through it). */
#ifndef WWDIY_COMIC_HOME_H
#define WWDIY_COMIC_HOME_H
#include "wwdiy/menu_ui.h"

#define COMIC_HOME_CAT2(a, b) a##b
#define COMIC_HOME_CAT(a, b) COMIC_HOME_CAT2(a, b)
#define COMIC_HOME_FIELD(type, field, offset) \
    typedef char COMIC_HOME_CAT(comic_home_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define COMIC_HOME_CHECK(condition) \
    typedef char COMIC_HOME_CAT(comic_home_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- The comic -------------------------------------------------------------
 * A kind 2 creation (SAVE_KIND_COMIC of wwdiy/save.h), 0x3800 bytes
 * (ClearBuffer3800_020320d0, AreComicsEqual). GetRecordSlotData (0x02032274,
 * proposed GetComicPanel) returns panels[panel]; IsComicPanelDrawn tests
 * it for a set pixel. */
#define COMIC_HOME_PANELS 4
#define COMIC_PANEL_WIDTH 192
#define COMIC_PANEL_HEIGHT 128
#define COMIC_PANEL_BYTES 0xC00        /* 192 x 128 pixels, 1 bit each */
#define COMIC_BYTES 0x3800
/* The title is CreationHeader.title (wwdiy/save.h); the code clears
 * byte COMIC_HOME_TITLE_END before drawing or editing it, so it is at most
 * 24 bytes (12 characters, "You can use up to 12 characters"). */
#define COMIC_HOME_TITLE 0x1C
#define COMIC_HOME_TITLE_END 0x34
typedef struct ComicData {
    unsigned char header[COMIC_HOME_TITLE]; /* CreationHeader (wwdiy/save.h) */
    unsigned char title[COMIC_HOME_TITLE_END - COMIC_HOME_TITLE]; /* 0x1C */
    unsigned char titleEnd;        /* 0x34 cleared before the title is drawn or edited */
    unsigned char header35[0xE9 - 0x35];
    /* 0xE9 CreationHeader.titleLock: under gEditLock 2-4 the title
     * can't be changed while it is set (IsComicTitleLocked). */
    unsigned char titleLocked;
    unsigned char headerEA[0x100 - 0xEA];
    unsigned char panels[COMIC_HOME_PANELS][COMIC_PANEL_BYTES]; /* 0x100 */
    /* 0x3100 set when a panel is started (StartComicPanel, before the paint
     * screen opens) and cleared when it is deleted: a panel with nothing
     * drawn still counts as used while it is set (IsComicPanelUsed). */
    unsigned char panelStarted[COMIC_HOME_PANELS];
    /* 0x3104 under gEditLock 2-4 a panel can't be edited while its byte is
     * set (IsComicPanelLocked; graphics_editor.md lists the same lock bytes). */
    unsigned char panelLocked[COMIC_HOME_PANELS];
    unsigned char pad3108[COMIC_BYTES - 0x3108];
} ComicData;
COMIC_HOME_FIELD(ComicData, title, 0x1C);
COMIC_HOME_FIELD(ComicData, titleEnd, 0x34);
COMIC_HOME_FIELD(ComicData, titleLocked, 0xE9);
COMIC_HOME_FIELD(ComicData, panels, 0x100);
COMIC_HOME_FIELD(ComicData, panelStarted, 0x3100);
COMIC_HOME_FIELD(ComicData, panelLocked, 0x3104);
COMIC_HOME_CHECK(sizeof(ComicData) == COMIC_BYTES);

/* ---- Globals ---------------------------------------------------------------
 * The comic shown is SaveManager.writeRecord (gSaveManagerHigh + 0xB2C,
 * wwdiy/save.h). While editing it is gSaveManager.workBuffers[1]
 * (gComicWork); while the import picker is open, and when the shop opened
 * the screen read-only, it is workBuffers[0] (gComicImportSource), the
 * comic chosen in the shop. The code reaches
 * some fields of the work buffer through symbols of their own; sources
 * keep the symbol the retail code uses. */
#define gComicImportSource target_021a5d24   /* data_021a5d24, workBuffers[0] */
#define gComicWork target_021b5d24           /* data_021b5d24, workBuffers[1] */
#define gComicWorkTitle target_021b5d40      /* gComicWork.title */
#define gComicWorkPanelStarted target_021b8e24 /* gComicWork.panelStarted */
/* The word at gSaveManager + 0x23000 (SaveManager.savedCopy in
 * wwdiy/save.h), used here as a pointer to a comic: the screen asks to save
 * when the shown comic differs from it, so probably the last saved copy.
 * The job editor (ov015) uses it the same way. */
#define gComicSaved target_021c5d24
#define gSaveWriteRecord target_021cb850      /* data_021cb850, SaveManager.writeRecord */
#define SAVE_HIGH_WRITE_RECORD 0xB2C          /* writeRecord from gSaveManagerHigh */
#define SAVE_HIGH_SAVE_NEEDED 0xB08           /* SaveManager.dirty from gSaveManagerHigh */
#define SAVE_HIGH_COMIC_PAIR_SLOT 0xB38       /* SaveManager.pairSlot[SAVE_KIND_COMIC] */

/* The tab shown, enum ComicHomeTab (data_021a2c10). */
#define gComicHomeTab target_021a2c10
/* The guide's animation, as an offset from COMIC_GUIDE_ANIMATION
 * (data_021a2c18): COMIC_GUIDE_PANELS or COMIC_GUIDE_TITLE. */
#define gComicGuidePose target_021a2c18
/* The panel chosen (data_021a2c28): kept while the paint screen runs, and
 * the panel an import or paste goes to. */
#define gComicSelectedPanel target_021a2c28
/* Set while a panel is being imported from another comic (data_021a2b6e):
 * from the Import button until the panel is copied or no comic was chosen. */
#define gComicImporting target_021a2b6e

/* gEditLock (data_021a2c24) as this screen tests it. */
#define COMIC_EDIT_FREE 0
#define COMIC_EDIT_READ_ONLY 1         /* "Quit viewing comic?"; editing buttons hidden */
#define COMIC_EDIT_2 2                 /* 2-4: locked panels and title (ComicData.panelLocked, titleLocked) */
#define COMIC_EDIT_3 3                 /* the setup skips the guide's slide-in; meaning unknown */
#define COMIC_EDIT_4 4                 /* tested together with 0; meaning unknown */

/* Bytes of the global at data_0219f010 (layout unknown): set while the
 * saving window is open, cleared when it closes or the screen leaves. */
#define COMIC_SYSTEM_BUSY 0xD3

/* Scene modes passed to RequestSceneMode. */
#define COMIC_MODE_SHOP 4              /* ov002: choose the comic to import from */
#define COMIC_MODE_PAINT 11            /* ov017 paint screen */
#define COMIC_MODE_HOME 18             /* this screen */
#define COMIC_MODE_PLAYER 27           /* ov028 comic player (View) */
/* Ship: passed to SetSpriteAnimation (0x02002288, a scene manager call).
 * The screen keeps its tab and panel when the manager's current mode
 * (manager + 0x74) is this one on entry. */
#define COMIC_MODE_SHIP 28
#define COMIC_MANAGER_MODE 0x74

/* ---- Messages ---------------------------------------------------------- */
#define COMIC_MESSAGE_BANK 0x1A        /* MesgMTHW.bmg */
#define COMIC_HELP_BANK 0x1B           /* MesgMTHB.bmg */
#define COMIC_MSG_IMPORT_PANEL 0x1A0000   /* "Import this panel?" */
#define COMIC_MSG_PANEL_IMPORTED 0x1A0001 /* "You imported a panel!" */
#define COMIC_MSG_DELETE_PANEL 0x1A0002   /* "Delete this panel?" */
#define COMIC_MSG_QUIT_EDITING 0x1A0003   /* "Quit comic editing?" */
#define COMIC_MSG_CHANGES_LOST 0x1A0004   /* "Your changes will not be saved. OK?" */
#define COMIC_MSG_QUIT_VIEWING 0x1A0005   /* "Quit viewing comic?" */
#define COMIC_MSG_SAVE 0x1A0006           /* "Save?" */
#define COMIC_MSG_SHIP 0x1A0007           /* "Ship it?" */
#define COMIC_MSG_WHICH_PANEL 0x1A0008    /* "Import which panel?" */
#define COMIC_MSG_COPY_WHERE 0x1A0009     /* "Copy to where?" */
#define COMIC_MSG_NAME_COMIC 0x1A000A     /* "Name the comic." */
#define COMIC_MSG_HELP_IMPORT 0x1B0000    /* "Select the panel you want to import." */
#define COMIC_MSG_HELP_PANELS 0x1B0001    /* "Use four panels to create a comic. ..." */
#define COMIC_MSG_HELP_TITLE 0x1B0002     /* "Change the comic title here. ..." */
/* The saving window's text, bank 0 (MesgCommonW.bmg): "Saving comic!", or
 * after COMIC_BREAK_FRAMES of the counter at data_021a2cd4 + 0x18 a random
 * one of 5-7 ("How about taking a break?" and the like). */
#define COMIC_MSG_SAVING 2
#define COMIC_MSG_BREAK_FIRST 5
#define COMIC_MSG_BREAK_COUNT 3
#define COMIC_BREAK_FRAMES 108000      /* 30 minutes */

/* The arguments every prompt here passes to SizePromptToText after the
 * message: SceneBase.textFirstTile, unknown198, the open and close sounds
 * and the extra height (the menu_ui notes). ConfigurePromptActions_02038290
 * then opens it as a two-button choice (yes, no), ConfigurePromptWindow_02038514
 * with one button and ConfigurePromptWindow_020386ec with none (the
 * saving window). */
#define COMIC_PROMPT_ARGS 640, 1, 11, 12, 20

/* Sounds on SceneBase.sounds[0] (PlaySoundEffect). */
#define COMIC_SOUND_SWITCH_TAB 0xD
#define COMIC_SOUND_SELECT_PANEL 0xE
#define COMIC_SOUND_PANEL_ADDED 35     /* a panel pasted or imported */
#define COMIC_SOUND_PANEL_DELETED 36
#define COMIC_SOUND_SAVING 88
#define COMIC_SAVING_ANIMATION 0x53    /* the saving window's image */
/* data_020ca010, probably the menu music player: ResetMenuSoundState(.., 16)
 * before the screen fades out. */
#define COMIC_MUSIC_FADE_FRAMES 16
/* The fade: ShowControlWithParams(&fade, mode, COMIC_FADE_FRAMES, 1, 1). */
#define COMIC_FADE_IN 1
#define COMIC_FADE_OUT 2
#define COMIC_FADE_FRAMES 16
/* RestartControlAnimation(&base.control, n) before its `done` runs: 8
 * frames, or 32 after an import. */
#define COMIC_CONTROL_FRAMES 8
#define COMIC_CONTROL_FRAMES_LONG 32

/* ---- The callback table ------------------------------------------------
 * gComicHomeCallbacks (data_ov014_021e2c00, 56 entries): pointers to member
 * functions of the scene, stored with adjustment 0; a stored copy has the
 * adjustment lowered by SCENE_CALLBACK_ADJUST (wwdiy/scene.h). Buttons get
 * theirs from __sinit_ov014_021e293c. Entry 19 is not a callback: it holds
 * the names of the two tab backgrounds (MTH0.NSCR, MTH1.NSCR). Names after
 * the old name are the proposed ones. */
enum ComicHomeCallback {
    COMIC_CB_ASK_SHIP = 0,             /* SetupPrompt_021dff48, AskShipComic: menu button Ship */
    COMIC_CB_SELECT_PANEL_2 = 1,       /* SelectRecordTabWithSound, SelectComicPanel (also 2, 14, 31) */
    COMIC_CB_SELECT_PANEL_3 = 2,
    COMIC_CB_SELECT_IMPORT_2 = 3,      /* SelectRecordTabWithSoundB, SelectImportPanel (also 4, 5, 51) */
    COMIC_CB_SELECT_IMPORT_3 = 4,
    COMIC_CB_SELECT_IMPORT_1 = 5,
    COMIC_CB_PRESS_VIEW = 6,           /* ActivateButtonAndResetCursorH, PressViewComic: menu button View */
    COMIC_CB_PRESS_QUIT = 7,           /* InitSceneWithArgs_021dfdac, PressQuitComicHome: menu button Quit */
    COMIC_CB_START_COPY = 8,           /* HighlightAvailableRecordSlot, StartComicPanelCopy */
    COMIC_CB_EDIT_TITLE = 9,           /* OpenSceneTextEditor_021e1110, OpenComicTitleKeyboard */
    COMIC_CB_TITLE_PRESSED = 10,       /* DoNothing_021e0ae4: the title sprite */
    COMIC_CB_OPEN_IMPORT_PICKER = 11,  /* OpenRecordSlotPicker, OpenImportPanelPicker */
    COMIC_CB_PRESS_CANCEL_COPY = 12,   /* StartTransitionAndSetCursor_021e08d0, PressCancelCopy */
    COMIC_CB_WARN_CHANGES_LOST = 13,   /* SetupPrompt_021e02fc, WarnComicChangesLost */
    COMIC_CB_SELECT_PANEL_1 = 14,
    COMIC_CB_PRESS_IMPORT = 15,        /* UpdateSceneControls_021e0538, PressImportPanel */
    COMIC_CB_PRESS_DRAW = 16,          /* ActivateSelectedRecordTab, PressPaintComicButton: Draw */
    COMIC_CB_SAVE_BEFORE_QUIT = 17,    /* OpenRecordPanelPrompt, OpenComicSavingWindow */
    COMIC_CB_LEAVE = 18,               /* StartSceneTransition, LeaveComicHome (also 42) */
    COMIC_CB_TAB_BACKGROUNDS = 19,     /* not a callback */
    COMIC_CB_CLOSE = 20,               /* CommitSceneAndSaveIfDirty, CloseComicHome */
    COMIC_CB_TITLE_DONE = 21,          /* RefreshRecordTabControls, ShowComicHomeControls (also 22) */
    COMIC_CB_TITLE_CANCELLED = 22,
    COMIC_CB_CANCEL_TITLE = 23,        /* UpdateSceneControls_021e1274, CancelComicTitle */
    COMIC_CB_ASK_DELETE = 24,          /* SetupPrompt_021e05c0, AskDeleteComicPanel */
    COMIC_CB_PRESS_EDIT = 25,          /* ActivateSelectedRecordTab, PressPaintComicButton: Edit */
    COMIC_CB_SHOW_IMPORTED = 26,       /* RefreshRecordTabScreenState, ShowImportedComicPanel */
    COMIC_CB_SAY_IMPORTED = 27,        /* UpdateControlCallbacks_021e102c, ShowPanelImportedMessage */
    COMIC_CB_IMPORT = 28,              /* FinishSceneRecordSwitch, ImportComicPanel */
    COMIC_CB_ASK_SAVE = 29,            /* SetupPanelState_021dfdd8, AskSaveComic: menu button Save */
    COMIC_CB_CHOOSE_OTHER_COMIC = 30,  /* SetSceneModeAndGlobals, ReturnToImportShop */
    COMIC_CB_SELECT_PANEL_0 = 31,
    COMIC_CB_END_COPY = 32,            /* SelectRecordTabAndMoveCursor, EndComicPanelCopy (also 37) */
    COMIC_CB_DELETE = 33,              /* RefreshRecordPlaybackTab, DeleteComicPanelAndRefresh */
    COMIC_CB_PASTE = 34,               /* CreationButtonPressHandler, PasteComicPanel */
    COMIC_CB_PAINT_PANEL = 35,         /* ClearRecordSlotAndChangeMode, OpenComicPanelPainter */
    COMIC_CB_ASK_QUIT = 36,            /* ShowRecordConfirmation, AskQuitComicHome */
    COMIC_CB_END_COPY_2 = 37,
    COMIC_CB_OPEN_IMPORT_SHOP = 38,    /* RequestSceneModeChange_021e1694, OpenImportShop */
    COMIC_CB_ASK_IMPORT = 39,          /* UpdateSceneControls_021e0da4, AskImportComicPanel */
    COMIC_CB_SAVED_LEAVE = 40,         /* StartSceneTransitionClearFlag, FinishSaveAndLeave */
    COMIC_CB_ASK_SAVE_BEFORE_QUIT = 41, /* SetupPanelState_021e0200, AskSaveBeforeQuit */
    COMIC_CB_LEAVE_2 = 42,
    COMIC_CB_SHIP = 43,                /* ExitToNextScene, ShipComic */
    COMIC_CB_START_SHIP = 44,          /* StartFadeSetCursorAndResetSound_021e001c, StartShipComic */
    COMIC_CB_VIEW = 45,                /* ChangeSceneAndClearFlag, ViewComic */
    COMIC_CB_SAVE = 46,                /* OpenRecordPanelPrompt, OpenComicSavingWindow */
    COMIC_CB_SAVED = 47,               /* RestoreSaveDataBufferSlot2, FinishComicSave */
    COMIC_CB_SWITCH_TAB = 48,          /* SelectTabWithSound, SwitchComicHomeTab */
    COMIC_CB_GUIDE_ARRIVED = 49,       /* ShowIndexedSpriteFrame_021dfd2c, ShowGuidePose (also 50) */
    COMIC_CB_GUIDE_ARRIVED_2 = 50,
    COMIC_CB_SELECT_IMPORT_0 = 51,
    COMIC_CB_PRESS_OTHER_COMIC = 52,   /* StartFadeAndSetCursor_021e0cc0, PressOtherComic */
    COMIC_CB_PRESS_COPY = 53,          /* UpdateSceneControls_021e0694, PressCopyPanel */
    COMIC_CB_COMMIT_TITLE = 54,        /* CommitEditedSceneText_021e12ec, CommitComicTitle */
    COMIC_CB_PRESS_IMPORT_OK = 55      /* UpdateSceneControls_021e0d28, PressImportPanelOk */
};
#define COMIC_HOME_CALLBACKS 56
#define gComicHomeCallbacks target_021e2c00  /* data_ov014_021e2c00 */

/* ---- Indexes and animations ---------------------------------------------- */
enum ComicHomeTab {
    COMIC_TAB_PANELS = 0,
    COMIC_TAB_TITLE = 1
};
#define COMIC_HOME_TABS 2

/* menuButtons (layout data_ov014_021e335c). */
enum ComicMenuButton {
    COMIC_BUTTON_QUIT = 0,
    COMIC_BUTTON_SAVE = 1,             /* hidden while read-only, as are 2 and 3 */
    COMIC_BUTTON_VIEW = 2,
    COMIC_BUTTON_SHIP = 3
};
#define COMIC_MENU_BUTTONS 4
/* emptyButtons (layout data_ov014_021e2e9c), shown for an unused panel. */
#define COMIC_BUTTON_DRAW 0
#define COMIC_BUTTON_IMPORT 1
/* panelButtons (layout data_ov014_021e30a4), shown for a used panel. */
#define COMIC_BUTTON_EDIT 0            /* animation 2 while the panel is locked, else 0 */
#define COMIC_BUTTON_COPY 1            /* shown while an unlocked panel is unused */
#define COMIC_BUTTON_DELETE 2          /* hidden while read-only */
#define COMIC_EDIT_LOCKED_ANIMATION 2
/* copyButtons (layout data_ov014_021e2f1c), shown while copying. */
#define COMIC_BUTTON_PASTE 0
#define COMIC_BUTTON_CANCEL_COPY 1
/* panelSprites (layout data_ov014_021e345c) and importSprites
 * (data_ov014_021e369c): for panel p, [p] its thumbnail (a button),
 * [COMIC_MARK + p] a mark shown on the chosen one (SetEntryAnimation 1),
 * [COMIC_CURSOR] the cursor moved to the chosen one. */
#define COMIC_MARK 4
#define COMIC_CURSOR 8
#define COMIC_PANEL_SPRITES 9
#define COMIC_IMPORT_OTHER 9           /* back to the shop for another comic */
#define COMIC_IMPORT_OK 10             /* shown when a panel can be imported */
#define COMIC_IMPORT_SPRITES 11
/* The palette (OAM attribute 2 bits 12-15) of a panel thumbnail while
 * copying: COMIC_PALETTE_SOURCE on the panel copied, COMIC_PALETTE_USED on
 * the used ones, which are also locked. */
#define COMIC_PALETTE_SOURCE 1
#define COMIC_PALETTE_USED 2
/* headerSprites (layout data_ov014_021e283c): [1] the title,
 * [2] SaveManager.pairSlot[2] (2 when not editing), [3] gEditLock. */
#define COMIC_HEADER_TITLE 1
#define COMIC_HEADER_SLOT 2
#define COMIC_HEADER_LOCK 3
#define COMIC_HEADER_SPRITES 4
/* titleSprites (layout data_ov014_021e2f9c): [0] the title. */
#define COMIC_TITLE_SPRITE 0
/* The guide (layout data_ov014_021e273c), which slides in from the left;
 * its animation is COMIC_GUIDE_ANIMATION + gComicGuidePose. */
#define COMIC_GUIDE_ANIMATION 0x4B
#define COMIC_GUIDE_PANELS 1
#define COMIC_GUIDE_TITLE 5
/* The large panel on sub BG0: drawn with colour COMIC_PREVIEW_COLOR at
 * tile (4, 4) of the layer, in a frame of COMIC_PREVIEW_FRAME_WIDTH x
 * ..._HEIGHT tiles at (3, 3). */
#define COMIC_PREVIEW_COLOR 14
#define COMIC_PREVIEW_X 4
#define COMIC_PREVIEW_Y 4
#define COMIC_PREVIEW_FRAME_X 3
#define COMIC_PREVIEW_FRAME_Y 3
#define COMIC_PREVIEW_FRAME_WIDTH 26
#define COMIC_PREVIEW_FRAME_HEIGHT 18
/* The keyboard: its layout (InitializeNameKeyboardLayout(keyboard, 880,
 * 12, 104, 52)), as the other title keyboards. */
#define COMIC_KEYBOARD_ARGS 880, 12, 104, 52

/* ---- Controls ---------------------------------------------------------- */

/* A page tab: a 0x174-byte button (ConstructDerivedObject,
 * DestructWidget_020129c0). */
typedef struct ComicTab {
    MenuSprite sprite;
    unsigned char pad170[4];
} ComicTab;
COMIC_HOME_CHECK(sizeof(ComicTab) == 0x174);

/* OAM attribute 2 (MenuSprite.attributes) as bit fields. */
typedef struct ComicSpriteAttributes {
    unsigned short tile : 10;
    unsigned short priority : 2;
    unsigned short palette : 4;
} ComicSpriteAttributes;

/* The 0xE8-byte group in front of the tabs (InitCallbackWidget,
 * DestructWidgetBase_02012a18): `selected` is the tab pressed. */
typedef struct ComicTabGroup {
    unsigned char head[0x20];
    unsigned char flags;           /* 0x20 SCENE_CONTROL_LOCKED */
    unsigned char head21[0xD6 - 0x21];
    short selected;                /* 0xD6 */
    unsigned char padD8[0xE8 - 0xD8];
} ComicTabGroup;
COMIC_HOME_FIELD(ComicTabGroup, flags, 0x20);
COMIC_HOME_FIELD(ComicTabGroup, selected, 0xD6);
COMIC_HOME_CHECK(sizeof(ComicTabGroup) == 0xE8);

/* The saving window (MenuPromptSprite, wwdiy/menu_ui.h), placed at (128, 108)
 * and opened by ConfigurePromptWindow_020386ec; the screen's frame update calls
 * IncrementCounter only while its state is 0. */

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* The lesson script (InitPromptSprite, DestructTextPanel): set up only
 * when CheckScriptSceneReady says a script runs; it gets pointers to the
 * scene's prompt parts (RecordHomeScript in wwdiy/record_home.h). */
typedef struct ComicScript {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0xD8 - 0x5C];
    unsigned short unknownD8;      /* 0xD8 0x280 at setup */
    unsigned char padDA[0x110 - 0xDA];
    void *windowFrame;             /* 0x110 ComicHome.windowFrame */
    void *promptList;              /* 0x114 SceneBase.promptList */
    void *fade;                    /* 0x118 ComicHome.fade */
    void *panel;                   /* 0x11C SceneBase.panel */
    void *sprite;                  /* 0x120 ComicHome.scriptSprite */
    void *text;                    /* 0x124 ComicHome.scriptText */
    unsigned char pad128[0x30C - 0x128];
} ComicScript;
COMIC_HOME_FIELD(ComicScript, unknownD8, 0xD8);
COMIC_HOME_FIELD(ComicScript, windowFrame, 0x110);
COMIC_HOME_FIELD(ComicScript, text, 0x124);
COMIC_HOME_CHECK(sizeof(ComicScript) == 0x30C);

/* The tile placement of the large panel (InitWidgetArray at construction,
 * InitPreviewDescriptor, DrawTileGraphicToLayers): word 0 points at the
 * image drawn. */
typedef struct ComicPreviewView {
    CanvasSurface *image;
    unsigned char pad4[0xC - 0x4];
} ComicPreviewView;
COMIC_HOME_CHECK(sizeof(ComicPreviewView) == 0xC);

/* The scene's help text is SceneBase.helpText (wwdiy/scene.h); ResetScrollState
 * restarts it. */

/* ---- The scene -------------------------------------------------------------
 * Each SceneList is followed by the sprites attached to it; each list is
 * shown or hidden as a whole (SetControlVisibility). */
typedef struct ComicHome {
    SceneBase base;
    SceneSpriteSet sprites;        /* 0x24C8 MTH.NCER / MTH.NANR */
    CanvasSurface windowImage;     /* 0x24D8 MBaseBWindow0.NCGR (DrawEditorPromptBackground) */
    /* 0x2500 the chosen panel, drawn large on sub BG0 (DrawComicPanelPreview);
     * 24 x 16 tiles. */
    CanvasSurface preview;
    /* 0x2528 the panels' thumbnails, 8 x 8 tiles each (drawn by
     * func_ov014_021e1f4c, not matched). */
    CanvasSurface thumbnails[COMIC_HOME_PANELS];
    /* 0x25C8 0x14-byte tilemaps (ConstructSceneControlBase,
     * LoadScreenTilemap): the frame around the large panel (MTHCanvas.NSCR). */
    unsigned char previewFrame[0x14];
    unsigned char tabBackgrounds[COMIC_HOME_TABS][0x14]; /* 0x25DC MTH0.NSCR, MTH1.NSCR on main BG0 */
    unsigned char windowFrame[0x14];       /* 0x2604 MBaseWindow1.NSCR, the prompts' frame */
    unsigned char windowFrameAlt[0x14];    /* 0x2618 MBaseWindow2.NSCR, the delete prompt's */
    ComicTabGroup tabGroup;                /* 0x262C its handler is COMIC_CB_SWITCH_TAB */
    ComicTab tabs[COMIC_HOME_TABS];        /* 0x2714 */
    SceneList menuList;                    /* 0x29FC */
    MenuSprite menuButtons[COMIC_MENU_BUTTONS]; /* 0x2AD4 enum ComicMenuButton */
    SceneList emptyList;                   /* 0x3094 panels tab, unused panel */
    MenuSprite emptyButtons[2];            /* 0x316C COMIC_BUTTON_DRAW, COMIC_BUTTON_IMPORT */
    SceneList panelButtonList;             /* 0x344C panels tab, used panel */
    MenuSprite panelButtons[3];            /* 0x3524 COMIC_BUTTON_EDIT, _COPY, _DELETE */
    SceneList copyList;                    /* 0x3974 while copying */
    MenuSprite copyButtons[2];             /* 0x3A4C COMIC_BUTTON_PASTE, _CANCEL_COPY */
    SceneList panelList;                   /* 0x3D2C panels tab */
    MenuSprite panelSprites[COMIC_PANEL_SPRITES]; /* 0x3E04 COMIC_MARK, COMIC_CURSOR */
    SceneList titleList;                   /* 0x4AF4 title tab */
    MenuSprite titleSprites[2];            /* 0x4BCC COMIC_TITLE_SPRITE */
    SceneList importList;                  /* 0x4EAC the import picker */
    MenuSprite importSprites[COMIC_IMPORT_SPRITES]; /* 0x4F84 as panelSprites, COMIC_IMPORT_* */
    /* 0x5F54 a bar at the top (title, slot, lock); the scene's virtual
     * slots 14 and 15 move it to y -32 and back (MoveWidgetToAbsolutePositionAlt). */
    SceneList headerList;
    MenuSprite headerSprites[COMIC_HEADER_SPRITES]; /* 0x602C COMIC_HEADER_* */
    SceneList guideList;                   /* 0x65EC */
    MenuSprite guide;                      /* 0x66C4 COMIC_GUIDE_ANIMATION + gComicGuidePose */
    MenuPromptSprite savingWindow;         /* 0x6834 */
    SceneFade fade;                        /* 0x69C4 */
    MenuSprite scriptSprite;               /* 0x6AA0 given to the script */
    MenuMask scriptText;                   /* 0x6C10 the script's text box */
    ComicScript script;                    /* 0x7000 */
    ComicPreviewView previewView;          /* 0x730C */
    Keyboard keyboard;                     /* 0x7318 the title keyboard (wwdiy/menu_ui.h) */
    /* 0x12964 the panel being copied while copying (panelSprites shows
     * it with COMIC_PALETTE_SOURCE), -1 otherwise. */
    int copySource;
    /* 0x12968 the panel shown large: the chosen panel, or in the import
     * picker the chosen panel of the other comic. */
    int shownPanel;
    /* 0x1296C the virtual base (ConstructResourceHandle, built first): its
     * vtable. The code finds it through vtable[-3]. */
    void *virtualBase;
} ComicHome;
COMIC_HOME_FIELD(ComicHome, sprites, 0x24C8);
COMIC_HOME_FIELD(ComicHome, windowImage, 0x24D8);
COMIC_HOME_FIELD(ComicHome, preview, 0x2500);
COMIC_HOME_FIELD(ComicHome, preview.format, 0x2514);
COMIC_HOME_FIELD(ComicHome, thumbnails, 0x2528);
COMIC_HOME_FIELD(ComicHome, previewFrame, 0x25C8);
COMIC_HOME_FIELD(ComicHome, tabBackgrounds, 0x25DC);
COMIC_HOME_FIELD(ComicHome, windowFrame, 0x2604);
COMIC_HOME_FIELD(ComicHome, windowFrameAlt, 0x2618);
COMIC_HOME_FIELD(ComicHome, tabGroup, 0x262C);
COMIC_HOME_FIELD(ComicHome, tabGroup.selected, 0x2702);
COMIC_HOME_FIELD(ComicHome, tabs, 0x2714);
COMIC_HOME_FIELD(ComicHome, menuList, 0x29FC);
COMIC_HOME_FIELD(ComicHome, menuButtons, 0x2AD4);
COMIC_HOME_FIELD(ComicHome, menuButtons[COMIC_BUTTON_SAVE], 0x2C44);
COMIC_HOME_FIELD(ComicHome, emptyList, 0x3094);
COMIC_HOME_FIELD(ComicHome, emptyButtons, 0x316C);
COMIC_HOME_FIELD(ComicHome, panelButtonList, 0x344C);
COMIC_HOME_FIELD(ComicHome, panelButtons, 0x3524);
COMIC_HOME_FIELD(ComicHome, panelButtons[COMIC_BUTTON_DELETE], 0x3804);
COMIC_HOME_FIELD(ComicHome, copyList, 0x3974);
COMIC_HOME_FIELD(ComicHome, copyButtons, 0x3A4C);
COMIC_HOME_FIELD(ComicHome, panelList, 0x3D2C);
COMIC_HOME_FIELD(ComicHome, panelSprites, 0x3E04);
COMIC_HOME_FIELD(ComicHome, panelSprites[COMIC_CURSOR], 0x4984);
COMIC_HOME_FIELD(ComicHome, titleList, 0x4AF4);
COMIC_HOME_FIELD(ComicHome, titleSprites, 0x4BCC);
COMIC_HOME_FIELD(ComicHome, importList, 0x4EAC);
COMIC_HOME_FIELD(ComicHome, importSprites, 0x4F84);
COMIC_HOME_FIELD(ComicHome, importSprites[COMIC_CURSOR], 0x5B04);
COMIC_HOME_FIELD(ComicHome, importSprites[COMIC_CURSOR].id, 0x5BC0);
COMIC_HOME_FIELD(ComicHome, importSprites[COMIC_IMPORT_OTHER], 0x5C74);
COMIC_HOME_FIELD(ComicHome, importSprites[COMIC_IMPORT_OK], 0x5DE4);
COMIC_HOME_FIELD(ComicHome, headerList, 0x5F54);
COMIC_HOME_FIELD(ComicHome, headerSprites, 0x602C);
COMIC_HOME_FIELD(ComicHome, headerSprites[COMIC_HEADER_TITLE], 0x619C);
COMIC_HOME_FIELD(ComicHome, headerSprites[COMIC_HEADER_LOCK], 0x647C);
COMIC_HOME_FIELD(ComicHome, guideList, 0x65EC);
COMIC_HOME_FIELD(ComicHome, guide, 0x66C4);
COMIC_HOME_FIELD(ComicHome, guide.image, 0x678C);
COMIC_HOME_FIELD(ComicHome, savingWindow, 0x6834);
COMIC_HOME_FIELD(ComicHome, savingWindow.state, 0x69A4);
COMIC_HOME_FIELD(ComicHome, fade, 0x69C4);
COMIC_HOME_FIELD(ComicHome, fade.done, 0x6A78);
COMIC_HOME_FIELD(ComicHome, scriptSprite, 0x6AA0);
COMIC_HOME_FIELD(ComicHome, scriptText, 0x6C10);
COMIC_HOME_FIELD(ComicHome, script, 0x7000);
COMIC_HOME_FIELD(ComicHome, previewView, 0x730C);
COMIC_HOME_FIELD(ComicHome, keyboard, 0x7318);
COMIC_HOME_FIELD(ComicHome, keyboard.okButton, 0x11F48);
COMIC_HOME_FIELD(ComicHome, keyboard.onConfirm, 0x12948);
COMIC_HOME_FIELD(ComicHome, keyboard.randomText, 0x12960);
COMIC_HOME_FIELD(ComicHome, copySource, 0x12964);
COMIC_HOME_FIELD(ComicHome, shownPanel, 0x12968);
COMIC_HOME_FIELD(ComicHome, virtualBase, 0x1296C);
COMIC_HOME_FIELD(ComicHome, base.helpText, 0x22E4);
#define COMIC_HELP(home) SCENE_HELP_TEXT(&(home)->base)
/* SceneBase.widgets[0] byte 0x2C, bit 0 of which SetAnimationActive
 * writes: set while a message is shown on the prompt background and
 * cleared when it goes. */
#define COMIC_WIDGET_ACTIVE_BYTE 0x2C
/* That byte, addressed from the scene: the form through &widgets[0]
 * compiles differently. */
#define COMIC_WIDGET_ACTIVE_FLAGS(home)     ((unsigned char *)(home) + (unsigned long)&((SceneBase *)0)->widgets[0] + COMIC_WIDGET_ACTIVE_BYTE)

#endif
