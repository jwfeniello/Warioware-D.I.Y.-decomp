/* The shop (ov002): the screen whose resources are Menu/Shop (ShopHBack,
 * ShopBooth*, ShopRack*, ShopBoard, class name "CShop::CStagePlate"). From
 * its home view the player moves between four booths laid out 2 x 2: game
 * (G), record (R) and comic (M), the SaveKind order, and a fourth one (I)
 * whose backdrop is the board (ShopBBoard, ShopBoardBack). The game booth
 * has 22 stages, each with three best scores in the save
 * (SaveRecord.menuEntryState and menuEntryScores in wwdiy/save.h); the scene
 * ranks scores into top-five tables. ov029 (record rating) sits right after
 * ov002 in memory; UpdateDailyRecords calls its RollRecordRatingBonus.
 * Notes: scratchpad mnotes/ov002.md (to become docs/game_menus.md).
 *
 * The scene object is laid out from its constructor (0x021de824) and
 * destructor (DestructMenuScene, 0x021dee74). Members are named after what
 * the code shows; names with an offset in them (list275C) are members whose
 * use is not known yet. The control classes of the main binary (widget
 * lists, widgets) are the types of wwdiy/scene.h and the sprites and the
 * keyboard those of wwdiy/menu_ui.h; the other classes of main
 * 0x02038000-0x02048000 (the case, the text widget, the shelf) are not laid
 * out there yet, so this header names only the fields ov002 uses.
 * SHOP_FIELD checks each named field's offset when a source includes this
 * header.
 *
 * Two shapes compile differently from the retail code in some functions
 * and are kept there: an address given as scene + SHOP_OFFSET(field) in an
 * integer expression (write the literal offset), and a store through
 * gScreens typed as ScreenSettings (HighlightSelectedMenuMode declares it
 * as an int array and does not include this header).
 *
 * To add a field: split the pad that covers its offset and add a check.
 * C and C++ compatible, plain C types only. */
#ifndef WWDIY_SHOP_H
#define WWDIY_SHOP_H
#include "wwdiy/menu_ui.h"

#define SHOP_CAT2(a, b) a##b
#define SHOP_CAT(a, b) SHOP_CAT2(a, b)
#define SHOP_FIELD(type, field, offset) \
    typedef char SHOP_CAT(shop_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define SHOP_CHECK(condition) \
    typedef char SHOP_CAT(shop_check_, __LINE__)[(condition) ? 1 : -1]
#define SHOP_OFFSET(field) ((unsigned long)&((ShopScene *)0)->field)
#define SHOP_COUNT(array) (sizeof(array) / sizeof((array)[0]))

/* ---- Globals (main binary) ----------------------------------------------
 * The shop keeps its position in globals, so it comes back to the same
 * place. Names are proposals (renames file); the declarations stay in each
 * source because their types differ between sources. */
/* data_020c0b64: the view (enum ShopView). The start routine and
 * SlideToAdjacentMenuPage set it; ShowSceneGridMenuScreen copies it to
 * ShopScene.view, and SetMenuDisplayStateAndZoom and
 * LoadMenuScreenBackgrounds take it as their page. */
#define gShopView target_020c0b64
/* data_021a2bdc: the booth, 0-3, on a 2 x 2 grid: SlideToAdjacentMenuPage
 * moves it by 2 for up and down and by 1 for left and right. Indexes the
 * per-booth resources (ShopBBackT{G,R,M,I}, ShopBooth{G,R,M,I}). */
#define gShopBooth target_021a2bdc
/* data_021a2c04: the SaveKind the booth shows: the booth for 0-2, 0 for
 * booth 3 (SlideToAdjacentMenuPage, SelectMenuCategoryAndLoad). */
#define gShopKind target_021a2c04
/* data_021a2c60: how the shop was entered. The shop is scene mode 4: the
 * screens that request it set this first, with data_021a2b94 (the booth
 * or kind to show), data_021a2b98 (a message), data_020c0b55 (reset the
 * shop's position) and the flags data_021a2b67, data_020c0b56 and
 * data_021a2b68. ov001 (main menu) sets mode 0, ov016 mode 1, ov008,
 * ov012, ov014 and ov018 mode 2. In mode 0 the stage tutorials 0x18-0x1A
 * can start; mode 1 enters the shelf, mode 2 a booth or the shelf (the
 * start routine, 0x021df79c), and with mode 2 the booth tilemaps are the
 * second set (ShopBooth*1). */
#define gShopEntryMode target_021a2c60
#define gShopEntryBooth target_021a2b94   /* data_021a2b94, above */
/* data_020c0b55: set by the requesting screen when the shop should start
 * from its entry mode's default place: the start routine then resets
 * gShopView, gShopBooth, gShopKind, gShopOption and the positions. */
#define gShopFreshEntry target_020c0b55
/* data_021a2be0: the option chosen in a booth: SelectSingleMenuOptionIfChanged
 * compares an option sprite's id with it, LoadMenuSlotTilemap picks the
 * rack tilemap by it and HandleMenuSlotZoomButton shows view 5 + it. */
#define gShopOption target_021a2be0
/* data_021a2c7c and data_021a2cc4: the shelf position kept between visits
 * (SaveSceneStateAndRelease copies Shelf.page and .selected into them in
 * view 4). Other views use them too: gShopShelfPage is the selected tab of
 * tabSprites[3]-[5] (SelectMenuEntryTab), and gShopSlot the selected entry
 * of the entry list (MoveMenuEntryCursor moves the cursor to
 * entrySprites[gShopSlot]) or the selected stage (SelectEntryIfAvailable). */
#define gShopShelfPage target_021a2c7c
#define gShopSlot target_021a2cc4
/* data_021a2cc0: the tab of the entry list (MoveMenuEntryCursor sets it from
 * the pressed sprite's id). */
#define gShopEntryTab target_021a2cc0
/* The view (gShopView, ShopScene.view): the page argument of
 * LoadMenuScreenBackgrounds, which loads these screens for it. */
enum ShopView {
    SHOP_VIEW_HOME = 0,          /* ShopHBack, ShopBlind, ShopHSelect; ShowSceneSelectionControls */
    SHOP_VIEW_HOME_OPEN = 1,     /* the same without the blind; SelectFourOptionMenuEntry */
    SHOP_VIEW_BOOTH = 2,         /* booths 0-2: SelectMenuCategory */
    SHOP_VIEW_FOURTH_BOOTH = 3,  /* booth 3: SelectSingleMenuOption */
    SHOP_VIEW_SHELF = 4          /* ShopBShelf, ShopFrame, ShopRack*; 5-7 are entered as 5 + data_021a2be0 */
};
#define SHOP_BOOTHS 4
#define SHOP_BOOTH_COLUMNS 2
/* The arrows of a booth view, ShopScene.categorySprites[7]-[10], in the
 * order SlideToAdjacentMenuPage reads their ids (id - SHOP_ARROW_UP); each
 * is shown only where a booth lies that way. [11]-[14] are shown with
 * [7]-[10] (SetMenuCategoryControlVisibility). */
enum ShopArrow {
    SHOP_ARROW_UP = 7,           /* booth - 2 */
    SHOP_ARROW_DOWN = 8,         /* booth + 2 */
    SHOP_ARROW_LEFT = 9,         /* booth - 1 */
    SHOP_ARROW_RIGHT = 10        /* booth + 1 */
};
#define SHOP_ARROW_MARKS 11      /* categorySprites[11]-[14] */

/* A word of gScreens (wwdiy/scene.h) at a byte offset from gScreens[0],
 * for the ScreenSettings fields scene.h does not name yet (0x114 and the
 * sub screen's fields from 0x128 on). */
#define SHOP_SCREEN_WORD(offset) (*(int *)((unsigned char *)gScreens + (offset)))

/* The control a scene step runs on (the second argument of the steps in
 * gShopSteps). The control classes of wwdiy/scene.h share these slots;
 * steps clear `done` (or `step`) to stop being called. */
typedef struct ShopControl {
    void *vtable;
    unsigned char pad4[0x20 - 0x4];
    /* 0x20 control flags (SCENE_CONTROL_LOCKED; ResetWidgetCallbacks sets
     * bit 7 as a bit field). */
    unsigned char flags;
    unsigned char pad21[0x58 - 0x21];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback callback6C;      /* 0x6C */
    unsigned char pad74[0xAC - 0x74];
    SceneCallback callbackAC;      /* 0xAC */
    SceneCallback done;            /* 0xB4 called when its animation ends */
} ShopControl;
SHOP_FIELD(ShopControl, flags, 0x20);
SHOP_FIELD(ShopControl, step, 0x5C);
SHOP_FIELD(ShopControl, callback6C, 0x6C);
SHOP_FIELD(ShopControl, callbackAC, 0xAC);
SHOP_FIELD(ShopControl, done, 0xB4);

/* ---- Tables (ov002 data) --------------------------------------------------
 * data_ov002_021ef7c0: the scene's callback table (SceneCallback entries
 * with adjustment 0; a stored copy has SCENE_CALLBACK_ADJUST subtracted,
 * as with gSceneSteps). The entries the sources store, by index: */
enum ShopStep {
    SHOP_STEP_APPLY_WIDGET_MODE = 2,       /* ApplySelectedWidgetMode */
    SHOP_STEP_WIDGET_BOUNDS = 13,          /* ComputeWidgetAbsoluteBounds */
    SHOP_STEP_FOUR_OPTION_SCREEN = 15,     /* ShowFourOptionMenuScreen */
    SHOP_STEP_SCROLL_FROM_WIDGET = 17,     /* SetScrollOffsetFromWidget */
    SHOP_STEP_FADE_AND_SET_CURSOR = 22,    /* StartFadeAndSetCursor_021e2a44 */
    SHOP_STEP_FADE_AND_SET_CURSOR_B = 23,  /* the same */
    SHOP_STEP_ENTER_VIEW = 24,             /* InitRecordMenuScene */
    SHOP_STEP_RESET_SCENE_STATE = 28,      /* ResetMenuSceneState */
    SHOP_STEP_START_STAT_DELAY = 29,       /* InitControlAndSetCallback6574 */
    SHOP_STEP_RESET_FADE = 30,             /* ResetWidgetMotion */
    SHOP_STEP_LOSE_HELD_ITEM = 35,         /* ShowShopRecordResultPrompt */
    SHOP_STEP_PLAY_ITEM = 36,              /* StartMenuSelectionDetail */
    SHOP_STEP_DELETE_ITEM = 37,            /* SaveMenuAndClearTileCell */
    SHOP_STEP_PLAY_ITEM_B = 39,            /* StartMenuSelectionDetail */
    SHOP_STEP_UPDATE_CURSOR_B = 41,        /* UpdateMenuCursorSelection */
    SHOP_STEP_SELECTED_MESSAGE = 46,       /* ShowSelectedMenuMessage */
    SHOP_STEP_FADE_AND_SET_CURSOR_C = 54,  /* the same */
    SHOP_STEP_BG_SCROLL_FROM_OBJECT = 55,  /* SetBgScrollFromObjectPos */
    SHOP_STEP_RECORD_ACTIONS = 56,         /* RefreshRecordMenuActions */
    SHOP_STEP_ACTIVATE_CURSOR = 57,        /* ActivateMenuCursorSelection */
    SHOP_STEP_FINISH_ROUND = 58,           /* FinishRoundAndStartCursorTransition */
    SHOP_STEP_PLATE_SHOWN = 62,            /* SetBgScrollOffsetAndClearCallbacks */
    SHOP_STEP_RESET_GLOBAL_556C = 63,      /* UpdateAndResetGlobal_021e556c */
    SHOP_STEP_START_SCORE_DELAY = 64,      /* InitControlAndSetCallback65B4 */
    SHOP_STEP_RESET_GLOBAL_556C_B = 65,    /* UpdateAndResetGlobal_021e556c */
    SHOP_STEP_RESET_GLOBAL_54AC = 67,      /* UpdateAndResetGlobal_021e54ac */
    SHOP_STEP_CLEAR_BG_FLAG = 71,          /* CallClearBgFlagAndCallbacks */
    SHOP_STEP_INIT_SLOT_DISPLAY = 72,      /* InitMenuSlotDisplay */
    SHOP_STEP_BG_SCROLL_FROM_X = 73,       /* SetBgScrollFromControlX */
    SHOP_STEP_RELEASE_B = 75,              /* SaveAndReleaseScene */
    SHOP_STEP_PANEL_AND_SET_POS_C = 76,    /* RefreshMenuPanelAndSetPos */
    SHOP_STEP_ITEM_AVAILABILITY = 77,      /* RefreshMenuRecordAvailability */
    SHOP_STEP_RELEASE_C = 82,              /* SaveAndReleaseScene */
    SHOP_STEP_EDIT_RECORD_MUSIC = 83,      /* SaveAndCloseScene: scene mode 0x11 */
    SHOP_STEP_COMMIT_SELECTION_SET = 85,   /* CommitSceneSelection_021e4f28 */
    SHOP_STEP_COMMIT_SELECTION_CLEAR = 87, /* CommitSceneSelection_021e4eac */
    SHOP_STEP_APPLY_THEME = 91,            /* ApplySelectedMenuBadge */
    SHOP_STEP_CLEAR_SCORES = 92,           /* SaveCurrentSelection */
    SHOP_STEP_PLAY_STAGE = 93,             /* HandleMenuBadgeSelection */
    SHOP_STEP_PLAY_STAGE_B = 99,           /* HandleMenuBadgeSelection */
    SHOP_STEP_HOME_OPTIONS = 100,          /* SelectFourOptionMenuEntryVisual */
    SHOP_STEP_CATEGORY_AND_LOAD = 101,     /* SelectMenuCategoryAndLoad */
    SHOP_STEP_PANEL_AND_SET_POS = 103,     /* RefreshMenuPanelAndSetPos */
    SHOP_STEP_PANEL_WHEN_READY = 104,      /* RefreshMenuPanelWhenReady */
    SHOP_STEP_UNLOCK_STAGE_5 = 114,        /* RestartMenuControlAnimationA87 */
    SHOP_STEP_PANEL_AND_SET_POS_B = 115,   /* RefreshMenuPanelAndSetPos */
    SHOP_STEP_RESTORE_DISPLAY = 116,       /* RestoreDisplayAndClearCallback */
    SHOP_STEP_RELEASE = 120,               /* SaveAndReleaseScene */
    SHOP_STEP_EDIT_ITEM = 123,             /* StartSelectedMenuSequence */
    SHOP_STEP_PREPARE_PANEL = 126,         /* PrepareSelectedEntryPanel */
    SHOP_STEP_APPLY_WIDGET_MODE_B = 128,   /* ApplySelectedWidgetMode */
    SHOP_STEP_UNLOCK_STAGE_6 = 129,        /* RestartMenuControlAnimationA88 */
    SHOP_STEP_CATEGORY_SLOTS = 130,        /* RefreshMenuCategorySlots */
    SHOP_STEP_UPDATE_CURSOR = 131,         /* UpdateMenuCursorSelection */
    SHOP_STEP_SCORE_DELAY = 133,           /* TickMenuEntryScoreDelay */
    SHOP_STEP_STAT_DELAY = 135,            /* TickMenuEntryBadgeDelay */
    SHOP_STEP_THEME_PROMPT = 138,          /* OpenSelectedEntryPrompt */
    SHOP_STEP_AVAILABLE_CONTROLS = 139,    /* RefreshAvailableMenuControls */
    SHOP_STEP_MONITOR_TILEMAPS = 141,      /* LoadSceneBackgroundTilemap */
    /* Past the 150 entries listed in the notes: the table goes on to entry
     * 184 (the asm: 150 InitControlAndSetCallback65B4, 151
     * ToggleMenuPanelMode, ..., 159-180 mostly SelectEntryIfAvailable, 181
     * RefreshMenuRecordAvailability). */
    SHOP_STEP_START_SCORE_DELAY_B = 150    /* InitControlAndSetCallback65B4 */
};
/* The table has 185 entries (0-184; the asm shows the vtable
 * data_ov002_021f0420 next); entries 1-149 with names are in the notes
 * (mnotes/ov002.md), 150-184 in mnotes/ov002_1.md. Entry 0 holds
 * {0xF, 0x1E}, not a callback. */
#define gShopSteps target_021ef7c0         /* data_ov002_021ef7c0 */

/* ---- Stages ---------------------------------------------------------------
 * The 22 stages of the game booth (MENU_ENTRIES in wwdiy/save.h): a tile
 * each (ShopScene.stageTiles, stageMarks) and an availability byte
 * (stageAvailable). OpenRecordTileMenu: 0-8 and 18-21 follow
 * SaveRecord.menuEntryState; 9-13 are available when an item of built-in
 * game row stage - 9 (18 items a row) is obtained; 14-17 when any of 9-13
 * is. DrawMenuEntryPreview shows messages 0x60016 + stage and
 * 0x50046 + stage, and treats 9-17 as one kind of stage. */
#define SHOP_STAGES 22
#define SHOP_STAGE_ROWS_FIRST 9      /* 9-13: one per row of built-in games */
#define SHOP_STAGE_ROWS_LAST 13
#define SHOP_STAGE_SPECIAL_LAST 17   /* DrawMenuEntryPreview: 9-17 */
/* The stages, from the MesgShopW texts of the plate (0x50046 + stage):
 * 0-4 the stages of Mona, Jimmy T., Ashley, Orbulon and 9-Volt, 5 the
 * Diamond Software games shuffled, 6 the same at ultra-speed, 9-13 the
 * games of D.I.Y. section 1-5 shuffled, 14 all five sections shuffled, 15
 * the same at ultra-speed, 18-20 the games of all sections shuffled, at
 * ultra-speed and mirrored. 7, 8, 16, 17 and 21 have no text.
 * Stages 9-13 are the Shuffle stages whose theme the player can change
 * ("Change Design", once SHOP_FLAG2_LAST_STAGES is set):
 * GetMenuBadgeIndex returns stage - 9 for them and -1 for the others. */
#define SHOP_STAGE_CHARACTER_LAST 4
#define SHOP_THEME_STAGES 5
/* data_021a5a97 = SaveRecord.unknown2d73[5] (wwdiy/save.h): the theme of
 * each Shuffle stage, 1-4 (0 or another value: the default). It is also
 * the index of the theme's sprite in ShopScene.dialogSprites.
 * HandleMenuBadgeSelection maps it to the play round rule and scene mode:
 * 1 -> 0 (mode 20), 2 -> 2 (22), 3 -> 3 (23), 4 -> 4 (24). */
#define gSaveStageThemes target_021a5a97
#define SHOP_THEMES 4

/* A ranked score entry, 0x30 bytes (CopySelectionEntry,
 * CompareScoreRecords). The tables sort by `value`, highest first, then by
 * group * 100 + index, lowest first. An entry with index -1 or value 0 is
 * empty (IsMenuRecordValid). */
typedef struct ShopRankEntry {
    signed char group;             /* 0x00 */
    signed char index;             /* 0x01 -1 none */
    unsigned short value;          /* 0x02 */
    unsigned char name[25];        /* 0x04 copied whole */
    unsigned char info[19];        /* 0x1D copied whole */
} ShopRankEntry;
SHOP_CHECK(sizeof(ShopRankEntry) == 0x30);
#define SHOP_RANKS 10                /* entries per kind in the rank tables */
#define SHOP_TOP_FIVE 5
#define SHOP_KINDS 3                 /* SAVE_KINDS of wwdiy/save.h: game, record, comic */

/* ---- Cases ----------------------------------------------------------------
 * The 0x2BC-byte panel control of main that ShopScene.itemPanel is
 * (InitSceneControlBase 0x02040814, destructor 0x0204094c: class CCase in
 * wwdiy/menu_ui.h) and the stage plate derives from (constructor
 * 0x020406dc, destructor 0x02040a24). ConfigureMenuWidget and the
 * SetTextControl* setters of main fill it. Only the fields ov002 uses are
 * named. */
typedef struct ShopCase {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x014 */
    short y;                       /* 0x016 */
    unsigned char pad18[0x38 - 0x18];
    unsigned short unknown38;      /* 0x038 0x100 (SceneInit) */
    unsigned char pad3A[0x58 - 0x3A];
    void *receiver;                /* 0x058 the plate: itself (InitCanvasSceneResources) */
    unsigned char pad5C[0xD8 - 0x5C];
    int target;                    /* 0x0D8 VRAM target flags of its sprite (GetBackgroundLayerIndex) */
    unsigned char padDC[0xE8 - 0xDC];
    CanvasSurface nameImage;       /* 0x0E8 the plate: 21 x 3 tiles */
    CanvasSurface textImage;       /* 0x110 the plate: 12 x 8 tiles */
    unsigned char pad138[0x188 - 0x138];
    BgLayer tilemap;               /* 0x188 the plate: ShopPlateG.NSCR, 23 x 15 tiles copied to the BG */
    unsigned char pad19C[0x1C4 - 0x19C];
    unsigned char ready;           /* 0x1C4 RefreshMenuPanelWhenReady waits for it */
    unsigned char pad1C5[0x220 - 0x1C5];
    void *label;                   /* 0x220 SetTextControl220 */
    void *kindSprite;              /* 0x224 SetTextControl224 */
    unsigned char pad228[0x2B0 - 0x228];
    void *callbackReceiver;        /* 0x2B0 the scene's control (SceneInit) */
    SceneCallback callback;        /* 0x2B4 set by SetSelectedEntryPanelCallback and the like */
} ShopCase;
SHOP_FIELD(ShopCase, x, 0x14);
SHOP_FIELD(ShopCase, unknown38, 0x38);
SHOP_FIELD(ShopCase, receiver, 0x58);
SHOP_FIELD(ShopCase, target, 0xD8);
SHOP_FIELD(ShopCase, nameImage, 0xE8);
SHOP_FIELD(ShopCase, tilemap, 0x188);
SHOP_FIELD(ShopCase, ready, 0x1C4);
SHOP_FIELD(ShopCase, label, 0x220);
SHOP_FIELD(ShopCase, callbackReceiver, 0x2B0);
SHOP_FIELD(ShopCase, callback, 0x2B4);
SHOP_CHECK(sizeof(ShopCase) == 0x2BC);

/* CShop::CStagePlate (ConstructMenuScenePanel, vtable
 * data_ov002_021f00f8): a case followed by a canvas and a palette. It
 * shows the selected stage (DrawMenuEntryPreview, InitCanvasSceneResources). */
typedef struct ShopStagePlate {
    ShopCase base;
    /* 0x2BC ShopBStage.NCGR: one SHOP_STAGE_IMAGE_BYTES picture per stage,
     * uploaded to the sprite (UploadSpriteTilesToVram). */
    CanvasSurface stageImages;
    PaletteBuffer palette;         /* 0x2E4 ShopBPlateG.NCLR, 0x1E0 bytes */
} ShopStagePlate;
SHOP_FIELD(ShopStagePlate, stageImages, 0x2BC);
SHOP_FIELD(ShopStagePlate, palette, 0x2E4);
SHOP_CHECK(sizeof(ShopStagePlate) == 0x2F0);
#define SHOP_STAGE_IMAGE_BYTES 5472

/* ---- The shelf ------------------------------------------------------------
 * The grid of saved items is a Shelf (class CShelf, wwdiy/menu_ui.h), drawn
 * with sprite set 2 (ShopO_Shelf). The shop reads and writes:
 * - list.flags bit 7 (SHOP_SHELF_SAVING): set while the shelf saves
 *   (SaveSelectedEntryAndRefresh); RefreshRecordMenuActions does nothing
 *   while it is set;
 * - page and selected, kept in gShopShelfPage and gShopSlot;
 * - showSlotMark, set from data_021a2b68;
 * - the callbacks (SceneInit): onLoadStart SHOP_STEP_PREPARE_PANEL,
 *   onPageChange SHOP_STEP_SELECTED_MESSAGE, onLoaded
 *   SHOP_STEP_AVAILABLE_CONTROLS, onDrop SHOP_STEP_RECORD_ACTIONS;
 * - record, passed to ClearTileCellAndUpdate and SortMenuEntriesByScore: in
 *   view 4 the stat panel and GetItemStatus/SetItemStatus read the save
 *   through it, other views use gSaveManager (RefreshMenuStatPanel). */
#define SHOP_SHELF_SAVING 0x80

/* ---- The text window -----------------------------------------------------
 * A MenuMask (wwdiy/menu_ui.h). The shop uses it as the window that
 * announces an unlocked stage (HighlightSelectedMenuMode): it is placed on
 * the stage's tile (half size 20 x 20, MASK_SHAPE_CIRCLE, radius 20, MASK_ENABLED
 * set), opened with SetMenuControlsVisibility(widget, 1, 16, -1) and closed
 * with (2, 16, -1); `done` runs when that ends. */

/* ---- The fade -------------------------------------------------------------
 * The screen fade is SceneFade (wwdiy/menu_ui.h). The scene starts it with
 * ShowControlWithParams(fade, 1, 16, 1, 1) (fade in over 16 frames) when it
 * starts and with (2, frames, 8, 1) (fade out) in StartCursorTransition;
 * `done` runs when it ends. */

/* ---- The scene ------------------------------------------------------------
 * Bits of ShopScene.flags (0x2DC52). Sources that set them one at a time
 * cast the byte to ShopFlagBits. */
#define SHOP_FLAG_DAILY_CHANGED 0x01   /* UpdateDailyRecords returned 1 this visit */
#define SHOP_FLAG_RANK_VALID 0x02      /* the first ranked record is not empty */
/* 0x04: set by the constructor, SceneInit and HandleMenuSlotZoomButton,
 * cleared by PrepareSelectedEntryPanel, which passes it to
 * ConfigureRecordMenuActions. */
#define SHOP_FLAG_04 0x04
/* 0x08: the chosen item is ready: RefreshAvailableMenuControls sets it with
 * 0x10, PrepareSelectedEntryPanel clears it, RefreshMenuPanelWhenReady
 * waits for it, and RefreshRecordMenuActions passes it to
 * RefreshEntryActionVisibility. */
#define SHOP_FLAG_ITEM_READY 0x08
#define SHOP_FLAG_10 0x10              /* set by PrepareSelectedEntryPanel and RefreshAvailableMenuControls */
#define SHOP_FLAG_20 0x20              /* set by SceneInit and ToggleMenuPanelMode */
#define SHOP_FLAG_BADGE_SHOWN 0x40     /* ShowEntryBadgeAndScore; ToggleMenuPanelMode clears it */
/* 0x80 (ShopFlagBits.statsShown): the stat rows or the score digits are shown:
 * RefreshMenuStatPanel and ShowEntryScoreDigits set it when they show them
 * and clear it otherwise; the panel routines refresh them only while it is
 * clear (RefreshMenuPanelLayout, SetUpMenuEntryBadge, the delay steps;
 * also ShowMenuEntryDetailPanel and UpdateMenuEntryTabsAndPreview). */
#define SHOP_FLAG_STATS_SHOWN 0x80
/* Item status 2 (SaveRecord.itemStatus; save.h names 0, 1 and 3): the
 * shop sets it on a built-in item that is played or edited from the shelf
 * or the ranking when its status is not 2 yet; probably "obtained and
 * opened", against 1 for a new one. */
#define SHOP_ITEM_OPENED 2
typedef struct ShopFlagBits {
    unsigned char dailyChanged : 1, rankValid : 1, bit2 : 1, itemReady : 1,
        bit4 : 1, bit5 : 1, badgeShown : 1, statsShown : 1;
} ShopFlagBits;
/* Bits of ShopScene.flags2 (0x2DC53). */
/* 0x01: set by ToggleMenuPanelMode, cleared by PrepareSelectedEntryPanel;
 * RefreshMenuPanelWhenReady loads the music timing only while it is clear. */
#define SHOP_FLAG2_PANEL_TOGGLED 0x01
/* 0x02: which of its two pages the item panel shows: ToggleMenuPanelMode
 * flips it (and presses its button with animation 3 or 1);
 * HandleMenuSlotZoomButton and, in entry mode 1, PrepareSelectedEntryPanel
 * clear it. */
#define SHOP_FLAG2_PANEL_PAGE 0x02
/* 0x08: stages 18-21 exist: SaveRecord.menuEntryState[18] is set and the
 * save flags have bit 0x20000 (SceneInit). */
#define SHOP_FLAG2_LAST_STAGES 0x08
typedef struct ShopFlag2Bits {
    unsigned char panelToggled : 1, panelPage : 1, nameKeyboard : 1, lastStages : 1, rest : 4;
} ShopFlag2Bits;

typedef struct ShopScene {
    SceneBase base;                          /* 0x00000 */
    /* 0x024C8 [0] ShopO_00 (sprite lists from 0x3E8C on), [1] ShopO_01
     * (0x275C-0x17CB8), [2] ShopO_Shelf (the shelf). */
    SceneSpriteSet spriteSets[3];
    CanvasSurface boothTopImages[SHOP_BOOTHS]; /* 0x024F8 ShopBBackT{G,R,M,I}: sub BG0 in views 2-5 */
    CanvasSurface boothImages[SHOP_BOOTHS];  /* 0x02598 ShopBBooth{G,R,M,I}: main BG2/BG3 in views 2-3 */
    CanvasSurface homeImage;                 /* 0x02638 ShopBHome */
    CanvasSurface logoImage;                 /* 0x02660 ShopBLogo */
    CanvasSurface image2688;                 /* 0x02688 23 x 17 tiles (InitCanvasSurface) */
    /* 0x026B0 ShopBooth{G,R,M,I}0.NSCR, or ...1 when gShopEntryMode is 2. */
    BgLayer boothTilemaps[SHOP_BOOTHS];
    BgLayer logoTilemap;                     /* 0x02700 ShopLogo.NSCR */
    BgLayer rackTilemap;                     /* 0x02714 ShopRack*.NSCR (LoadMenuSlotTilemap) */
    BgLayer windowTilemap;                   /* 0x02728 MBaseWindow1.NSCR */
    BgLayer windowTilemap2;                  /* 0x0273C MBaseWindow2.NSCR */
    PaletteBuffer logoPalette;               /* 0x02750 ShopBLogo.NCLR */
    /* Widget lists, each followed by its sprites (AttachSpriteWidgetToVector
     * in SceneInit). */
    SceneList list275C;                      /* 0x0275C slides in from y -192 */
    MenuSprite sprites2834[15];             /* 0x02834 */
    /* 0x03DC4 its +0x6C callback is SHOP_STEP_ACTIVATE_CURSOR. */
    SceneWidget widget3DC4;
    SceneList homeList;                      /* 0x03E8C */
    MenuSprite homeSprites[9];              /* 0x03F64 [5]-[8] have ids 0-3 (SelectFourOptionMenuEntry) */
    SceneList categoryList;                  /* 0x04C54 */
    MenuSprite categorySprites[16];         /* 0x04D2C [4]-[6] have ids 0-2 (SelectMenuCategory) */
    SceneList optionList;                    /* 0x0642C */
    MenuSprite optionSprites[3];            /* 0x06504 (SelectSingleMenuOption) */
    SceneList list6954;                      /* 0x06954 */
    MenuSprite sprites6A2C[1];              /* 0x06A2C */
    SceneList tabList;                       /* 0x06B9C */
    MenuSprite tabSprites[25];              /* 0x06C74 [3]-[5] have ids 0-2 (SelectMenuEntryTab) */
    SceneList entryList;                     /* 0x09064 */
    MenuSprite entrySprites[21];            /* 0x0913C MoveMenuEntryCursor: [data_021a2cc4] */
    SceneList stageList;                     /* 0x0AF6C */
    MenuSprite stageTiles[26];              /* 0x0B044 [0]-[21] the stages' tiles */
    MenuSprite stageMarks[SHOP_STAGES];     /* 0x0D5A4 shown on a stage whose state is 1 */
    SceneList dialogList;                    /* 0x0F544 (ShowSelectedRecordDialog) */
    MenuSprite dialogSprites[6];            /* 0x0F61C */
    SceneList panelList;                     /* 0x0FEBC */
    MenuSprite panelSprites[2];             /* 0x0FF94 */
    SceneList pairList;                      /* 0x10274 (SetPairedWidgetVisibility) */
    MenuSprite pairSprites[2];              /* 0x1034C */
    SceneList actionList;                    /* 0x1062C (SetMenuActionButtons) */
    MenuSprite actionButtons[2];            /* 0x10704 */
    SceneList secondaryActionList;           /* 0x109E4 (SetMenuSecondaryActionButtons) */
    MenuSprite secondaryActionButtons[4];   /* 0x10ABC */
    SceneList statList;                      /* 0x1107C (DisplayMenuStatRows) */
    MenuSprite statSprites[16];             /* 0x11154 */
    /* 0x12854 the case that shows the chosen item: its text and record
     * sprites point into itemSprites (SetTextControl*, SetRecordSlotPointer). */
    ShopCase itemPanel;
    MenuSprite itemSprites[38];             /* 0x12B10 [8]-[22] records, [23]-[28], [29]-[34] slots */
    SceneList scoreList;                     /* 0x161B0 */
    MenuSprite scoreDigits[10];             /* 0x16288 (ShowEntryScoreDigits) */
    ShopStagePlate stagePlate;               /* 0x170E8 */
    MenuSprite plateSprites[3];             /* 0x173D8 (SetUpMenuEntryBadge) */
    SceneList list17828;                     /* 0x17828 */
    /* 0x17900 [1] is shown while the scene has the focus
     * (UpdateMenuPageScroll, UpdateMenuCursorSelection). */
    MenuSprite sprites17900[2];
    SceneList slideList;                     /* 0x17BE0 ScrollPanelUp / ScrollPanelReset move it */
    MenuSprite slideSprites[2];             /* 0x17CB8 */
    MenuWidget pageWidget;                   /* 0x17F98 slides the booths (SlideToAdjacentMenuPage) */
    MenuWidget slotWidget;                   /* 0x18060 (FocusSelectedMenuSlot, AnimateMenuSlotTransition) */
    Shelf shelf;                             /* 0x18128 */
    /* 0x21B0C the prompt sprite (ConstructPromptSprite, destructor
     * 0x0203a420) at (128, 116); its done callback is SHOP_STEP_FINISH_ROUND. */
    MenuPromptSprite promptSprite;
    MenuMask textWidget;                     /* 0x21C9C */
    SceneFade fade;                          /* 0x2208C */
    MenuSprite sprite22168;                 /* 0x22168 */
    /* 0x222D8 the tutorial script's control (InitPromptSprite,
     * CheckScriptSceneReady, 0x30C bytes). */
    unsigned char script[0x30C];
    /* 0x225E4 the keyboard (CKeyboard: ConstructSceneMenuControls,
     * InitializeSceneNameEditor_021ecce8). */
    Keyboard keyboard;
    /* 0x2DC30 WriteEditedText_0203b55c writes the keyboard's text here. */
    unsigned char editedName[0x14];
    int view;                                /* 0x2DC44 enum ShopView, a copy of gShopView */
    /* 0x2DC48 the item or stage the panel shows: shelf.selected
     * (PrepareSelectedEntryPanel, RefreshRecordMenuActions). */
    int shownEntry;
    /* 0x2DC4C the stage whose unlock is being announced (5, 6 and 18
     * seen: HighlightSelectedMenuMode); 0 none. */
    int announcedStage;
    unsigned short transitionFrames;         /* 0x2DC50 StartCursorTransition */
    unsigned char flags;                     /* 0x2DC52 SHOP_FLAG_* */
    unsigned char flags2;                    /* 0x2DC53 SHOP_FLAG2_*; bits 0-2 cleared at construction */
    unsigned char stageAvailable[SHOP_STAGES]; /* 0x2DC54 SelectEntryIfAvailable needs it nonzero */
    unsigned char pad2DC6A[0x2DC70 - 0x2DC6A];
    /* 0x2DC70 set to 20; RefreshMenuPanelWhenReady counts it down. */
    int panelDelay;
    int scoreDelay;                          /* 0x2DC74 set to 10 (SetControlCallback_021e6574/65b4) */
    /* 0x2DC78 the zoom of the main screen, 20.12: UpdateMenuPageScroll
     * moves `zoom` by `zoomStep` until it reaches `zoomTarget`
     * (SetMenuZoomScale writes it to the BG affine matrix). 1.0 at
     * construction. */
    int zoomTarget;
    int zoom;                                /* 0x2DC7C */
    int zoomStep;                            /* 0x2DC80 */
    ShopRankEntry topFive[SHOP_TOP_FIVE];    /* 0x2DC84 BuildTopFiveMenuEntries */
    /* 0x2DD74 and 0x2E314 two rank tables per period: the player's games
     * (group 0) and the built-in games (group 1) (SortMenuEntriesByScore,
     * GetRankedRecordValue2DD75 / 2E315). */
    ShopRankEntry ownRanks[SHOP_KINDS][SHOP_RANKS];
    ShopRankEntry builtinRanks[SHOP_KINDS][SHOP_RANKS];
    /* 0x2E8B4 four tables of one byte per built-in item (SortMenuEntriesByScore
     * clears them; RankMenuEntriesByScore fills them). */
    unsigned char itemRanks[4][90];
    unsigned char musicPlaying;              /* 0x2EA1C AdvanceMenuMusicSequence runs while set */
    unsigned char pad2EA1D[3];
    /* 0x2EA20 ConstructTempoTiming (0x1C bytes): the shop music's timing
     * (LoadMenuTimingSettings, AdvanceMenuMusicSequence). */
    unsigned char musicTiming[0x1C];
    unsigned char musicSounds[4][8];         /* 0x2EA3C sound handles */
    unsigned char sound2EA5C[8];             /* 0x2EA5C sound handle */
    /* 0x2EA64 the virtual base (ConstructResourceHandle; vtable
     * data_ov002_021f04f0). */
    void *virtualBaseVtable;
} ShopScene;
SHOP_FIELD(ShopScene, spriteSets, 0x24C8);
SHOP_FIELD(ShopScene, spriteSets[2].palette, 0x24F0);
SHOP_FIELD(ShopScene, boothTopImages, 0x24F8);
SHOP_FIELD(ShopScene, boothImages, 0x2598);
SHOP_FIELD(ShopScene, homeImage, 0x2638);
SHOP_FIELD(ShopScene, image2688, 0x2688);
SHOP_FIELD(ShopScene, boothTilemaps, 0x26B0);
SHOP_FIELD(ShopScene, rackTilemap, 0x2714);
SHOP_FIELD(ShopScene, windowTilemap2, 0x273C);
SHOP_FIELD(ShopScene, logoPalette, 0x2750);
SHOP_FIELD(ShopScene, list275C, 0x275C);
SHOP_FIELD(ShopScene, sprites2834, 0x2834);
SHOP_FIELD(ShopScene, widget3DC4, 0x3DC4);
SHOP_FIELD(ShopScene, homeList, 0x3E8C);
SHOP_FIELD(ShopScene, homeSprites, 0x3F64);
SHOP_FIELD(ShopScene, categoryList, 0x4C54);
SHOP_FIELD(ShopScene, categorySprites, 0x4D2C);
SHOP_FIELD(ShopScene, optionList, 0x642C);
SHOP_FIELD(ShopScene, list6954, 0x6954);
SHOP_FIELD(ShopScene, tabList, 0x6B9C);
SHOP_FIELD(ShopScene, entryList, 0x9064);
SHOP_FIELD(ShopScene, entrySprites, 0x913C);
SHOP_FIELD(ShopScene, stageList, 0xAF6C);
SHOP_FIELD(ShopScene, stageTiles, 0xB044);
SHOP_FIELD(ShopScene, stageMarks, 0xD5A4);
SHOP_FIELD(ShopScene, dialogList, 0xF544);
SHOP_FIELD(ShopScene, panelList, 0xFEBC);
SHOP_FIELD(ShopScene, pairList, 0x10274);
SHOP_FIELD(ShopScene, actionList, 0x1062C);
SHOP_FIELD(ShopScene, secondaryActionList, 0x109E4);
SHOP_FIELD(ShopScene, statList, 0x1107C);
SHOP_FIELD(ShopScene, itemPanel, 0x12854);
SHOP_FIELD(ShopScene, itemSprites, 0x12B10);
SHOP_FIELD(ShopScene, scoreList, 0x161B0);
SHOP_FIELD(ShopScene, stagePlate, 0x170E8);
SHOP_FIELD(ShopScene, plateSprites, 0x173D8);
SHOP_FIELD(ShopScene, list17828, 0x17828);
SHOP_FIELD(ShopScene, sprites17900, 0x17900);
SHOP_FIELD(ShopScene, slideList, 0x17BE0);
SHOP_FIELD(ShopScene, pageWidget, 0x17F98);
SHOP_FIELD(ShopScene, slotWidget, 0x18060);
SHOP_FIELD(ShopScene, shelf, 0x18128);
SHOP_FIELD(ShopScene, shelf.selected, 0x21AB8);
SHOP_FIELD(ShopScene, promptSprite, 0x21B0C);
SHOP_FIELD(ShopScene, textWidget, 0x21C9C);
SHOP_FIELD(ShopScene, fade, 0x2208C);
SHOP_FIELD(ShopScene, sprite22168, 0x22168);
SHOP_FIELD(ShopScene, script, 0x222D8);
SHOP_FIELD(ShopScene, keyboard, 0x225E4);
SHOP_FIELD(ShopScene, editedName, 0x2DC30);
SHOP_FIELD(ShopScene, view, 0x2DC44);
SHOP_FIELD(ShopScene, announcedStage, 0x2DC4C);
SHOP_FIELD(ShopScene, transitionFrames, 0x2DC50);
SHOP_FIELD(ShopScene, flags, 0x2DC52);
SHOP_FIELD(ShopScene, stageAvailable, 0x2DC54);
SHOP_FIELD(ShopScene, panelDelay, 0x2DC70);
SHOP_FIELD(ShopScene, zoomTarget, 0x2DC78);
SHOP_FIELD(ShopScene, zoomStep, 0x2DC80);
SHOP_FIELD(ShopScene, topFive, 0x2DC84);
SHOP_FIELD(ShopScene, ownRanks, 0x2DD74);
SHOP_FIELD(ShopScene, builtinRanks, 0x2E314);
SHOP_FIELD(ShopScene, itemRanks, 0x2E8B4);
SHOP_FIELD(ShopScene, musicPlaying, 0x2EA1C);
SHOP_FIELD(ShopScene, musicTiming, 0x2EA20);
SHOP_FIELD(ShopScene, musicSounds, 0x2EA3C);
SHOP_FIELD(ShopScene, virtualBaseVtable, 0x2EA64);
/* Zoom values (20.12): 1.0 and 2.0 (HandleMenuSlotZoomButton zooms to 2). */
#define SHOP_ZOOM_1X 0x1000
#define SHOP_ZOOM_2X 0x2000

/* ---- Option menus ---------------------------------------------------------
 * The home view has one option per booth (homeSprites[5]-[8]) and a marker
 * (homeSprites[4]) that moves onto homeSprites[0]-[3]; a booth has three
 * options (categorySprites[4]-[6], marker [3]) and booth 3 one
 * (optionSprites[2], marker [1]) (SelectFourOptionMenuEntry,
 * SelectMenuCategory, SelectSingleMenuOption). */
#define SHOP_HOME_MARKER 4
#define SHOP_HOME_OPTIONS 5
#define SHOP_CATEGORY_MARKER 3
#define SHOP_CATEGORY_OPTIONS 4
#define SHOP_BOOTH_OPTIONS 3
#define SHOP_OPTION_MARKER 1
#define SHOP_OPTION_FIRST 2

/* Message ids (bank 5 is MesgShopW.bmg, bank 6 MesgShopB.bmg; the id is
 * bank << 16 | index). */
/* 0x50000 + booth: what the booth offers ("You can play games here",
 * records, comics, "This is where we post game-sales data"). */
#define SHOP_MSG_HOME_OPTION 0x50000
/* 0x50004: booth 3's one option, "the place for detailed sales rankings,
 * updated daily". */
#define SHOP_MSG_RANKING_OPTION 0x50004
/* A message id per SaveKind (game, record, comic). */
typedef struct ShopKindMessages {
    int kind[SHOP_KINDS];
} ShopKindMessages;
/* data_ov002_021ed2a0 {0x50035, 0x5003A, 0x50038}: the first description of
 * a booth's options (SelectMenuCategory adds the option): games "your
 * original and customized games", "the games from Diamond Software", "play
 * different mixes of games" (the stages); records 0x5003A-0x5003C the same
 * for records; comics 0x50038-0x50039. */
#define gShopBoothOptionMessages target_021ed2a0
/* Scene modes the shop requests (RequestSceneMode), by what starts them.
 * Edit a shelf item (StartSelectedMenuSequence), by gShopKind: */
#define SHOP_MODE_EDIT_GAME 10         /* ov012, the microgame maker */
#define SHOP_MODE_EDIT_RECORD 16       /* ov013, the record maker */
#define SHOP_MODE_EDIT_COMIC 18        /* ov014, the comic maker (CMTHome) */
/* Play a shelf item (StartMenuSelectionDetail), by gShopKind: */
#define SHOP_MODE_PLAY_GAME 19         /* ov020, microgame play */
#define SHOP_MODE_PLAY_RECORD 25       /* ov027, the record DJ (CRPlay) */
#define SHOP_MODE_READ_COMIC 27        /* ov028, the comic player */
/* Play a stage (HandleMenuBadgeSelection): 19, or 20 + the round rule
 * (0-4) for stages 0-4 and for the Shuffle stages with a theme. */
#define SHOP_MODE_PLAY_STAGE 19
#define SHOP_MODE_PLAY_STAGE_RULE 20
#define SHOP_MODE_RECORD_PLAYER 26     /* ov007, the record room; option 2 of the record booth */
#define SHOP_MODE_RECORD_MUSIC 0x11    /* ov018 on a record (SaveAndCloseScene) */
/* MesgShopW messages of the prompts and the message window (sources of
 * 0x021e3400-0x021e7a00). */
/* 0x5003D "The newest sales rankings are in! Check the Sales Charts!"
 * (ShowPendingMenuNotification, after the daily ranking changed). */
#define SHOP_MSG_RANKINGS_IN 0x5003D
/* 0x5003E + i for SaveRecord.flags bit 2 + i: "We just got in Mona / Jimmy
 * T. / Ashley / Orbulon / 9-Volt games! Try them out with the Game
 * Blender." (i 0-4), new records from Diamond Records (5), new comics from
 * Diamond Publishing (6). */
#define SHOP_MSG_NEW_ARRIVAL 0x5003E
/* 0x5005C "You can now change the Shuffle stage theme for D.I.Y. 1 through
 * 5!" (OpenSelectedEntryPrompt). */
#define SHOP_MSG_THEMES_UNLOCKED 0x5005C
#define SHOP_MSG_CORRUPTED 0x5005D      /* + kind: "This game's data is corrupted. Is it OK to delete?" */
#define SHOP_MSG_CHANGE_DESIGN 0x50060  /* "Change Design" (ShowSelectedRecordDialog) */
#define SHOP_MSG_DELETE_ITEM 0x50061    /* + kind: "Is it OK to delete this game?" */
#define SHOP_MSG_DELETE_SCORES 0x50064  /* "Delete high scores?" */
/* 0x50065 + kind: "You will lose the game resting on the hand. Is this
 * OK?" (ShowShopRecordResult). */
#define SHOP_MSG_LOSE_HELD_ITEM 0x50065
#define SHOP_MSG_NEW_INFO 0x50005        /* "New information!" (SetSceneTransitionMode) */
#define SHOP_MSG_TOP_TEN 0x50006         /* "Top 10 sales ranking!" (RefreshMenuEntryDisplay) */
/* 0x50034: "Wanna play some games? Select a stage!" (OpenRecordTileMenu). */
#define SHOP_MSG_SELECT_STAGE 0x50034
/* 0x60000 + stage: the stage's description, shown on the bottom screen
 * (UpdateSelectedEntryActions); 0x60016 + stage is its name. */
#define SHOP_MSG_STAGE_TEXT 0x60000

/* ---- The stage menu -------------------------------------------------------
 * View 7 (OpenRecordTileMenu): the 22 stage tiles, stageTiles[22] the
 * cursor. Names from MesgShopB.bmg 0x16 + stage: 0-4 Mona, Jimmy T.,
 * Ashley, Orbulon, 9-Volt; 5 "Diamond Software: Shuffle"; 6 "Diamond
 * Software: Ultra Hard!"; 9-13 "D.I.Y. 1-5: Shuffle" (one row of 18 of the
 * player's game slots each); 14 "D.I.Y. Mix: Shuffle"; 15 "D.I.Y. Mix:
 * Ultra Hard!"; 18-20 "Mix All: Shuffle / Ultra Hard! / Mirror"; 7, 8, 16,
 * 17 and 21 have no name. */
#define SHOP_STAGE_LAST_FIRST 18     /* 18-21 exist only with SHOP_FLAG2_LAST_STAGES */
#define SHOP_STAGE_CURSOR 22         /* stageTiles[22] */
/* gShopSteps[27], HighlightSelectedMenuMode: run after an unlock is found
 * (OpenRecordTileMenu). */
#define SHOP_STEP_HIGHLIGHT_MODE 27
/* gShopSteps[9], ShowEntryBadgeAndScore (ShowMenuEntryDetailPanel). */
#define SHOP_STEP_BADGE_AND_SCORE 9
/* ---- The preview music ----------------------------------------------------
 * ShopScene.musicTiming is a tempo timing block (ConstructTempoTiming, 0x1C bytes;
 * the layout of MicrogameTiming in wwdiy/microgame_engine.h and MusicTiming
 * in wwdiy/music_editor.h). LoadMenuTimingSettings starts it for the song
 * of the chosen creation, AdvanceMenuMusicSequence plays that song's steps
 * on the four musicSounds and sound2EA5C (drums). */
typedef struct ShopMusicTiming {
    int swingActive;               /* 0x00 */
    int swing;                     /* 0x04 the song's first byte (MusicSong.option) */
    int bpm;                       /* 0x08 MUSIC_TEMPO_BPM(tempo), 120 for tempo -1 */
    int step;                      /* 0x0C steps from the start */
    int stepTime;                  /* 0x10 */
    int position;                  /* 0x14 */
    unsigned char stepReached;     /* 0x18 set when a new step starts */
    unsigned char pad19[3];
} ShopMusicTiming;
SHOP_FIELD(ShopMusicTiming, step, 0x0C);
SHOP_FIELD(ShopMusicTiming, stepReached, 0x18);
SHOP_CHECK(sizeof(ShopMusicTiming) == 0x1C);
#define SHOP_MUSIC_TIMING(scene) ((ShopMusicTiming *)(scene)->musicTiming)
/* The song of the creation in work buffer 0 (gSaveManager + 0x3000):
 * data_021b167e (+0xB95A) for a game, data_021a5e24 (+0x100, right after
 * the CreationHeader) for a record. */
#define gShopGameSong target_021b167e
#define gShopRecordSong target_021a5e24
#define SHOP_MUSIC_DRUM_PLAYER 15      /* sound player of the drums; melodic tracks 11-14 */
#define SHOP_MUSIC_FIRST_PLAYER 11

/* gShopSteps[26], StartDefaultMenuCursorTransition (ExitShop): the press
 * callback of pairSprites[0] (SetPairedWidgetVisibility). */
#define SHOP_STEP_EXIT 26
/* gShopSteps[147], WriteEditedTextAndShowControl_Ov002: the name
 * keyboard's confirm callback (InitializeSceneNameEditor_021ecce8). */
#define SHOP_STEP_NAME_CONFIRMED 147
/* gShopSteps[117], InitializeSceneNameEditor_021ecce8: opens the name
 * keyboard when the fade of UpdateSceneControls_021ed10c ends. */
#define SHOP_STEP_OPEN_NAME_KEYBOARD 117
/* flags2 bit 2: the name keyboard is open (UpdateSceneControls_021ed10c
 * sets it, ShowMenuScreenAndReleaseWidgets clears it). ShopFlag2Bits.nameKeyboard. */
#define SHOP_FLAG2_NAME_KEYBOARD 0x04

/* data_021cc990: the tutorial script runner of main; the shop shows its own
 * messages only once IsTutorialScriptDone(&it) returns nonzero. */
#define gTutorialScript target_021cc990

/* ---- ov029: the sales rating of a game ----------------------------------
 * ov029 (loaded after ov002) rates a game when it is shipped
 * (CalculateRecordRating, called by ov016) and rolls its daily sales
 * (RollRecordRatingBonus, called by ov002's UpdateDailyRecords, which adds
 * them to the per-slot sales tables of the save that the ranking shows).
 * A game (the creation with its CreationHeader, wwdiy/save.h and
 * wwdiy/microgame.h) as ov029 reads and writes it: */
typedef struct ShopRatedGame {
    unsigned char pad0[0xEA];
    /* 0x0EA (CreationHeader byte 0xEA) the rating, 0-19
     * (SHOP_RATING_LEVELS), written by CalculateRecordRating. */
    unsigned short rating;
    /* 0x0EC the strongest of the three scores (IndexOfHighestRating):
     * enum ShopRatingAspect. */
    unsigned short aspect;
    unsigned char padEE[0xEA6C - 0xEE];
    /* 0xEA6C GAME_EDIT_STATS (wwdiy/microgame.h): frames spent editing,
     * capped by the rating at 3 hours ([0], [2]) or 1 hour ([1]). [2] is the
     * microgame editor's (docs/microgame_editor.md); [0] goes with the art
     * score and [1] alone makes the second score, so probably the graphics
     * and the music editors. */
    unsigned int editFrames[3];
    unsigned short unknownEA78;
    unsigned short previewPlays;   /* 0xEA7A preview plays, capped at 800 */
} ShopRatedGame;
SHOP_FIELD(ShopRatedGame, rating, 0xEA);
SHOP_FIELD(ShopRatedGame, aspect, 0xEC);
SHOP_FIELD(ShopRatedGame, editFrames, 0xEA6C);
SHOP_FIELD(ShopRatedGame, previewPlays, 0xEA7A);
enum ShopRatingAspect {
    SHOP_RATING_ART = 0,         /* ComputeWeightedRecordRating: objects' animations x editFrames[0] */
    SHOP_RATING_MUSIC = 1,       /* SetRatingMeterProgress: editFrames[1] (1 hour); probably the music */
    SHOP_RATING_RULES = 2,       /* ComputeCombinedRecordRating: plays and rule counts x editFrames[2] */
    SHOP_RATING_ASPECTS = 3
};
#define SHOP_RATING_LEVELS 20
#define SHOP_RATING_TOP 19
#define SHOP_RATING_EDIT_FRAMES 648000   /* 3 hours of frames (SAVE_FRAMES_PER_HOUR * 3): art and rules */
#define SHOP_RATING_MUSIC_FRAMES 216000  /* 1 hour: the music score (SetRatingMeterProgress) */
#define SHOP_RATING_ART_MAX 130          /* the art score's weighted animation count */
#define SHOP_RATING_PREVIEW_PLAYS 800
#define SHOP_RATING_RULE_COUNT_MAX 270
#define SHOP_RATING_CYCLE_DAYS 84        /* the sales tables cover 12 weeks */
#define SHOP_RATING_WEEKS 12
/* data_ov029_021f2c2c: u8[84], the number of sales rolls of a day,
 * indexed by SaveRecord.saveDay % 84 (10-30). */
#define gShopSalesRolls target_021f2c2c
/* data_ov029_021f2c80: u8[aspect][rating][week], the chance in percent
 * that one roll sells (e.g. rating 19: art 100, 100, 80, ... by week;
 * rating 0: 20 in the first week, then 0). */
#define gShopSalesChance target_021f2c80

/* Views 5-7 (gShopView, ShopScene.view; enum ShopView names 0-4), from
 * SelectMenuCategoryAndRefresh and the resume routine 0x021e501c. */
enum ShopOptionView {
    SHOP_VIEW_RANKING = 5,       /* booth 3: the sales ranking board (ShopBoard.NSCR): RefreshMenuEntryDisplay */
    SHOP_VIEW_6 = 6,             /* a second board (ShopFrame.NSCR, LoadMenuScreenBackgrounds): SetSceneTransitionMode */
    SHOP_VIEW_STAGES = 7         /* the stage menu: OpenRecordTileMenu */
};

/* ---- The sales ranking ----------------------------------------------------
 * Booth 3's option (views 5-7 with gShopOption 0) shows a top-10 game sales
 * ranking. It reuses two globals: gShopShelfPage holds the list (the tabs
 * tabSprites[0]-[2], marker [6]) and gShopEntryTab the period (tabs
 * tabSprites[3]-[5], marker [7]); gShopSlot is the rank under the cursor
 * (entrySprites[20]). entrySprites[0]-[9] show each rank's group (own or
 * built-in) and [10]-[19] its rank number (RefreshMenuEntryDisplay,
 * UpdateMenuEntryTabsAndPreview, DrawMenuEntryDetails). */
enum ShopRankingList {           /* GetRankedMenuRecord */
    SHOP_RANKING_ALL = 0,        /* ownRanks and builtinRanks merged by value */
    SHOP_RANKING_BUILTIN = 1,    /* builtinRanks: built-in games (group 1) */
    SHOP_RANKING_OWN = 2         /* ownRanks: the player's games (group 0) */
};
/* The period, the first index of ownRanks / builtinRanks. SortMenuEntriesByScore
 * fills [0] from SaveRecord.stat0D88/0E3E, [1] from stat2154/220A and [2]
 * from stat0C1E/0CD4. DrawMenuEntryDetails shows the day before
 * SaveRecord.saveDay for 0, the week before for 1 and no date for 2, so
 * probably daily, weekly and all-time sales. */
enum ShopRankingPeriod {
    SHOP_RANKING_DAY = 0,
    SHOP_RANKING_WEEK = 1,
    SHOP_RANKING_TOTAL = 2
};
/* The periods, the first dimension of ShopScene.ownRanks and builtinRanks (declared
 * there with SHOP_KINDS, the same number). */
#define SHOP_RANKING_PERIODS 3
#define SHOP_RANK_GROUP_OWN 0        /* ShopRankEntry.group: a saved slot (GetSaveRecordTableEntry) */
#define SHOP_RANK_GROUP_BUILTIN 1    /* a built-in item with status 1 or 2 (GetItemStatus) */
#define SHOP_RANK_GROUP_ITEMS 90     /* entries per group (CollectScoredMenuEntries) */
#define SHOP_RANKING_LIST_MARKER 6   /* tabSprites[6] */
#define SHOP_RANKING_PERIOD_MARKER 7 /* tabSprites[7] */
#define SHOP_RANKING_PERIOD_TABS 3   /* tabSprites[3]-[5] */
#define SHOP_RANKING_NUMBERS 10      /* entrySprites[10]-[19] */
#define SHOP_RANKING_CURSOR 20       /* entrySprites[20] */
/* The x of the six digit sprites of a ranking date (pairs: year, month,
 * day; the date reads month/day/year), short[6] each (DrawMenuEntryDetails):
 * the daily date, the weekly start and end dates, and the same for a week
 * across two years. */
#define gShopDayDigitX target_021ed2d0           /* 126 130  90  94 104 108 */
#define gShopWeekStartDigitX target_021ed2dc     /* 104 108  68  72  82  86 */
#define gShopWeekEndDigitX target_021ed2e8       /* 109 113 123 127 137 141 */
#define gShopLongWeekStartDigitX target_021ed2f4 /* 114 118  78  82  92  96 */
#define gShopLongWeekEndDigitX target_021ed300   /* 179 183 143 147 157 161 */

/* ShopScene.flags and flags2 as bit fields, for code that sets or tests
 * one bit at a time. */
#define SHOP_FLAG_BITS(scene) ((ShopFlagBits *)&(scene)->flags)
#define SHOP_FLAG2_BITS(scene) ((ShopFlag2Bits *)&(scene)->flags2)

#endif
