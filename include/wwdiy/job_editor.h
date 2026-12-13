/* The job editor (overlay ov015): the screen of a graphics job. Wario hires
 * the player to draw the missing graphics of an unfinished game (message
 * bank 0x35: "You've been hired for a job drawing game graphics to finish
 * games"). There are 16 jobs, the built-in games G/B/B00.GP-B15.GP
 * (GetBuiltinGameBPath); each has one to five parts to draw, an area of an
 * object's frame or of the background. The screen has two tabs: the parts
 * (tab 0) and the game's title (tab 1, "You can change the game title
 * here"). A part is drawn in the graphics editor's part mode
 * (GRAPHICS_EDIT_BACKGROUND_PART / GRAPHICS_EDIT_OBJECT_PART of
 * wwdiy/graphics_editor.h). The menu buttons exit, save, play and ship the
 * job ("Exit job editing?", "Save?", "Ship it?", message bank 0x34).
 *
 * This is not the microgame editor's rule editor (ov019,
 * wwdiy/rule_editor.h): the old names of ov015 (RuleFrame, Category) were
 * guesses. Function names in the comments are the proposed renames (the
 * ov015 renames of the menu pass); notes: the ov015 notes of the menu pass
 * (to become docs/game_menus.md).
 *
 * The game being worked on is the one the editors edit
 * (GraphicsAppState.game, target_021cb850), which is
 * gSaveManager.workBuffers[1]; JobEditor.originalGame holds the job as
 * shipped on the cartridge, to restore a part from.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. JOB_EDITOR_FIELD checks each named field's
 * offset when a source includes this header. C and C++ compatible, plain C
 * types only. */
#ifndef WWDIY_JOB_EDITOR_H
#define WWDIY_JOB_EDITOR_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"

#define JOB_EDITOR_CAT2(a, b) a##b
#define JOB_EDITOR_CAT(a, b) JOB_EDITOR_CAT2(a, b)
#define JOB_EDITOR_FIELD(type, field, offset) \
    typedef char JOB_EDITOR_CAT(job_editor_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define JOB_EDITOR_CHECK(condition) \
    typedef char JOB_EDITOR_CAT(job_editor_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Jobs and parts --------------------------------------------------- */
#define JOB_COUNT 16               /* gJobParts entries; G/B/B00.GP-B15.GP */
#define JOB_PARTS 5                /* parts per job; unused ones are null */
#define JOB_NO_PART (-1)           /* gJobSelectedPart before a part is chosen */
/* The job is loaded with LoadSaveRecordToBuffer(gSaveManager, buffer,
 * SAVE_KIND_GAME, JOB_SAVE_GROUP, job). */
#define JOB_SAVE_GROUP 7
/* The game's title in the creation header (CreationHeader.title in
 * wwdiy/save.h): the code clears byte JOB_TITLE_END before drawing or
 * editing it, so the title is at most 24 bytes. */
#define JOB_TITLE 0x1C
#define JOB_TITLE_END 0x34
#define JOB_TITLE_BUFFER 25
/* CreationHeader.state: ShipJob sets it to 2 (probably "shipped"). */
#define JOB_HEADER_STATE 0xA5
#define JOB_STATE_SHIPPED 2

/* One layer of JobPart.layers: another object frame drawn at (x, y) over
 * the part (DrawJobPartWithLayers); object -1 none. */
typedef struct JobPartLayer {
    int object;
    int animation;
    int frame;
    short x;
    short y;
} JobPartLayer;
JOB_EDITOR_CHECK(sizeof(JobPartLayer) == 0x10);

/* A part to draw (the tables at data_ov015_021e1e0c-021e2d24, 0xA8 bytes
 * apart). Message 0x340006 + job * 5 + part is its label (EYES, NOSE,
 * MOUTH for job 4). */
typedef struct JobPart {
    int object;                    /* 0x00 object index; -1: a part of the background */
    int animation;                 /* 0x04 */
    int frame;                     /* 0x08 */
    short x;                       /* 0x0C the part's area in the frame or background, */
    short y;                       /* 0x0E in pixels; the graphics editor gets it in */
    short width;                   /* 0x10 tiles (OpenJobPartPainter) */
    short height;                  /* 0x12 */
    short iconX;                   /* 0x14 position of the part's icons on the screen */
    short iconY;                   /* 0x16 */
    JobPartLayer layers[9];        /* 0x18 */
} JobPart;
JOB_EDITOR_FIELD(JobPart, x, 0x0C);
JOB_EDITOR_FIELD(JobPart, width, 0x10);
JOB_EDITOR_FIELD(JobPart, iconX, 0x14);
JOB_EDITOR_FIELD(JobPart, layers, 0x18);
JOB_EDITOR_CHECK(sizeof(JobPart) == 0xA8);

/* GetJobPartShape: the part's frame sprite by its size (width x height). */
enum JobPartShape {
    JOB_SHAPE_32X32 = 0,           /* up to 32 x 32 */
    JOB_SHAPE_48 = 1,              /* width 33-48 */
    JOB_SHAPE_WIDE_TALL = 2,       /* width over 48, height over 48 */
    JOB_SHAPE_32X64 = 4,           /* width up to 32, height over 32 */
    JOB_SHAPE_WIDE_32 = 5,         /* width over 48, height 25-32 */
    JOB_SHAPE_WIDE_40 = 6,         /* height 33-40 */
    JOB_SHAPE_WIDE_24 = 7,         /* height up to 24 */
    JOB_SHAPE_WIDE_48 = 8          /* height 41-48 */
};
/* Sprite animations by shape: the part's frame (partWidgets[1-5]), the
 * cursor (partWidgets[JOB_CURSOR]); the painted mark is 66, or 67 for
 * JOB_SHAPE_WIDE_TALL. */
#define JOB_FRAME_ANIMATION 57
#define JOB_CURSOR_ANIMATION 0x45
#define JOB_MARK_ANIMATION 66
/* The tab's title sprite (widgets130F4[JOB_WIDGET_TAB_TITLE]) is 0x5E + tab. */
#define JOB_TAB_ANIMATION 0x5E

/* gJobEditorTab: the tab shown. */
enum JobTab {
    JOB_TAB_PARTS = 0,
    JOB_TAB_TITLE = 1
};
#define JOB_TABS 2

/* Message ids (bank 0x34 MesgGTBW, 0x35 MesgGTBB; 0 MesgCommonW). */
#define JOB_MESSAGE_BANK 0x34
#define JOB_HELP_BANK 0x35
#define JOB_MSG_DELETE_PART 0x340000   /* "Delete this job graphic?" */
#define JOB_MSG_EXIT 0x340001          /* "Exit job editing?" */
#define JOB_MSG_CHANGES_LOST 0x340002  /* "Your changes will not be saved. OK?" */
#define JOB_MSG_SAVE 0x340003          /* "Save?" */
#define JOB_MSG_SHIP 0x340004          /* "Ship it?" */
#define JOB_MSG_NAME_GAME 0x340005     /* "Name the game." */
#define JOB_MSG_PART_LABELS 0x340006   /* + job * JOB_PARTS + part */
#define JOB_MSG_HELP 0x350000          /* + tab: the sub screen help text */
#define JOB_MSG_SAVING 4               /* "Saving job!" */
#define JOB_MSG_BREAK_FIRST 5          /* 5-7: "How about taking a break?" and the like */
#define JOB_MSG_BREAK_COUNT 3
/* After this many frames (30 minutes) the save message suggests a break
 * (PickJobSavingMessage). */
#define JOB_BREAK_FRAMES 108000

/* Prompt layout passed to SizePromptToText with every message. */
#define JOB_PROMPT_ARGS 512, 1, 11, 12, 20

/* Sounds on JobEditor.sound (PlaySoundEffect). */
#define JOB_SOUND_SELECT_PART 0xE
#define JOB_SOUND_TITLE_DONE 8
#define JOB_SOUND_PART_DELETED 36
#define JOB_SOUND_SAVING 88

/* Scene modes passed to RequestSceneMode. */
#define JOB_MODE_GRAPHICS_EDITOR 11
#define JOB_MODE_PLAY 0x13
/* The int at SceneBase.manager + JOB_MANAGER_MODE is probably the mode of
 * the previous scene: ReenterJobEditor (0x021dedf0) redraws the parts when
 * it is JOB_MODE_GRAPHICS_EDITOR, and InitializeJobEditor keeps the job's
 * state when it is JOB_MODE_28 (meaning unknown). LeaveShippedJob passes
 * 28 to SetSpriteAnimation (0x02002288, a scene manager call). */
#define JOB_MODE_28 28
#define JOB_MANAGER_MODE 0x74

/* ---- The callback table ------------------------------------------------
 * gJobEditorCallbacks (data_ov015_021e3040): pointers to member functions
 * of the scene, stored with adjustment 0; a stored copy has the adjustment
 * lowered by SCENE_CALLBACK_ADJUST (wwdiy/scene.h). Entry 31 is not a
 * callback: it holds the names of the two tab backgrounds
 * (data_ov015_021e3138). */
enum JobEditorCallback {
    JOB_CB_SELECT_PART_0 = 0,      /* SelectJobPart: part buttons (also 1, 24, 34, 35) */
    JOB_CB_SELECT_PART_1 = 1,
    JOB_CB_SHOW_TAB_TITLE = 2,     /* ShowJobTabTitle */
    JOB_CB_CANCEL_TITLE = 3,       /* CancelJobTitle */
    JOB_CB_SHIP = 4,               /* ShipJob */
    JOB_CB_SWITCH_TAB = 5,         /* SwitchJobEditorTab: sound 0xD, then ShowJobEditorTab */
    JOB_CB_TITLE_CANCELLED = 6,    /* LoadScreenTilemapAndShowControlsAlt (not read) */
    JOB_CB_EXIT_OR_ASK_SAVE = 7,   /* ExitOrAskSaveJob (also 30) */
    JOB_CB_LEAVE = 8,              /* LeaveJobEditor (also 27) */
    JOB_CB_OPEN_WIDGET_SCENE = 9,  /* RequestSceneOfWidget */
    JOB_CB_PLAY = 10,              /* PlayJobGame */
    JOB_CB_SAVE_DONE = 11,         /* FinishJobSave */
    JOB_CB_PAINT_PART = 12,        /* OpenJobPartPainter */
    JOB_CB_ASK_SAVE = 13,          /* AskSaveJob */
    JOB_CB_SAVE = 14,              /* SaveJob */
    JOB_CB_DRAW_PART_LABEL = 15,   /* DrawJobPartLabel */
    JOB_CB_SAVE_DONE_LEAVE = 16,   /* FinishJobSaveAndLeave */
    JOB_CB_DELETE_PART = 17,       /* DeleteJobPartGraphic */
    JOB_CB_CLOSE = 18,             /* CloseJobEditor */
    JOB_CB_SHIPPED = 19,           /* LeaveShippedJob */
    JOB_CB_EDIT_TITLE = 20,        /* OpenJobTitleEditor */
    JOB_CB_TITLE_CLOSED = 21,      /* LoadScreenTilemapAndShowControls (not read) */
    JOB_CB_ASK_PLAY = 22,          /* PressPlayJobButton */
    JOB_CB_COMMIT_TITLE = 23,      /* CommitJobTitle */
    JOB_CB_SELECT_PART_2 = 24,
    JOB_CB_PRESS_PAINT = 25,       /* PressPaintButton */
    JOB_CB_ASK_DELETE_PART = 26,   /* AskDeleteJobPart */
    JOB_CB_LEAVE_2 = 27,
    JOB_CB_ASK_EXIT_AGAIN = 28,    /* AskExitJobEditingAgain */
    JOB_CB_SAVE_AND_LEAVE = 29,    /* SaveJobAndLeave */
    JOB_CB_EXIT_OR_ASK_SAVE_2 = 30,
    JOB_CB_ASK_SHIP = 32,          /* AskShipJob */
    JOB_CB_WARN_CHANGES_LOST = 33, /* WarnJobChangesLost */
    JOB_CB_SELECT_PART_3 = 34,
    JOB_CB_SELECT_PART_4 = 35,
    JOB_CB_ASK_EXIT = 36           /* AskExitJobEditing */
};
#define gJobEditorCallbacks target_021e3040 /* data_ov015_021e3040 */
/* gJobParts[job]: the job's JOB_PARTS parts (data_ov015_021e31c4). */
#define gJobParts target_021e31c4
/* The part chosen (data_020c0b68), JOB_NO_PART for none; kept while the
 * graphics editor runs. */
#define gJobSelectedPart target_020c0b68
/* The tab shown, enum JobTab (data_021a2c30). */
#define gJobEditorTab target_021a2c30

/* ---- Controls ---------------------------------------------------------- */

/* Sprite attribute bits (SceneSprite.attributes) as the code writes them:
 * the priority field gets 1 for the tabs not shown. */
typedef struct JobSpriteAttributes {
    unsigned short tile : 10;
    unsigned short priority : 2;
    unsigned short palette : 4;
} JobSpriteAttributes;

/* SceneSprite.flags bit 3: visible (SetControlVisibility). */
typedef struct JobControlFlags {
    unsigned char low : 3;
    unsigned char visible : 1;
    unsigned char high : 4;
} JobControlFlags;

/* The 0xE8-byte tab group (InitCallbackWidget, DestructWidgetBase_02012a18):
 * SelectNodeEntry sets `selected`, its handler is JOB_CB_SWITCH_TAB. */
typedef struct JobTabGroup {
    unsigned char pad0[0xD6];
    short selected;                /* 0xD6 the tab pressed; ShowJobEditorTab copies it */
    unsigned char padD8[0xE8 - 0xD8];
} JobTabGroup;
JOB_EDITOR_FIELD(JobTabGroup, selected, 0xD6);
JOB_EDITOR_CHECK(sizeof(JobTabGroup) == 0xE8);

/* The 0x174-byte tab button (ConstructDerivedObject, DestructWidget_020129c0). */
typedef struct JobTabButton {
    SceneSprite sprite;
    unsigned char pad170[4];
} JobTabButton;
JOB_EDITOR_CHECK(sizeof(JobTabButton) == 0x174);

/* The saving animation shown with the prompt is a MenuPromptSprite
 * (wwdiy/menu_ui.h; ConfigurePromptWindow and GetScenePromptConfig take it).
 * UpdateJobEditor calls IncrementCounter only while its state is 0. */

/* The screen fade (SceneFade, wwdiy/menu_ui.h): ShowControlWithParams mode
 * 1 fades in, mode 2 out; the screen's buttons set `done` before fading
 * out. */

/* The 0x30C-byte script panel (InitPromptSprite, DestructTextPanel,
 * InitSceneScriptSpriteControl, CheckScriptSceneReady); probably the shared
 * help and menu panel of the screens. It is given the prompt's frame and
 * list, the fade and the scene base's panel. */
typedef struct JobScriptPanel {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0xD8 - 0x5C];
    unsigned short unknownD8;      /* 0xD8 0x200 */
    unsigned char padDA[0x110 - 0xDA];
    void *promptFrame;             /* 0x110 JobEditor.promptFrame */
    void *promptList;              /* 0x114 SceneBase.promptList */
    void *fade;                    /* 0x118 JobEditor.fade */
    void *panel;                   /* 0x11C SceneBase.panel */
    unsigned char pad120[0x2E0 - 0x120];
    SceneCallback onLeave;         /* 0x2E0 JOB_CB_LEAVE_2 */
    SceneCallback onOpenScene;     /* 0x2E8 JOB_CB_OPEN_WIDGET_SCENE */
    unsigned char pad2F0[0x30C - 0x2F0];
} JobScriptPanel;
JOB_EDITOR_FIELD(JobScriptPanel, receiver, 0x58);
JOB_EDITOR_FIELD(JobScriptPanel, unknownD8, 0xD8);
JOB_EDITOR_FIELD(JobScriptPanel, promptFrame, 0x110);
JOB_EDITOR_FIELD(JobScriptPanel, panel, 0x11C);
JOB_EDITOR_FIELD(JobScriptPanel, onLeave, 0x2E0);
JOB_EDITOR_CHECK(sizeof(JobScriptPanel) == 0x30C);

/* The 0xB64C-byte text input editor (ConstructSceneMenuControls,
 * DestructMenuWidget), the class of GraphicsTextEditor in
 * wwdiy/graphics_editor.h, which names only two of the three buttons. */
typedef struct JobTitleEditor {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0xB4 - 0x5C];
    SceneCallback done;            /* 0xB4 run when its closing animation ends */
    unsigned char padBC[0xAC30 - 0xBC];
    SceneSprite buttons[3];        /* 0xAC30 shown while it is open */
    unsigned char padB080[0xB630 - 0xB080];
    SceneCallback onConfirm;       /* 0xB630 */
    SceneCallback onCancel;        /* 0xB638 */
    unsigned char padB640[0xB648 - 0xB640];
    void (*pickHint)(void);        /* 0xB648 PickRandomMessageFromBank29 */
} JobTitleEditor;
JOB_EDITOR_FIELD(JobTitleEditor, receiver, 0x58);
JOB_EDITOR_FIELD(JobTitleEditor, done, 0xB4);
JOB_EDITOR_FIELD(JobTitleEditor, buttons, 0xAC30);
JOB_EDITOR_FIELD(JobTitleEditor, onConfirm, 0xB630);
JOB_EDITOR_FIELD(JobTitleEditor, onCancel, 0xB638);
JOB_EDITOR_FIELD(JobTitleEditor, pickHint, 0xB648);
JOB_EDITOR_CHECK(sizeof(JobTitleEditor) == 0xB64C);

/* menuButtons (layout data_ov015_021e3584). */
enum JobMenuButton {
    JOB_BUTTON_EXIT = 0,           /* AskExitJobEditing */
    JOB_BUTTON_SAVE = 1,           /* AskSaveJob */
    JOB_BUTTON_PLAY = 2,           /* PressPlayJobButton */
    JOB_BUTTON_SHIP = 3            /* AskShipJob */
};
/* partWidgets (layout data_ov015_021e3684): for part p, [1 + p] its frame
 * (a button: SelectJobPart), [6 + p] its icon, [11 + p] the mark shown once
 * it is painted; [16] the cursor on the chosen part. */
#define JOB_PART_FRAME(part) (1 + (part))
#define JOB_PART_ICON(part) (6 + (part))
#define JOB_PART_MARK(part) (11 + (part))
#define JOB_CURSOR 16
#define JOB_PART_WIDGETS 17
/* partButtons (layout data_ov015_021e3204). */
#define JOB_BUTTON_PAINT 0         /* PressPaintButton: paint the part or edit the title */
#define JOB_BUTTON_DELETE 1        /* AskDeleteJobPart */
/* widgets130F4: [2] the tab's title sprite, [3] a pointer that moves
 * diagonally (UpdateJobEditor). */
#define JOB_WIDGET_TAB_TITLE 2
#define JOB_WIDGET_POINTER 3

/* ---- The scene --------------------------------------------------------- */
typedef struct JobEditor {
    SceneBase base;                /* 0x00000 */
    /* 0x024C8 the job as shipped, loaded from save group JOB_SAVE_GROUP
     * (SetUpJobEditorScreens); parts are restored from it. */
    unsigned char originalGame[0x10000];
    SceneSpriteSet sprites;        /* 0x124C8 the sprites of every widget */
    /* 0x124D8 the image "Name the game." is drawn on
     * (DrawEditorPromptBackground; LoadCanvasCharFileWithFormat). */
    CanvasSurface messageBackground;
    /* 0x12500 the chosen part, drawn on sub BG0 (DrawJobPartPreview). */
    CanvasSurface partCanvas;
    /* 0x12528 the tile placement of partCanvas (InitPreviewDescriptor,
     * DrawTileGraphicToLayers); word 0 points at partCanvas. */
    CanvasSurface *partCanvasView;
    unsigned char partCanvasView4[0x12534 - 0x1252C];
    /* 0x12534 tilemaps (0x14 bytes each; LoadScreenTilemap). */
    unsigned char tilemap12534[0x14];
    unsigned char promptFrame[0x14];       /* 0x12548 the frame of the prompts */
    unsigned char deletePromptFrame[0x14]; /* 0x1255C the frame of JOB_MSG_DELETE_PART */
    unsigned char tabBackgrounds[JOB_TABS][0x14]; /* 0x12570 main BG0 per tab */
    unsigned char partFrame[0x14];         /* 0x12598 the border around partCanvas */
    unsigned char sound[8];                /* 0x125AC */
    JobTabGroup tabGroup;                  /* 0x125B4 */
    JobTabButton tabs[JOB_TABS];           /* 0x1269C */
    SceneList menuList;                    /* 0x12984 */
    SceneSprite menuButtons[4];            /* 0x12A5C enum JobMenuButton */
    SceneList list1301C;                   /* 0x1301C */
    SceneSprite widgets130F4[4];           /* 0x130F4 JOB_WIDGET_TAB_TITLE, JOB_WIDGET_POINTER */
    SceneList titleList;                   /* 0x136B4 */
    SceneSprite titleWidgets[2];           /* 0x1378C [1] shows the game's title */
    SceneList labelPanel;                  /* 0x13A6C the label of the chosen part */
    SceneSprite labelWidgets[2];           /* 0x13B44 [1] the label text */
    SceneList partList;                    /* 0x13E24 shown on the parts tab */
    SceneSprite partWidgets[JOB_PART_WIDGETS]; /* 0x13EFC JOB_PART_* */
    SceneList titleTabList;                /* 0x1576C shown on the title tab */
    SceneSprite titleTabWidgets[2];        /* 0x15844 [0] the game's title */
    SceneList partButtonList;              /* 0x15B24 */
    SceneSprite partButtons[2];            /* 0x15BFC JOB_BUTTON_PAINT, JOB_BUTTON_DELETE */
    MenuPromptSprite savingSprite;         /* 0x15EDC */
    SceneFade fade;                        /* 0x1606C */
    JobScriptPanel scriptPanel;            /* 0x16148 */
    JobTitleEditor titleEditor;            /* 0x16454 */
    int job;                               /* 0x21AA0 0-15, from gSaveManager.selection[0] */
    /* 0x21AA4 20.12 ticks, + 0x400 a frame, wrapping at 16: moves the
     * pointer (UpdateJobEditor). */
    int pointerPhase;
    void *vtable21AA8;                     /* 0x21AA8 a second base class (ConstructResourceHandle) */
} JobEditor;
JOB_EDITOR_FIELD(JobEditor, originalGame, 0x024C8);
JOB_EDITOR_FIELD(JobEditor, sprites, 0x124C8);
JOB_EDITOR_FIELD(JobEditor, messageBackground, 0x124D8);
JOB_EDITOR_FIELD(JobEditor, partCanvas, 0x12500);
JOB_EDITOR_FIELD(JobEditor, partCanvasView, 0x12528);
JOB_EDITOR_FIELD(JobEditor, tilemap12534, 0x12534);
JOB_EDITOR_FIELD(JobEditor, promptFrame, 0x12548);
JOB_EDITOR_FIELD(JobEditor, deletePromptFrame, 0x1255C);
JOB_EDITOR_FIELD(JobEditor, tabBackgrounds, 0x12570);
JOB_EDITOR_FIELD(JobEditor, partFrame, 0x12598);
JOB_EDITOR_FIELD(JobEditor, sound, 0x125AC);
JOB_EDITOR_FIELD(JobEditor, tabGroup, 0x125B4);
JOB_EDITOR_FIELD(JobEditor, tabGroup.selected, 0x1268A);
JOB_EDITOR_FIELD(JobEditor, tabs, 0x1269C);
JOB_EDITOR_FIELD(JobEditor, menuList, 0x12984);
JOB_EDITOR_FIELD(JobEditor, menuButtons, 0x12A5C);
JOB_EDITOR_FIELD(JobEditor, list1301C, 0x1301C);
JOB_EDITOR_FIELD(JobEditor, widgets130F4, 0x130F4);
JOB_EDITOR_FIELD(JobEditor, widgets130F4[JOB_WIDGET_TAB_TITLE], 0x133D4);
JOB_EDITOR_FIELD(JobEditor, widgets130F4[JOB_WIDGET_POINTER].x, 0x13558);
JOB_EDITOR_FIELD(JobEditor, titleList, 0x136B4);
JOB_EDITOR_FIELD(JobEditor, titleWidgets[1], 0x138FC);
JOB_EDITOR_FIELD(JobEditor, labelPanel, 0x13A6C);
JOB_EDITOR_FIELD(JobEditor, labelWidgets[1], 0x13CB4);
JOB_EDITOR_FIELD(JobEditor, partList, 0x13E24);
JOB_EDITOR_FIELD(JobEditor, partWidgets, 0x13EFC);
JOB_EDITOR_FIELD(JobEditor, partWidgets[JOB_CURSOR], 0x155FC);
JOB_EDITOR_FIELD(JobEditor, partWidgets[JOB_CURSOR].image, 0x156C4);
JOB_EDITOR_FIELD(JobEditor, titleTabList, 0x1576C);
JOB_EDITOR_FIELD(JobEditor, titleTabWidgets, 0x15844);
JOB_EDITOR_FIELD(JobEditor, partButtonList, 0x15B24);
JOB_EDITOR_FIELD(JobEditor, partButtons[JOB_BUTTON_DELETE], 0x15D6C);
JOB_EDITOR_FIELD(JobEditor, savingSprite, 0x15EDC);
JOB_EDITOR_FIELD(JobEditor, fade, 0x1606C);
JOB_EDITOR_FIELD(JobEditor, fade.done, 0x16120);
JOB_EDITOR_FIELD(JobEditor, scriptPanel, 0x16148);
JOB_EDITOR_FIELD(JobEditor, titleEditor, 0x16454);
JOB_EDITOR_FIELD(JobEditor, titleEditor.onConfirm, 0x21A84);
JOB_EDITOR_FIELD(JobEditor, job, 0x21AA0);
JOB_EDITOR_FIELD(JobEditor, pointerPhase, 0x21AA4);
JOB_EDITOR_FIELD(JobEditor, vtable21AA8, 0x21AA8);

#endif
