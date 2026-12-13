/* The Super MakerMatic 21 (ov008, scene mode 3): the screen the D.I.Y.
 * Studio's first option opens (STUDIO_OPTION_MAKERMATIC, wwdiy/diy_studio.h).
 * Its texts are banks 3 and 4 (MesgStudioW.bmg, MesgStudioB.bmg), its
 * graphics Menu/Studio.
 *
 * The screen has four parts:
 *
 *   category  the Game, Record and Comic MakerMatic buttons
 *             (OpenCategorySelectionScreen); a kind stays hidden until the
 *             save allows making it (SaveRecord.unknown06b6 + kind)
 *   slots     the two slots of the chosen kind, A and B
 *             (OpenCategoryRecordScreen): each holds one creation, saved in
 *             SaveRecord.groupPairSlots[kind][slot] and loaded into
 *             MakerMatic.slotData. Buttons: edit, new, import, copy, delete
 *   length    "Set to what game length?" (InitRecordScenePrompt), after
 *             naming a new game: a short and a long option
 *   name      the keyboard (OpenTextEditorMode): "Name the game." and the
 *             like, for a new creation
 *
 * Editing a creation copies it to gSaveManager.workBuffers[1] (the editors'
 * SaveManagerHigh.writeRecord) and goes to the maker of its kind: scene
 * mode 10 (game, ov012), 16 (record, ov013) or 18 (comic, ov014). Import
 * goes to the shop (scene mode 4); a creation it hands back in
 * workBuffers[0] is put in the chosen slot when this screen comes back
 * (SaveRecordWithPrompt, "You imported a game!").
 *
 * The scene object derives from SceneBase (wwdiy/scene.h). Its members come
 * from the constructor (ConstructRecordScene) and the destructor
 * (DestructRecordScene). Only fields that matched code uses are named; the
 * gaps are padding named after their start offset. MAKERMATIC_FIELD checks
 * each named field's offset when a source includes this header. C and C++
 * compatible, plain C types only. Notes: the ov008 notes file (later
 * docs/game_menus.md). */
#ifndef WWDIY_MAKERMATIC_H
#define WWDIY_MAKERMATIC_H
#include "wwdiy/menu_ui.h"

#define MAKERMATIC_CAT2(a, b) a##b
#define MAKERMATIC_CAT(a, b) MAKERMATIC_CAT2(a, b)
#define MAKERMATIC_FIELD(type, field, offset) \
    typedef char MAKERMATIC_CAT(makermatic_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MAKERMATIC_CHECK(condition) \
    typedef char MAKERMATIC_CAT(makermatic_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Globals ---------------------------------------------------------------
 * The screen's state that outlives the scene (main binary bss). Names are
 * proposals (renames file). */
/* The kind chosen on the category screen (enum SaveKind of wwdiy/save.h):
 * 0 game, 1 record, 2 comic. Also the index of its category button. */
#define gMakerMaticKind target_021a2c34
/* The slot chosen on the slot screen, 0 (A) or 1 (B). */
#define gMakerMaticSlot target_021a2bec
/* The slot label shown on slotButtons[MAKERMATIC_SLOT_LABEL]: animation
 * MAKERMATIC_LABEL_ANIMATION + label. 1 + 2 * kind + slot for a slot,
 * MAKERMATIC_LABEL_NEW while a new creation is being named, 0 none. */
#define gMakerMaticLabel target_021a2bf0
#ifdef __cplusplus
extern "C" {
#endif
extern int gMakerMaticKind;
extern int gMakerMaticSlot;
extern int gMakerMaticLabel;
#ifdef __cplusplus
}
#endif
/* The kinds, as enum SaveKind of wwdiy/save.h (not included here: its u8
 * and u16 typedefs clash with those of C sources). */
#define MAKERMATIC_KIND_GAME 0
#define MAKERMATIC_KIND_RECORD 1
#define MAKERMATIC_KIND_COMIC 2
#define MAKERMATIC_KINDS 3
#define MAKERMATIC_LABEL_ANIMATION 81
#define MAKERMATIC_LABEL_NEW 7
/* 1 + 2 * kind + slot, written by the code as a switch on the kind. */
#define MAKERMATIC_LABEL_GAME 1
#define MAKERMATIC_LABEL_RECORD 3
#define MAKERMATIC_LABEL_COMIC 5

/* The save group the slots are loaded from (LoadSaveRecordToBuffer(...,
 * kind, MAKERMATIC_SAVE_GROUP, slot)). */
#define MAKERMATIC_SAVE_GROUP 10
#define MAKERMATIC_SLOTS 2
#define MAKERMATIC_SLOT_SIZE 0x10000   /* SAVE_WORK_BUFFER_SIZE */

/* Scene modes this screen requests (RequestSceneMode; the scene manager
 * at SceneBase.manager). */
#define MAKERMATIC_SCENE_SHOP 4        /* ov002: import a creation */
#define MAKERMATIC_SCENE_GAME 10       /* ov012: the microgame maker */
#define MAKERMATIC_SCENE_RECORD 16     /* ov013: the record home screen */
#define MAKERMATIC_SCENE_COMIC 18      /* ov014 */

/* ---- Messages ----------------------------------------------------------
 * Bank 3 (MesgStudioW.bmg): prompts and labels; bank 4 (MesgStudioB.bmg):
 * the help texts of the message window. A message id is bank << 16 | index;
 * "+ kind" ones have one text per kind in SaveKind order. */
#define MAKERMATIC_MSG_IMPORTED 0x30002   /* + kind: "You imported a game!" */
#define MAKERMATIC_MSG_DELETE 0x30005     /* + kind: "Delete this game?" */
#define MAKERMATIC_MSG_BLANK_NAME 0x30008 /* "Input something. Anything." */
#define MAKERMATIC_MSG_COPY 0x30009       /* "Copy?" */
#define MAKERMATIC_MSG_LENGTH 0x3000A     /* "Set to what game length?" */
#define MAKERMATIC_MSG_WHICH 0x3000B      /* + kind: "Which game?" */
#define MAKERMATIC_MSG_NAME 0x3000E       /* + kind: "Name the game." */
#define MAKERMATIC_MSG_EMPTY 0x30011      /* "Empty...", the title of an empty slot */
/* The category buttons' labels: "Game MakerMatic\nCrygor Labs", then the
 * comic's and the record's (this order: the code draws 0x30013 on the comic
 * button and 0x30014 on the record button). */
#define MAKERMATIC_MSG_GAME_LABEL 0x30012
#define MAKERMATIC_MSG_COMIC_LABEL 0x30013
#define MAKERMATIC_MSG_RECORD_LABEL 0x30014
#define MAKERMATIC_MSG_SLOT_EMPTY 0x30015 /* "This slot is empty." */
#define MAKERMATIC_HELP_NAME 0x40000      /* + kind: "... decide on a title ..." */
#define MAKERMATIC_HELP_SLOTS 0x40003     /* + kind: "You have two slots for making games ..." */
#define MAKERMATIC_HELP_CATEGORY 0x40006  /* + kind: "You can create games with the Game MakerMatic!" */
#define MAKERMATIC_MESSAGE_BANK 3
#define MAKERMATIC_HELP_BANK 4

/* Music, on data_020ca010 (probably the menu music player, as in
 * wwdiy/record_home.h): CheckFileExistsWhenIdle(player, file) and, when
 * IsStorageFlag2Clear (probably "music on", SaveRecord.flags bit 1 clear),
 * StartScreenFadeOnce(player, sequence). The slot screen has one per kind. */
#define MAKERMATIC_MUSIC_CATEGORY_FILE 0x15
#define MAKERMATIC_MUSIC_CATEGORY 0x150
#define MAKERMATIC_MUSIC_SLOTS_FILE 0x16  /* + kind */
#define MAKERMATIC_MUSIC_SLOTS 0x161      /* + kind */
#define MAKERMATIC_MUSIC_FADE_FRAMES 16   /* ResetMenuSoundState before leaving */

/* Sound effects (PlaySoundEffect on MakerMatic.sounds[0]). */
#define MAKERMATIC_SOUND_STORED 0x23      /* a creation imported or copied into a slot */
#define MAKERMATIC_SOUND_DELETED 36
#define MAKERMATIC_SOUND_LENGTH_TAB 14
/* The first argument of SizePromptToText for every prompt of this screen,
 * then 1, 11 (MENU_PROMPT_OPEN_SOUND), 12 (MENU_PROMPT_CLOSE_SOUND), 20. */
#define MAKERMATIC_PROMPT_WIDTH 640
#define MAKERMATIC_PROMPT_ROW 20

/* The game length options (MakerMatic.length; lengthSprites[option]). The
 * texts call it the game length; the code only shows that option 0 runs
 * its demonstration for 240 frames and option 1 for 480
 * (gMakerMaticLengthFrames), with 8 and 16 numbered marks. */
#define MAKERMATIC_LENGTH_SHORT 0
#define MAKERMATIC_LENGTH_LONG 1
#define gMakerMaticLengthFrames target_021e37bc  /* {240, 480} */
/* Where the chosen length is written: byte 0x605 of data_021c3d24, which
 * is gSaveManager.workBuffers[1] + 0xE000, so byte 0xE605 of the game
 * being made (meaning of the byte in the game not looked at). */
#define gMakerMaticGameE000 target_021c3d24
#define MAKERMATIC_GAME_LENGTH_BYTE 0x605

/* ---- Callbacks -------------------------------------------------------------
 * gMakerMaticCallbacks (data_ov008_021e5540, 50 entries): pointers to member
 * functions of the scene, stored in a widget with the adjustment lowered by
 * SCENE_CALLBACK_ADJUST (wwdiy/scene.h). Entries stored by matched code: */
enum MakerMaticCallback {
    MAKERMATIC_CB_OPEN_SHOP = 4,           /* 021e2a10 OpenSelectedRecordCategory */
    MAKERMATIC_CB_OPEN_COMIC_MAKER = 5,    /* 021e29ac EnterSceneMode18WithDefaultRecord */
    MAKERMATIC_CB_OPEN_COMIC_MAKER_B = 10, /* 021e29ac */
    MAKERMATIC_CB_LENGTH_DEMO = 11,        /* 021e2464 StartRecordPanelSlide */
    MAKERMATIC_CB_BACK_TO_CATEGORIES = 13, /* 021e0174 SetGlobalTimerD4AndCall */
    MAKERMATIC_CB_OPEN_GAME_MAKER = 14,    /* 021e2910 EnterSceneMode10WithDefaultRecord */
    MAKERMATIC_CB_SLOTS_OPENED = 15,       /* 021e0744 ActivateRecordSlotSelection */
    MAKERMATIC_CB_OPEN_LENGTH = 17,        /* 021e2210 InitRecordScenePrompt */
    MAKERMATIC_CB_OPEN_NAME_ENTRY = 20,    /* 021e1a78 OpenTextEditorMode */
    MAKERMATIC_CB_LENGTH_DEMO_MOVE = 22,   /* 021e2610 StartButtonPressAnimation */
    MAKERMATIC_CB_SHOW_SLOTS = 24,         /* 021e0e6c OpenCategoryRecordWhenReady */
    MAKERMATIC_CB_NAME_CANCELLED = 25,     /* 021e209c ShowRecordScenePrompt_021e209c */
    MAKERMATIC_CB_LEAVE = 26,              /* 021e28dc CommitSaveAndMarkDirty */
    MAKERMATIC_CB_OPEN_RECORD_MAKER = 27,  /* 021e2974 RequestSceneModeChange */
    MAKERMATIC_CB_NAME_CANCEL = 28,        /* 021e1f98 CloseRecordSlotDialog */
    MAKERMATIC_CB_NAME_CONFIRM = 29,       /* 021e1d04 CommitTextEditorMode */
    MAKERMATIC_CB_COPY_END = 30,           /* 021e0f7c CommitRecordSlotSave */
    MAKERMATIC_CB_COPY_END_B = 31,         /* 021e0f7c */
    MAKERMATIC_CB_START_COPY = 32,         /* 021e17f8 ShowRecordSlotPrompt */
    MAKERMATIC_CB_DELETE_CONFIRMED = 33,   /* 021e27e4 CommitSelectedCreationRecord */
    MAKERMATIC_CB_SLOTS_STEP = 38,         /* 021e0710 CheckRecordSlotActivation */
    MAKERMATIC_CB_EDIT_TITLE = 39,         /* 021e1cc4 OpenCreationTextEditor */
    MAKERMATIC_CB_OPEN_RECORD_MAKER_B = 40, /* 021e2974 */
    MAKERMATIC_CB_LENGTH_BLINK = 42,       /* 021e2724 UpdateBlinkingRecordPanel */
    MAKERMATIC_CB_OPEN_GAME_MAKER_B = 43,  /* 021e2910 */
    MAKERMATIC_CB_OPEN_SLOTS = 46,         /* 021e0500 OpenRecordSlotScreen */
    MAKERMATIC_CB_SHOW_LABEL = 47,         /* 021e2ad4 ShowIndexedSpriteFrame_021e2ad4 */
    MAKERMATIC_CB_LENGTH_DEMO_END = 48,    /* 021e268c OpenBlinkingRecordPanel */
    MAKERMATIC_CB_LENGTH_DEMO_WAIT = 49,   /* 021e25b4 SetControlSpriteAndPosition */
    MAKERMATIC_CALLBACKS = 50
};
#define gMakerMaticCallbacks target_021e5540
#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback gMakerMaticCallbacks[MAKERMATIC_CALLBACKS];
#ifdef __cplusplus
}
#endif
/* Stores entry `index` of gMakerMaticCallbacks in a callback field. */
#define MAKERMATIC_SET_CALLBACK(field, index) do {     SceneCallback entry_ = gMakerMaticCallbacks[index];     entry_.adjust -= SCENE_CALLBACK_ADJUST;     (field) = entry_; } while (0)

/* ---- Widgets -------------------------------------------------------------
 * The 0x170-byte sprite control (MenuSprite of wwdiy/menu_ui.h), with the
 * byte at 0x2C inside its motion: bit 0 is the control's active bit, which
 * SetAnimationActive writes (MakerWidget.flags2C of wwdiy/microgame_maker.h);
 * an inactive button is drawn greyed and ignores presses. */
typedef struct MakerMaticSprite {
    void *vtable;
    unsigned char pad4[0xC - 0x4];
    int timer;                     /* 0x0C */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */
    unsigned char flags21;
    unsigned char pad22[0x24 - 0x22];
    unsigned char motion[8];       /* 0x24 its keyframe animation (UpdateAnimationTimer) */
    unsigned char active : 1;      /* 0x2C bit 0 (SetAnimationActive) */
    unsigned char flags2C : 7;
    unsigned char pad2D[0x58 - 0x2D];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback press;           /* 0x6C called with the sprite when it is pressed */
    unsigned char pad74[0xB4 - 0x74];
    SceneCallback done;            /* 0xB4 */
    unsigned char id;              /* 0xBC the slot or option a button stands for */
    unsigned char padBD[0xC0 - 0xBD];
    unsigned char sound[8];        /* 0xC0 */
    unsigned char image[0x164 - 0xC8]; /* 0xC8 the sprite image (SetSpriteAnimationIndex) */
    /* 0x164 OAM attribute 2: bits 12-15 the palette (MAKERMATIC_PALETTE_*). */
    unsigned short attributes;
    unsigned char pad166[0x16C - 0x166];
    short target;                  /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h) */
    unsigned char pad16E[0x170 - 0x16E];
} MakerMaticSprite;
MAKERMATIC_FIELD(MakerMaticSprite, x, 0x14);
MAKERMATIC_FIELD(MakerMaticSprite, flags, 0x20);
MAKERMATIC_FIELD(MakerMaticSprite, motion, 0x24);
MAKERMATIC_FIELD(MakerMaticSprite, receiver, 0x58);
MAKERMATIC_FIELD(MakerMaticSprite, press, 0x6C);
MAKERMATIC_FIELD(MakerMaticSprite, done, 0xB4);
MAKERMATIC_FIELD(MakerMaticSprite, id, 0xBC);
MAKERMATIC_FIELD(MakerMaticSprite, image, 0xC8);
MAKERMATIC_FIELD(MakerMaticSprite, attributes, 0x164);
MAKERMATIC_FIELD(MakerMaticSprite, target, 0x16C);
MAKERMATIC_CHECK(sizeof(MakerMaticSprite) == 0x170);
/* MakerMaticSprite.attributes palettes of the pattern thumbnails
 * (DrawRecordSlotEntry): 2 for every thumbnail, 0 for the patterns the
 * song uses. */
#define MAKERMATIC_PALETTE_USED 0
#define MAKERMATIC_PALETTE_UNUSED 2
#define MAKERMATIC_ACTIVE_BIT 0x01
#define MAKERMATIC_MOTION_OFFSET 0x24      /* MakerMaticSprite.motion, for byte addressing */
MAKERMATIC_FIELD(MakerMaticSprite, motion, MAKERMATIC_MOTION_OFFSET);


/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* A preview descriptor (InitWidgetArray, InitPreviewDescriptor), as
 * ComicPlayer.preview of wwdiy/comic_player.h: InitPreviewDescriptor(
 * &preview, canvas, 39, 1) and DrawTileGraphicToLayers put a game's
 * thumbnail on the sub screen. */
typedef struct MakerMaticPreview {
    CanvasSurface *canvas;
    unsigned char pad4[0xC - 0x4];
} MakerMaticPreview;
MAKERMATIC_CHECK(sizeof(MakerMaticPreview) == 0xC);
#define MAKERMATIC_PREVIEW_MODE 39

/* ---- The sprite arrays ---------------------------------------------------
 * Each array is attached to the widget list after it (AttachSpriteWidgetToVector
 * in InitNameEntryScene, with its layout table). */

/* categories (table data_ov008_021e5da4): the category screen. */
enum MakerMaticCategorySprite {
    MAKERMATIC_CATEGORY_GAME = 0,      /* SAVE_KIND_GAME: a category button's index is its kind */
    MAKERMATIC_CATEGORY_RECORD = 1,
    MAKERMATIC_CATEGORY_COMIC = 2,
    MAKERMATIC_CATEGORY_CURSOR = 3,    /* moved to the chosen category */
    MAKERMATIC_CATEGORY_DECOR = 4,     /* 4-7: animated with motions at setup (meaning unknown) */
    /* 8: the music switch: its animation is the music setting (IsStorageFlag2Clear);
     * probably pressed into func_ov008_021e0238, which flips SaveRecord.flags bit 2. */
    MAKERMATIC_CATEGORY_MUSIC = 8,
    MAKERMATIC_CATEGORY_9 = 9,         /* at (224, 177), animation 35 */
    MAKERMATIC_CATEGORY_10 = 10,       /* at (32, 177), animation 37 */
    MAKERMATIC_CATEGORY_SPRITES = 11
};
#define MAKERMATIC_CATEGORY_KINDS 3
/* The layout table of the category screen: 0x40-byte records, x at +2
 * and y at +4 (RecordLayout of wwdiy/record_player.h). The code reads the
 * x and y of the chosen kind's record through symbols inside the table. */
#define gMakerMaticCategoryX target_021e5da6
#define gMakerMaticCategoryY target_021e5da8
#define MAKERMATIC_LAYOUT_SHIFT 6      /* 0x40 bytes a record */

/* slotButtons (table data_ov008_021e6064): the bottom bar and labels of the
 * slot screen, at y 181 unless noted. Whether a slot button can be pressed
 * (`active`) follows the chosen slot (UpdateRecordSlotActions). */
enum MakerMaticSlotButton {
    /* 0 (x 16): shows animation kind + 1 on the slot screen; probably back
     * to the category screen. */
    MAKERMATIC_SLOT_BACK = 0,
    MAKERMATIC_SLOT_OK = 1,            /* (x 234) shown with the length choice */
    MAKERMATIC_SLOT_CANCEL = 2,        /* (x 22) likewise */
    /* 3-7: the slot's actions. An action's `active` bit is set when it can
     * be used for the chosen slot (UpdateRecordSlotActions): new and import
     * for an empty slot, edit, delete and copy for a filled one; new and
     * edit share a place, as do import and copy. Which handler each button
     * has is in the layout table (not read); the names follow the slot
     * state and the handlers that grey out these buttons. */
    MAKERMATIC_SLOT_NEW = 3,           /* (x 228) empty slot */
    MAKERMATIC_SLOT_EDIT = 4,          /* (x 228) filled slot */
    MAKERMATIC_SLOT_DELETE = 5,        /* (x 158) filled slot */
    MAKERMATIC_SLOT_COPY = 6,          /* (x 98) filled slot and the other one empty;
                                        * hidden during copy mode */
    MAKERMATIC_SLOT_IMPORT = 7,        /* (x 98) empty slot */
    MAKERMATIC_SLOT_8 = 8,             /* at (12, 11), animation 219 */
    MAKERMATIC_SLOT_9 = 9,             /* at (67, 17), animation 89 */
    MAKERMATIC_SLOT_LABEL = 10,        /* at (32, 176): gMakerMaticLabel */
    MAKERMATIC_SLOT_COPY_HERE = 11,    /* (x 22) copy mode: CopyRecordIntoSelectedSlot */
    MAKERMATIC_SLOT_COPY_CANCEL = 12,  /* (x 234) copy mode: RecordButtonPressHandler */
    MAKERMATIC_SLOT_BUTTONS = 13
};

/* slots (table data_ov008_021e5c64): the two slots. */
enum MakerMaticSlotSprite {
    MAKERMATIC_SLOT_A = 0,             /* 0-1: the slots; id is the slot, animation
                                        * kind * 6 + (empty ? 1 : 0), + 2 as copy source */
    MAKERMATIC_SLOT_B = 1,
    MAKERMATIC_SLOT_CURSOR = 2,        /* moved to the chosen slot */
    MAKERMATIC_SLOT_TITLE = 3,         /* 3-4: the slots' titles (DrawRecordSlotText);
                                        * the chosen one bounces */
    MAKERMATIC_SLOT_SPRITES = 5
};
#define MAKERMATIC_SLOT_ANIMATIONS 6       /* per kind */
#define MAKERMATIC_SLOT_ANIM_EMPTY 1
#define MAKERMATIC_SLOT_ANIM_COPY_SOURCE 2
#define MAKERMATIC_TITLE_BOUNCE 3          /* PushControlAnimationKeyframe on the chosen title */

/* lengthSprites (table data_ov008_021e5b64): the length choice. */
enum MakerMaticLengthSprite {
    MAKERMATIC_LENGTH_TAB = 0,         /* 0-1: the options; id is the option */
    MAKERMATIC_LENGTH_CURSOR = 2,      /* moved to the chosen option */
    /* 3: a sprite that moves across the demonstration (animations 120,
     * 121 and 123). */
    MAKERMATIC_LENGTH_RUNNER = 3,
    MAKERMATIC_LENGTH_SPRITES = 4
};
/* The two demonstrations: a row of marks numbered 1-8 (short) or 1-16
 * (long), 60 pixels apart, that scrolls by MAKERMATIC_SHORT_SCROLL or
 * MAKERMATIC_LONG_SCROLL pixels. */
#define MAKERMATIC_SHORT_MARKS 18
#define MAKERMATIC_LONG_MARKS 34
#define MAKERMATIC_SHORT_SCROLL (-480)
#define MAKERMATIC_LONG_SCROLL (-960)

/* patternSprites (table data_ov008_021e46c8): a record slot's song. */
#define MAKERMATIC_PATTERNS 24             /* MUSIC_PATTERNS of wwdiy/music.h */
#define MAKERMATIC_PATTERN_MARK 0          /* 0-23: animation 1 for the patterns the song plays */
#define MAKERMATIC_PATTERN_THUMBNAIL 24    /* 24-47: DrawGlyphToImageBuffer of each pattern */
#define MAKERMATIC_PATTERN_SPRITES 48

/* comicSprites (table data_ov008_021e37c8): a comic slot's four panels. */
#define MAKERMATIC_COMIC_PANELS 4
#define MAKERMATIC_COMIC_FRAME 0           /* 0-3 */
#define MAKERMATIC_COMIC_PANEL 4           /* 4-7: show comicPanels[i] */
#define MAKERMATIC_COMIC_SPRITES 8
/* A comic panel: 96 x 64 pixels, drawn at 4 bits per pixel into a 12 x 8-tile
 * canvas from the comic's 1-bit panel (GetRecordSlotData); a set bit is
 * colour 1, a clear one colour 14. */
#define MAKERMATIC_PANEL_WIDTH 96
#define MAKERMATIC_PANEL_HEIGHT 64
#define MAKERMATIC_PANEL_INK 1
#define MAKERMATIC_PANEL_PAPER 14

/* ---- The scene ------------------------------------------------------------- */
typedef struct MakerMatic {
    SceneBase base;
    /* 0x024C8 the creations in slots A and B (LoadSaveRecordToBuffer, group
     * MAKERMATIC_SAVE_GROUP); a slot is empty when IsValidArchiveHeader
     * fails. Each starts with a CreationHeader (wwdiy/save.h). */
    unsigned char slotData[MAKERMATIC_SLOTS][MAKERMATIC_SLOT_SIZE];
    SceneSpriteSet spriteFiles;    /* 0x224C8 Studio.NCER and Studio.NANR */
    /* 0x224D8 per slot, a 24 x 16-tile thumbnail of the game in it
     * (DrawMicrogameThumbnail; games only). */
    CanvasSurface thumbnails[MAKERMATIC_SLOTS];
    /* 0x22528 MBaseBWindow0.NCGR: the image the screen's question is drawn
     * into (DrawEditorPromptBackground: "Which game?" and the like). */
    CanvasSurface messageImage;
    CanvasSurface comicPanels[MAKERMATIC_COMIC_PANELS]; /* 0x22550 12 x 8 tiles each */
    /* 0x225F0 tilemaps (ConstructSceneControlBase, ReleaseTileBuffer): the
     * thumbnail's frame (StudioCanvas.NSCR, DrawTiledWindow), the prompt
     * frames MBaseWindow0-2.NSCR (SizePromptToText: 1 for the import notice,
     * 2 for the other prompts) and StudioBack0.NSCR. */
    BgLayer canvasFrame;
    BgLayer windowFrames[3];       /* 0x22604 */
    BgLayer backTilemap;           /* 0x22640 */
    /* 0x22654 sound handles: [0] the screen's sound effects
     * (MAKERMATIC_SOUND_*), [1] the music and the leaving sound, [2] unused
     * by matched code. */
    unsigned char sounds[3][8];
    SceneList categoryList;        /* 0x2266C */
    MakerMaticSprite categories[MAKERMATIC_CATEGORY_SPRITES]; /* 0x22744 enum MakerMaticCategorySprite */
    /* 0x23714 a list with no sprites: shown on the slot screen with its
     * timer reset (OpenRecordSlotScreen). */
    SceneList list23714;
    MakerMaticSprite slotButtons[MAKERMATIC_SLOT_BUTTONS]; /* 0x237EC enum MakerMaticSlotButton */
    /* 0x24A9C visible while the slot screen shows; the scene's update then
     * adds the frame to the kind's SaveRecord.editTime (IncrementCounter). */
    SceneList slotButtonList;
    MakerMaticSprite slots[MAKERMATIC_SLOT_SPRITES]; /* 0x24B74 enum MakerMaticSlotSprite */
    SceneList slotList;            /* 0x252A4 */
    MakerMaticSprite lengthSprites[MAKERMATIC_LENGTH_SPRITES]; /* 0x2537C enum MakerMaticLengthSprite */
    /* 0x2593C the length screen's list: its timer runs the demonstration
     * and the blinking after it, its step and done the callbacks. */
    SceneList lengthList;
    MakerMaticSprite shortMarks[MAKERMATIC_SHORT_MARKS]; /* 0x25A14 */
    SceneList shortList;           /* 0x273F4 shown for MAKERMATIC_LENGTH_SHORT */
    MakerMaticSprite longMarks[MAKERMATIC_LONG_MARKS]; /* 0x274CC */
    SceneList longList;            /* 0x2A5AC shown for MAKERMATIC_LENGTH_LONG */
    MakerMaticSprite patternSprites[MAKERMATIC_PATTERN_SPRITES]; /* 0x2A684 MAKERMATIC_PATTERN_* */
    SceneList patternList;         /* 0x2EB84 shown for a record slot that holds one */
    MakerMaticSprite comicSprites[MAKERMATIC_COMIC_SPRITES]; /* 0x2EC5C MAKERMATIC_COMIC_* */
    SceneList comicList;           /* 0x2F7DC shown for a comic slot that holds one */
    /* 0x2F8B4 placed at (128, 108) and hidden at setup; not used further by
     * matched code. */
    MenuPromptSprite promptSprite;
    /* 0x2FA44 the screen fade: the screen changes run from its `done`. */
    SceneFade fade;
    int length;                    /* 0x2FB20 the chosen game length, MAKERMATIC_LENGTH_* */
    /* 0x2FB24 the slot being copied from while the copy target is chosen;
     * -1 none. */
    int copySource;
    unsigned char pad2FB28[0x2FB44 - 0x2FB28];
    MakerMaticPreview preview;     /* 0x2FB44 the chosen slot's game thumbnail */
    /* 0x2FB50 the keyboard of the name entry (wwdiy/menu_ui.h), laid out by
     * InitializeNameKeyboardLayout(keyboard, 0x370, 12, 0x68, 0x34). */
    Keyboard keyboard;
    /* 0x3B19C the virtual base: the code finds it through vtable[-3]. */
} MakerMatic;
MAKERMATIC_FIELD(MakerMatic, slotData, 0x024C8);
MAKERMATIC_FIELD(MakerMatic, slotData[1], 0x124C8);
MAKERMATIC_FIELD(MakerMatic, spriteFiles, 0x224C8);
MAKERMATIC_FIELD(MakerMatic, spriteFiles.palette, 0x224D0);
MAKERMATIC_FIELD(MakerMatic, thumbnails, 0x224D8);
MAKERMATIC_FIELD(MakerMatic, messageImage, 0x22528);
MAKERMATIC_FIELD(MakerMatic, comicPanels, 0x22550);
MAKERMATIC_FIELD(MakerMatic, canvasFrame, 0x225F0);
MAKERMATIC_FIELD(MakerMatic, windowFrames, 0x22604);
MAKERMATIC_FIELD(MakerMatic, windowFrames[2], 0x2262C);
MAKERMATIC_FIELD(MakerMatic, backTilemap, 0x22640);
MAKERMATIC_FIELD(MakerMatic, sounds, 0x22654);
MAKERMATIC_FIELD(MakerMatic, categoryList, 0x2266C);
MAKERMATIC_FIELD(MakerMatic, categories, 0x22744);
MAKERMATIC_FIELD(MakerMatic, categories[MAKERMATIC_CATEGORY_CURSOR], 0x22B94);
MAKERMATIC_FIELD(MakerMatic, categories[MAKERMATIC_CATEGORY_MUSIC], 0x232C4);
MAKERMATIC_FIELD(MakerMatic, list23714, 0x23714);
MAKERMATIC_FIELD(MakerMatic, slotButtons, 0x237EC);
MAKERMATIC_FIELD(MakerMatic, slotButtons[MAKERMATIC_SLOT_NEW], 0x23C3C);
MAKERMATIC_FIELD(MakerMatic, slotButtons[MAKERMATIC_SLOT_LABEL].image, 0x24714);
MAKERMATIC_FIELD(MakerMatic, slotButtons[MAKERMATIC_SLOT_COPY_CANCEL], 0x2492C);
MAKERMATIC_FIELD(MakerMatic, slotButtonList, 0x24A9C);
MAKERMATIC_FIELD(MakerMatic, slots, 0x24B74);
MAKERMATIC_FIELD(MakerMatic, slots[MAKERMATIC_SLOT_CURSOR], 0x24E54);
MAKERMATIC_FIELD(MakerMatic, slotList, 0x252A4);
MAKERMATIC_FIELD(MakerMatic, lengthSprites, 0x2537C);
MAKERMATIC_FIELD(MakerMatic, lengthSprites[MAKERMATIC_LENGTH_CURSOR], 0x2565C);
MAKERMATIC_FIELD(MakerMatic, lengthSprites[MAKERMATIC_LENGTH_RUNNER], 0x257CC);
MAKERMATIC_FIELD(MakerMatic, lengthList, 0x2593C);
MAKERMATIC_FIELD(MakerMatic, lengthList.done, 0x259F0);
MAKERMATIC_FIELD(MakerMatic, shortMarks, 0x25A14);
MAKERMATIC_FIELD(MakerMatic, shortList, 0x273F4);
MAKERMATIC_FIELD(MakerMatic, longMarks, 0x274CC);
MAKERMATIC_FIELD(MakerMatic, longList, 0x2A5AC);
MAKERMATIC_FIELD(MakerMatic, patternSprites, 0x2A684);
MAKERMATIC_FIELD(MakerMatic, patternList, 0x2EB84);
MAKERMATIC_FIELD(MakerMatic, comicSprites, 0x2EC5C);
MAKERMATIC_FIELD(MakerMatic, comicList, 0x2F7DC);
MAKERMATIC_FIELD(MakerMatic, promptSprite, 0x2F8B4);
MAKERMATIC_FIELD(MakerMatic, fade, 0x2FA44);
MAKERMATIC_FIELD(MakerMatic, fade.done, 0x2FAF8);
MAKERMATIC_FIELD(MakerMatic, length, 0x2FB20);
MAKERMATIC_FIELD(MakerMatic, copySource, 0x2FB24);
MAKERMATIC_FIELD(MakerMatic, preview, 0x2FB44);
MAKERMATIC_FIELD(MakerMatic, keyboard, 0x2FB50);
MAKERMATIC_FIELD(MakerMatic, keyboard.randomText, 0x3B198);
MAKERMATIC_CHECK(sizeof(MakerMatic) == 0x3B19C);
#define MAKERMATIC_VIRTUAL_BASE 0x3B19C
/* The field +0x1C of the virtual base, found through the offset in
 * vtable[-3]: the time of one frame (20.12), as in ov007
 * (RECORD_PLAYER_FRAME_TIME_OFFSET of wwdiy/record_player.h). */
#define MAKERMATIC_FRAME_TIME_OFFSET 0x1C
/* Offsets for code that addresses the scene as bytes, where member access
 * compiles differently (each source says so). */
#define MAKERMATIC_SLOT_DATA_OFFSET 0x24C8
#define MAKERMATIC_SPRITE_SIZE 0x170
/* The offset of a member, as an int. */
#define MAKERMATIC_OFFSET(member) ((int)&((MakerMatic *)0)->member)
/* The byte holding the active bit (MakerMaticSprite.active) of
 * SceneBase.widgets[0], addressed from the scene start: the code clears it
 * whenever a step starts that locks the screen (meaning of the widget for
 * this screen unknown). */
#define MAKERMATIC_ACTIVE_BYTE 0x2C
#define MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene)     (((unsigned char *)(scene))[MAKERMATIC_OFFSET(base.widgets[0]) + MAKERMATIC_ACTIVE_BYTE])
MAKERMATIC_FIELD(MakerMatic, slotData, MAKERMATIC_SLOT_DATA_OFFSET);
MAKERMATIC_CHECK(sizeof(MakerMaticSprite) == MAKERMATIC_SPRITE_SIZE);

/* The scene's control (SceneBase.control) runs the screen's timed steps:
 * RestartControlAnimation(&control, frames) and then control.done. */

#endif
