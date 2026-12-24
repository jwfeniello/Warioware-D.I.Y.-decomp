/* The company building, WarioWare D.I.Y. Inc. (ov004): the lobby and the
 * rooms off it. Its files are in Menu/Company (CompanyBHome*, CompanyBTut*,
 * CompanyBBeit*, CompanyBDojo*) and its texts in message bank 8
 * (MesgCompanyW.bmg, COMPANY_MESSAGE).
 *
 *   lobby         three doors (CompanyDoor): Penny's Construction Class,
 *                 the freelance design jobs and the assembly dojo
 *   class         the lesson kinds: games, records, comics
 *   lessons       the three game lessons (Ladybug, Balloon POP!,
 *                 Butterflies)
 *   steps         the steps of one lesson, a scrolling list
 *   jobs          16 design jobs ("Beit", part-time work)
 *   dojo          32 assembly techniques, each with a problem, hint
 *                 pages and a result screen
 *
 * The scene is scene mode 6 (SCENE_MODE_COMPANY in wwdiy/main_menu.h).
 * The room shown is the global gCompanyRoom (enum CompanyRoom); the scene
 * loads each room's graphics (LoadCompanyRoomGraphics) and shows its
 * widget lists. Field notes: docs/game_menus.md (ov004).
 *
 * The scene object (CompanyScene) comes from its constructor
 * (ConstructCompanyScene) and destructor (DestructCompanyScene).
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset; names with an offset in them (unknown2B4C) are
 * fields whose use is not known yet. COMPANY_FIELD checks each named
 * field's offset when a source includes this header, so a wrong pad size
 * fails to compile. To add a field: split the pad that covers its offset and
 * add a check. C and C++ compatible, plain C types only; it includes
 * wwdiy/menu_ui.h (and through it wwdiy/scene.h). */
#ifndef WWDIY_COMPANY_H
#define WWDIY_COMPANY_H
#include "wwdiy/menu_ui.h"

#define COMPANY_CAT2(a, b) a##b
#define COMPANY_CAT(a, b) COMPANY_CAT2(a, b)
#define COMPANY_FIELD(type, field, offset) \
    typedef char COMPANY_CAT(company_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define COMPANY_CHECK(condition) \
    typedef char COMPANY_CAT(company_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Rooms and globals ---------------------------------------------------
 * gCompanyRoom (data_021a2b5d): the room the scene shows. Each value has
 * its own graphics in LoadCompanyRoomGraphics and display set-up in
 * SetUpCompanyRoomDisplay. */
enum CompanyRoom {
    COMPANY_ROOM_LOBBY = 0,        /* CompanyBHome; entrance 0 or 1 by save progressFlags[7] */
    COMPANY_ROOM_JOBS = 1,         /* CompanyBBeit: the job list */
    COMPANY_ROOM_CLASS = 2,        /* CompanyBTut: games, records or comics (gCompanyLessonKind) */
    COMPANY_ROOM_LESSONS = 3,      /* CompanyBTut: the three game lessons */
    COMPANY_ROOM_STEPS = 4,        /* CompanyBTut: the steps of lesson gCompanyLesson */
    COMPANY_ROOM_DOJO = 5,         /* CompanyBDojo: the technique list */
    /* CompanyBDojoBStart: one technique's problem; Start opens its game
     * in the editor, problemSprites[7] plays it (problemSprites). */
    COMPANY_ROOM_PROBLEM = 6,
    /* CompanyBDojoTHint; sprites22A10: a technique's "Game NN" and
     * "Object NN" and a button that opens its game of save group 9 in the
     * editor (SetUpTechniqueExample, EditTechniqueExample). Probably a
     * worked example; how the player gets here is not known. */
    COMPANY_ROOM_HINT = 7,
    /* CompanyBDojoBResult0/1, Judge: the judging of the technique tried
     * (UpdateResultRoom; gCompanyDojoResult). */
    COMPANY_ROOM_RESULT = 8,
    /* The technique's explanation pages (hintSprites, hintPage,
     * techniqueHints, per-technique pictures LoadCompanyRoomGraphics_data_021ed2d8 and
     * 021ee398): after a pass, or from the dojo for a completed technique. */
    COMPANY_ROOM_EXPLANATION = 9,
    COMPANY_ROOM_9 = COMPANY_ROOM_EXPLANATION  /* the earlier name */
};

/* gCompanyDoor (data_021a2b5c): the lobby door selected
 * (SelectClassDoor-2, DrawLobbyDoors). */
enum CompanyDoor {
    COMPANY_DOOR_CLASS = 0,        /* message 0x16C "Come in here for lessons" */
    COMPANY_DOOR_JOBS = 1,         /* message 0x167 "draw art to complete games" */
    COMPANY_DOOR_DOJO = 2          /* message 0x168 "advanced assembly tricks" */
};

/* gCompanyLessonKind (data_021a2b73): the kind chosen in the class room,
 * as ShowCompanyRoomMessage words it (messages 0x190-0x192). */
enum CompanyLessonKind {
    COMPANY_LESSON_GAMES = 0,
    COMPANY_LESSON_RECORDS = 1,
    COMPANY_LESSON_COMICS = 2
};

/* Lessons and steps. The save keeps the steps cleared per lesson
 * (GetLessonProgress(save, kind, lesson), SaveRecord.lessonStepsDone);
 * the game lessons have 6, 8 and 8 steps, and a lesson with no more than
 * that many cleared still has a new step. gCompanyLesson (data_021a2b71)
 * is the game lesson whose steps are shown. */
#define COMPANY_GAME_LESSONS 3
#define COMPANY_LESSON_0_STEPS 6
#define COMPANY_LESSON_1_STEPS 8
#define COMPANY_LESSON_2_STEPS 8

#define COMPANY_JOBS 16            /* jobStates, CountCompletedGroupsOfFour */
#define COMPANY_TECHNIQUES 32      /* techniqueStates, CountCompletedGroupsOfEight */
#define COMPANY_HINT_PAGES 5       /* at most, per technique (data_ov004_021ea6dc) */

/* jobStates (ReadJobStates) and techniqueStates: from the save's
 * status bytes (3 complete). */
#define COMPANY_ENTRY_PLAYED 0     /* status set, no saved entry */
#define COMPANY_ENTRY_SAVED 1      /* status set and GetJobSlotEntry non-zero */
#define COMPANY_ENTRY_LOCKED 2     /* status 0 */
#define COMPANY_STATUS_COMPLETE 3  /* GetJobStatus/Secondary */

/* Messages: bank 8, MesgCompanyW.bmg. */
#define COMPANY_MESSAGE_BANK 8
#define COMPANY_MESSAGE(index) (0x80000 + (index))
#define COMPANY_MSG_ERASE_JOB 0x1F         /* "Delete this job data?" */
#define COMPANY_MSG_TRY_AGAIN 0xE2         /* "Try again?" (a technique not passed) */
#define COMPANY_MSG_COMICS_FULL 0x193      /* "Your D.I.Y. Comics shelf space is full." */
#define COMPANY_MSG_RECORDS_FULL 0x194     /* "Your D.I.Y. Music shelf space is full." */
#define COMPANY_MSG_GAMES_FULL 0x197       /* "Your D.I.Y. Games shelf space is full." */
/* Message 3 of bank 0 (MesgCommonW.bmg): "Saving!". */
#define COMPANY_COMMON_MSG_SAVING 3

/* The arguments after the message that every prompt here passes to
 * SizePromptToText(scene, frame, message, firstTile, unknown, openSound,
 * closeSound, buttonRise); the frame is windowTilemap1 or windowTilemap2. */
#define COMPANY_PROMPT_FIRST_TILE 0x240
#define COMPANY_PROMPT_ARGS COMPANY_PROMPT_FIRST_TILE, 1, MENU_PROMPT_OPEN_SOUND,     MENU_PROMPT_CLOSE_SOUND, PROMPT_BUTTON_RISE

/* Sounds on base.sounds[0] (PlaySoundEffect). */
#define COMPANY_SOUND_SELECT 14            /* a list row or technique chosen */
#define COMPANY_SOUND_PAGE 7               /* the list scrolled by a page */
#define COMPANY_SOUND_ERASED 36            /* a job's saved data erased */
#define COMPANY_SOUND_GRAB 44              /* the list's scroll handle grabbed */
#define COMPANY_SOUND_SCROLL 46            /* the list scrolled by dragging (PlaySoundOnce, sounds[1]) */
#define COMPANY_SOUND_SAVING 88            /* the saving window opens */
/* Sequences started on data_020ca010 (PlayMusicOnce; probably the
 * menu music player). StopMusic(.., COMPANY_MUSIC_FADE_FRAMES)
 * before a fade out that leaves the room. */
#define COMPANY_MUSIC_FADE_FRAMES 16
#define COMPANY_SEQ_PROBLEM_START 343      /* a technique's problem starts */
#define COMPANY_SEQ_RESULT_1 345           /* result room, first judge frame (0x159) */
#define COMPANY_SEQ_RESULT_2 346           /* second judge frame (0x15A) */
#define COMPANY_SEQ_PASSED 347             /* result: passed */
#define COMPANY_SEQ_FAILED 348             /* result: not passed */
#define COMPANY_SEQ_TRY_AGAIN 350          /* with the "Try again?" prompt */

/* The fade: modes SCENE_FADE_IN and SCENE_FADE_OUT, usually 16 frames. */
#define COMPANY_FADE_FRAMES 16

/* The brand (SaveRecord.brand, FACTORY_SAVE_BRAND in
 * wwdiy/factory_settings.h): the label of the player's creations, typed
 * on the keyboard after the first game lesson (message 0x16F repeats it). */
#define COMPANY_BRAND_SIZE 19

/* ---- Helper objects ------------------------------------------------------ */

/* The 0x8C8-byte label canvases at CompanyScene.labels
 * (ConstructCompanyLabels, InitCompanyLabels, ReleaseCompanyLabels;
 * the destructor calls DestructCompanyLabels on it, which is its destructor).
 * Texts are drawn into these surfaces with its own font and queued to
 * VRAM; the two caches remember which text each surface already holds. */
#define COMPANY_PANELS 2
#define COMPANY_SPRITE_LABELS 40
#define COMPANY_ROW_LABELS 8
typedef struct CompanyLabels {
    /* 0x000 28 x 16 tiles: text panels (DrawCenteredTextPanel). */
    CanvasSurface panels[COMPANY_PANELS];
    /* 0x050 10 x 2 tiles each: labels drawn into a sprite's characters
     * (DrawCachedSpriteLabel). */
    CanvasSurface spriteLabels[COMPANY_SPRITE_LABELS];
    /* 0x690 22 x 2 tiles each: list row labels on a BG (DrawCachedRowLabel). */
    CanvasSurface rowLabels[COMPANY_ROW_LABELS];
    CanvasSurface centered;        /* 0x7D0 20 x 2 tiles (DrawCenteredLabel) */
    const char *spriteLabelTexts[COMPANY_SPRITE_LABELS]; /* 0x7F8 text in spriteLabels[i] */
    const char *rowLabelTexts[COMPANY_ROW_LABELS];       /* 0x898 text in rowLabels[i] */
    unsigned char spriteLabelCount; /* 0x8B8 entries of spriteLabelTexts in use */
    unsigned char rowLabelCount;   /* 0x8B9 entries of rowLabelTexts in use */
    unsigned char pad8BA[2];
    /* 0x8BC an NNSG2dFont from Common/PatternFont02_S.NFTR
     * (LoadCompanyLabelFont); DrawCenteredLabel uses it. */
    unsigned char font[8];
    void *fontFile;                /* 0x8C4 the loaded font file */
} CompanyLabels;
COMPANY_FIELD(CompanyLabels, spriteLabels, 0x050);
COMPANY_FIELD(CompanyLabels, rowLabels, 0x690);
COMPANY_FIELD(CompanyLabels, centered, 0x7D0);
COMPANY_FIELD(CompanyLabels, spriteLabelTexts, 0x7F8);
COMPANY_FIELD(CompanyLabels, rowLabelTexts, 0x898);
COMPANY_FIELD(CompanyLabels, spriteLabelCount, 0x8B8);
COMPANY_FIELD(CompanyLabels, rowLabelCount, 0x8B9);
COMPANY_FIELD(CompanyLabels, font, 0x8BC);
COMPANY_FIELD(CompanyLabels, fontFile, 0x8C4);
COMPANY_CHECK(sizeof(CompanyLabels) == 0x8C8);

/* The 0x170-byte sprite control (MenuSprite in wwdiy/menu_ui.h) with the
 * fields ov004 uses that MenuSprite does not name. */
typedef struct CompanySprite {
    void *vtable;
    unsigned char pad4[0x8 - 0x4];
    /* 0x08 a widget the sprite follows (BuildCompanyWidgetTree points
     * it at CompanyScene.widgets[0] or [1]; meaning probably the scroll
     * position). */
    void *follow;
    unsigned char padC[0x10 - 0xC];
    /* 0x10 probably the position on the screen (the list's position
     * added; as MenuSprite.screenX/screenY): the scrolling list compares
     * the touch y with the scroll handle's screenY (PressListBar)
     * and remembers it when the handle is grabbed (GrabListHandle). */
    short screenX;
    short screenY;
    short x;                       /* 0x14 */
    short y;                       /* 0x16 relative to its list */
    unsigned char pad18[0x22 - 0x18];
    /* 0x22 while the sprite is held `hold` is called again: probably after
     * this many frames the first time, then every repeatRate frames. */
    unsigned char repeatDelay : 5;
    unsigned char flags22 : 3;
    unsigned char repeatRate : 5;  /* 0x23 */
    unsigned char flags23 : 3;
    unsigned char motion[0x2C - 0x24]; /* 0x24 its keyframe animation (start) */
    /* 0x2C bit 0: the button can be pressed (the hint page arrows, the job
     * buttons); cleared to disable it. */
    unsigned char enabled : 1;
    unsigned char flags2C : 7;
    unsigned char pad2D[0x58 - 0x2D];
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C */
    unsigned char pad64[0x9C - 0x64];
    SceneCallback hold;            /* 0x9C called on a repeat while held (MenuSprite.callback9C) */
    unsigned char padA4[0xB4 - 0xA4];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char id;              /* 0xBC */
    unsigned char padBD[0xC8 - 0xBD];
    unsigned char image[0x164 - 0xC8]; /* 0xC8 the sprite image */
    unsigned short attributes;     /* 0x164 OAM attribute 2 (SCENE_SPRITE_PRIORITY_MASK) */
    unsigned char pad166[0x170 - 0x166];
} CompanySprite;
COMPANY_FIELD(CompanySprite, follow, 0x08);
COMPANY_FIELD(CompanySprite, screenY, 0x12);
COMPANY_FIELD(CompanySprite, y, 0x16);
COMPANY_FIELD(CompanySprite, motion, 0x24);
COMPANY_FIELD(CompanySprite, receiver, 0x58);
COMPANY_FIELD(CompanySprite, step, 0x5C);
COMPANY_FIELD(CompanySprite, hold, 0x9C);
COMPANY_FIELD(CompanySprite, done, 0xB4);
COMPANY_FIELD(CompanySprite, id, 0xBC);
COMPANY_FIELD(CompanySprite, image, 0xC8);
COMPANY_FIELD(CompanySprite, attributes, 0x164);
COMPANY_CHECK(sizeof(CompanySprite) == sizeof(MenuSprite));
/* Sprite priority 2 in attribute 2 (SCENE_SPRITE_PRIORITY_MASK). */
#define COMPANY_SPRITE_PRIORITY_2 0x0800

/* A 0x17C-byte sprite (ConstructSwingSprite, DestructSwingSprite):
 * a sprite control that swings: UpdateSwingSprite sets its
 * rotation from a damped sine while swingTime counts down. The lobby's
 * zoomSprites. */
typedef struct CompanySwingSprite {
    MenuSprite sprite;
    int swingTime;                 /* 0x170 counts down to 0 */
    int swingLength;               /* 0x174 swingLength - swingTime is the sine's argument */
    unsigned short swingDecay;     /* 0x178 */
    unsigned char pad17A[2];
} CompanySwingSprite;
COMPANY_FIELD(CompanySwingSprite, swingTime, 0x170);
COMPANY_FIELD(CompanySwingSprite, swingDecay, 0x178);
COMPANY_CHECK(sizeof(CompanySwingSprite) == 0x17C);
/* Fields of the sprite image the swing sets (offsets in the sprite):
 * scale x and y 0x1000 (1.0) at construction, the rotation, and bit 0 of
 * 0xDF (set at construction; probably "affine"). */
#define COMPANY_SWING_SCALE_X 0xD4
#define COMPANY_SWING_SCALE_Y 0xD8
#define COMPANY_SWING_ROTATION 0xDC

/* The tilemaps the rooms load into their BGs (CopyWholeTilemap,
 * CopyTilemapRectangle): the same 0x14-byte class as gBgLayers
 * (ConstructTilemap, freed with DestructTilemap /
 * ReleaseTilemapCells), width at 0x0A and height at 0x0C in tiles. */
typedef BgLayer CompanyTilemap;

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* The speech window the notices open in is a MenuMask (wwdiy/menu_ui.h,
 * ConstructMask): `id` is set when a notice's window closes
 * (FinishCompanyNotice): 4 for notice 4 (the Super MakerMatic 21 opens; the
 * brand keyboard follows), else 0. OnNoticeClosed, its `done`,
 * tests it. */

/* ---- The scene ----------------------------------------------------------- */

/* The widget lists, one per group of sprites (BuildCompanyWidgetTree
 * attaches sprites[i] to lists[i] with the layout records named). */
enum CompanyGroup {
    COMPANY_GROUP_LOBBY = 0,       /* lobbySprites, layout 021ede98 */
    COMPANY_GROUP_ZOOM = 1,        /* zoomSprites, layout 021ea7fc (zoomList) */
    COMPANY_GROUP_JOBS = 2,        /* jobSprites, 021ed758 */
    COMPANY_GROUP_JOB_LIST = 3,    /* jobListSprites, 021ef298 */
    COMPANY_GROUP_JOB_DETAIL = 4,  /* jobDetailSprites, 021ea87c */
    COMPANY_GROUP_CLASS = 5,       /* classSprites, 021eedd8 */
    COMPANY_GROUP_LESSONS = 6,     /* lessonSprites, 021ee9d8 */
    COMPANY_GROUP_LIST = 7,        /* listSprites, 021ee618 */
    COMPANY_GROUP_8 = 8,           /* sprites19BC0, 021edad8 */
    COMPANY_GROUP_STEPS = 9,       /* stepSprites, 021ee118 */
    COMPANY_GROUP_DOJO = 10,       /* dojoSprites, 021efb18 */
    COMPANY_GROUP_PROBLEM = 11,    /* problemSprites, 021edc98 */
    COMPANY_GROUP_12 = 12,         /* sprites22A10, 021ed658 */
    COMPANY_GROUP_HINT = 13        /* hintSprites, 021ed918 */
};

/* Indexes in lobbySprites. */
#define COMPANY_LOBBY_CURSOR 8     /* moved to the selected door */
#define COMPANY_LOBBY_EXTRA 9      /* shown with the cursor when save progressFlags[7] is set */
/* Indexes in jobDetailSprites. */
#define COMPANY_JOB_NUMBER 0       /* the job number (SetMenuRecordButtonState) */
#define COMPANY_JOB_NAME 2         /* the job name label */
#define COMPANY_JOB_MARK 3         /* animation 1 or 0 from ShowJobDetails_data_021ea6cc */
/* CompanyScene.jobListSprites, by row i (0-5: the four rows shown and the
 * one above and below them; DrawJobListRows). */
#define COMPANY_JOB_LIST_NUMBER 0      /* [i * 2] the job's number, two digits */
#define COMPANY_JOB_LIST_PICTURE 12    /* [12 + i] animation = job, + 16 for a locked one */
#define COMPANY_JOB_LIST_ROW 17        /* [17 + i], i 1-4: the rows to touch */
#define COMPANY_JOB_LIST_NAME 22       /* [22 + i] the name label */
#define COMPANY_JOB_LIST_MARK 28       /* [28 + i] animation 0 new, 1 complete */
/* Indexes in classSprites, each the first of three, one per
 * CompanyLessonKind (SetUpClassRoomKinds, AnimateClassKindButtons). */
#define COMPANY_CLASS_KIND 4       /* 4-6 where the kinds are; the cursor moves there */
#define COMPANY_CLASS_BUTTON 10    /* 10-12 animation 1 on the selected kind */
#define COMPANY_CLASS_CURSOR 13
#define COMPANY_CLASS_NEW 14       /* 14-16 shown while the kind has a step to do, probably */
/* Indexes in lessonSprites, each the first of three, one per game lesson
 * (SetUpLessonRoom, AnimateLessonButtons). */
#define COMPANY_LESSON_TITLE 3     /* the selected lesson's title label */
#define COMPANY_LESSON_BUTTON 4    /* 4-6 animated when selected; animation -1 while locked */
#define COMPANY_LESSON_SHOWN 6     /* [6 + lesson] for lessons 1 and 2 ([7], [8]): hidden while locked */
#define COMPANY_LESSON_SPOT 10     /* 10-12 where the cursor goes; hidden while locked */
#define COMPANY_LESSON_CURSOR 13   /* on the first lesson with steps left */
/* dojoSprites: [i] the technique buttons, [33 + i] their marks
 * (UpdateTechniqueButtons); [68] and [69] the technique number. */
#define COMPANY_DOJO_MARK 33
#define COMPANY_DOJO_NUMBER 68
/* problemSprites: [0] and [1] the technique number, [2] the object
 * picture, [3] the object name label (ShowTechniqueProblem). */
#define COMPANY_PROBLEM_NUMBER 0
#define COMPANY_PROBLEM_OBJECT 2
#define COMPANY_PROBLEM_OBJECT_NAME 3
/* stepSprites: [1]-[4] the step numbers of the four rows, [6]-[9] the rows. */
#define COMPANY_STEP_NUMBER 1
#define COMPANY_STEP_ROW 6
#define COMPANY_STEP_ROWS 4
/* hintSprites. */
#define COMPANY_HINT_NUMBER 1      /* the technique number */
#define COMPANY_HINT_PREVIOUS 4    /* enabled unless on the first page */
#define COMPANY_HINT_NEXT 5        /* enabled unless on the last page */
#define COMPANY_HINT_DONE 6        /* enabled on the last page */

typedef struct CompanyScene {
    SceneBase base;                /* 0x00000 */
    /* 0x024C8 message texts, filled by LoadCompanyMessages. */
    const char *lessonTitles[COMPANY_GAME_LESSONS];       /* 0x024C8 messages 0x18B, 0x18D, 0x18F ("Ladybug") */
    const char *lessonDescriptions[COMPANY_GAME_LESSONS]; /* 0x024D4 messages 0x18A, 0x18C, 0x18E */
    const char *lesson0Steps[COMPANY_LESSON_0_STEPS];     /* 0x024E0 messages 0x172-0x177 */
    const char *lesson1Steps[COMPANY_LESSON_1_STEPS];     /* 0x024F8 messages 0x178-0x17F */
    const char *lesson2Steps[COMPANY_LESSON_2_STEPS];     /* 0x02518 messages 0x180-0x187 */
    /* 0x02538 and 0x02578: LoadCompanyMessages writes 30 entries into
     * each (messages 0x21-0x3E and 0x01-0x1E); the later tables overwrite
     * entries 16-29, so only the first 16 (COMPANY_JOBS) survive. */
    const char *jobNames[COMPANY_JOBS];                   /* 0x02538 "WarioQuest", ... */
    const char *jobDescriptions[COMPANY_JOBS];            /* 0x02578 */
    const char *techniqueNames[COMPANY_TECHNIQUES];       /* 0x025B8 messages 0x107-0x126 */
    const char *techniqueGoals[COMPANY_TECHNIQUES];       /* 0x02638 messages 0xE7-0x106 */
    const char *techniqueProblems[COMPANY_TECHNIQUES];    /* 0x026B8 messages 0x5F-0x7E */
    const char *techniqueObjects[COMPANY_TECHNIQUES];     /* 0x02738 messages 0x3F-0x5E */
    /* 0x027B8 hint pages, messages 0x7F-0xE1 split by data_ov004_021ea6dc. */
    const char *techniqueHints[COMPANY_TECHNIQUES][COMPANY_HINT_PAGES];
    const char *gameNames[COMPANY_TECHNIQUES];            /* 0x02A38 "Game 01"-"Game 32" */
    const char *objectNames[COMPANY_TECHNIQUES];          /* 0x02AB8 "Object 01"-"Object 32" */
    /* 0x02B38 steps cleared in the three game lessons (GetLessonProgress
     * kind 0), read at construction. */
    unsigned char lessonProgress[COMPANY_GAME_LESSONS];
    unsigned char stepsCleared;    /* 0x02B3B the sum of lessonProgress */
    unsigned char recordProgress;  /* 0x02B3C record lesson (kind 1) */
    unsigned char comicProgress;   /* 0x02B3D comic lesson (kind 2) */
    unsigned char listCount;       /* 0x02B3E rows in the scrolling list (SetUpMenuScrollBarSegments) */
    unsigned char listLastTop;     /* 0x02B3F the largest top row, probably listCount - 4 (four rows shown) */
    short stepRowsLeft;            /* 0x02B40 last step - first row shown (DrawMenuRecordListRows) */
    /* 0x02B42 the frame of the top screen's board animation
     * (UpdateDojoBoard): 0 none; counts up to 20, and from -18
     * when Start is pressed (the board closes and opens again). Odd frames
     * load tilemaps2E58[0]-[8] into sub BG1, frame 19 the room's own. */
    signed char pageFrame;
    unsigned char pad2B43;
    /* 0x02B44 the scene time Start was pressed in the problem room
     * (PressProblemStart; 0 before, and the problem room's buttons
     * do nothing meanwhile) or the result room was entered. */
    int pageStartTime;
    unsigned char showNotice;      /* 0x02B48 the lobby checks for a notice when set */
    /* 0x02B49 1 while the list's scroll handle (listSprites[1]) is held
     * (GrabListHandle), 0 once released. */
    unsigned char dragging;
    /* 0x02B4A set by the steps room's back button (PressStepsBack):
     * the lessons room then keeps its selection instead of restoring it
     * (EnterCompanyRoom clears it). 0 at construction. */
    unsigned char unknown2B4A;
    /* 0x02B4B set once the result room's timer has reached 255 frames;
     * the timer then reads 1 (UpdateResultRoom). */
    unsigned char resultTimerDone;
    /* 0x02B4C which edge row the steps list redrew last while dragged
     * (UpdateListHandle): 1 the row above, 2 the row below;
     * DrawStepRows sets 3 (all rows drawn). */
    int unknown2B4C;
    int notice;                    /* 0x02B50 the notice to show (CheckMenuStorageNotifications); 0 none */
    int scrollState;               /* 0x02B54 0-3 (ConfirmEntriesState, AdvanceMenuListScroll) */
    short dragTouchY;              /* 0x02B58 touch y when the handle was grabbed (GetMenuSlotValue) */
    short dragHandleY;             /* 0x02B5A the handle's screenY then */
    /* 0x02B5C the scroll bar's travel in pixels: the handle's y runs from
     * 50 to 50 + barTravel (UpdateListHandle). */
    short barTravel;
    short unknown2B5E;             /* 0x02B5E 0 when a list room opens */
    /* 0x02B60 per-frame steps of the zoom (StartLobbyZoom):
     * gScreens[0] words 41 and 42 move by zoomStepX/Y, words 37 and 40
     * (the scale) by zoomStepScale. */
    int zoomStepX;
    int zoomStepY;
    int zoomStepScale;
    /* 0x02B6C rows the next FinishListScroll moves by (the drag sets
     * it from the distance moved; 1 otherwise). */
    unsigned short scrollSteps;
    /* 0x02B6E further rows to scroll: +3 or -3 for a page (a tap on the
     * bar), counted down one row per scroll. */
    short scrollPending;
    /* 0x02B70 set when the room starts (jobs, lessons): the next
     * UpdateDetailsPanel slides the details panel (widgets[1]) in
     * and draws it, then clears it. */
    unsigned char detailPending;
    unsigned char hintPage;        /* 0x02B71 the explanation page shown (room 9) */
    /* 0x02B72 the animation of the list's scroll bar sprites
     * (listSprites[1]-[10]): set on them when grabbed and released. */
    unsigned char barAnimation;
    unsigned char pad2B73;
    int jobStates[COMPANY_JOBS];   /* 0x02B74 COMPANY_ENTRY_* (ReadMenuSlotStates) */
    int techniqueStates[COMPANY_TECHNIQUES]; /* 0x02BB4 0-3 (UpdateMenuEntryButtons) */
    int zoomDirection;             /* 0x02C34 0 none, 1 zoom in, 2 zoom out */
    /* 0x02C38 set by ChooseCompanyStartRoom (1, 3, 4, 5) and read
     * by CheckCompanyNotice (2 shows notice 5). */
    int startState;
    short zoomFrames;              /* 0x02C3C frames of zoom left */
    unsigned char pad2C3E[2];
    /* 0x02C40 the sprite files of Menu/Company/CompanyO0
     * (LoadCompanySpriteFiles); the widget groups use them. */
    SceneSpriteSet spriteFiles;
    /* 0x02C50 the rooms' tilemaps, by the room that loads them. */
    CompanyTilemap lobbyTilemaps[5];   /* 0x02C50 [1]/[2] entrance 0/1, [3]/[4] the doors */
    CompanyTilemap jobTilemaps[4];     /* 0x02CB4 */
    CompanyTilemap classTilemaps[2];   /* 0x02D04 */
    CompanyTilemap lessonTilemaps[5];  /* 0x02D2C [2]-[4] by lessons open */
    CompanyTilemap stepTilemaps[4];    /* 0x02D90 [2] one list row (two halves) */
    CompanyTilemap dojoTilemaps[2];    /* 0x02DE0 */
    CompanyTilemap problemTilemaps[4]; /* 0x02E08 */
    CompanyTilemap tilemaps2E58[11];   /* 0x02E58 */
    CompanyTilemap hintTilemaps[2];    /* 0x02F34 */
    CompanyTilemap resultTilemaps[14]; /* 0x02F5C */
    /* 0x03074 [0] loaded by room 9; [1]-[3] the hint page frames (first,
     * middle, last; DrawHintPage). */
    CompanyTilemap tilemaps3074[4];
    /* 0x030C4 Menu/Misc/MBaseWindow1.NSCR and MBaseWindow2.NSCR, window
     * frames; the second is passed to the prompt set-up. */
    CompanyTilemap windowTilemap1;
    CompanyTilemap windowTilemap2;     /* 0x030D8 */
    /* 0x030EC the jobs' thumbnails, 96 x 64 pixels each in a grid two wide
     * (CompanyBBeitTImg), and the surface one is copied into. */
    CanvasSurface jobThumbnails;
    CanvasSurface jobThumbnail;        /* 0x03114 */
    /* 0x0313C three palette resources (ConstructPalette,
     * FreePalette): CompanyBDojoTRoll.NCLR and CompanyBDojoBRoll.NCLR
     * (LoadCompanyTilemaps; SetTechniqueGroupColors copies from them),
     * and one room 9 loads per technique (LoadCompanyRoomGraphics_data_021ed358). */
    unsigned char palettes[3][0xC];
    CompanyLabels labels;              /* 0x03160 */
    unsigned char promptSprite[0x3BB8 - 0x3A28]; /* 0x03A28 ConstructSavingWindow */
    MenuMask speechWindow;             /* 0x03BB8 the notices */
    Keyboard keyboard;                 /* 0x03FA8 ConstructSceneMenuControls */
    /* 0x0F5F4 the brand typed on the keyboard (GetKeyboardResult in
     * the keyboard's onConfirm); its COMPANY_BRAND_SIZE bytes are copied to
     * the save's brand (gSaveBrand). */
    unsigned char brand[COMPANY_BRAND_SIZE];
    unsigned char padF607;
    SceneList lists[14];               /* 0x0F608 enum CompanyGroup; [1] has its own class (021df3fc) */
    CompanySprite lobbySprites[10];    /* 0x101D8 */
    CompanySwingSprite zoomSprites[2]; /* 0x11038 */
    CompanySprite jobSprites[7];       /* 0x11330 */
    CompanySprite jobListSprites[34];  /* 0x11D40 */
    CompanySprite jobDetailSprites[4]; /* 0x14E20 */
    CompanySprite classSprites[19];    /* 0x153E0 */
    CompanySprite lessonSprites[16];   /* 0x16F30 */
    CompanySprite listSprites[15];     /* 0x18630 the scrolling list (rooms 1 and 4) */
    CompanySprite sprites19BC0[7];     /* 0x19BC0 */
    CompanySprite stepSprites[10];     /* 0x1A5D0 */
    CompanySprite dojoSprites[74];     /* 0x1B430 [i] and [33 + i] per technique */
    CompanySprite problemSprites[8];   /* 0x21E90 */
    CompanySprite sprites22A10[4];     /* 0x22A10 */
    CompanySprite hintSprites[7];      /* 0x22FD0 */
    /* 0x239E0 the screen fade: StartDisplayFade(&fade, SCENE_FADE_OUT,
     * frames, 1, 1) starts it and `done` (a copy of a gCompanyCallbacks
     * entry) runs at its end; the room to show next is set beside it. */
    union {
        SceneFade fade;
        struct {
            unsigned char fadeHead[0xBC];
            /* 0x23A9C the room SwitchCompanyRoom shows when the fade
             * ends (it reads the byte at +0xBC of the fade it is called
             * with): enum CompanyRoom. */
            unsigned char nextRoom;
            unsigned char fadeTail[0xDC - 0xBD];
        };
    };
    /* 0x23ABC five widgets; [0] the list scroll position, [1] another
     * position the sprites follow; reset per room (ResetMenuModeWidgets). */
    MenuWidget widgets[5];
    /* 0x23EA4 a second base class with its own vtable (021ed53c), built
     * first (ConstructTask). */
    void *resourceVtable;
} CompanyScene;
COMPANY_FIELD(CompanyScene, lessonTitles, 0x024C8);
COMPANY_FIELD(CompanyScene, lessonDescriptions, 0x024D4);
COMPANY_FIELD(CompanyScene, lesson0Steps, 0x024E0);
COMPANY_FIELD(CompanyScene, lesson1Steps, 0x024F8);
COMPANY_FIELD(CompanyScene, lesson2Steps, 0x02518);
COMPANY_FIELD(CompanyScene, jobNames, 0x02538);
COMPANY_FIELD(CompanyScene, jobDescriptions, 0x02578);
COMPANY_FIELD(CompanyScene, techniqueNames, 0x025B8);
COMPANY_FIELD(CompanyScene, techniqueGoals, 0x02638);
COMPANY_FIELD(CompanyScene, techniqueProblems, 0x026B8);
COMPANY_FIELD(CompanyScene, techniqueObjects, 0x02738);
COMPANY_FIELD(CompanyScene, techniqueHints, 0x027B8);
COMPANY_FIELD(CompanyScene, gameNames, 0x02A38);
COMPANY_FIELD(CompanyScene, objectNames, 0x02AB8);
COMPANY_FIELD(CompanyScene, lessonProgress, 0x02B38);
COMPANY_FIELD(CompanyScene, stepsCleared, 0x02B3B);
COMPANY_FIELD(CompanyScene, comicProgress, 0x02B3D);
COMPANY_FIELD(CompanyScene, listLastTop, 0x02B3F);
COMPANY_FIELD(CompanyScene, stepRowsLeft, 0x02B40);
COMPANY_FIELD(CompanyScene, pageFrame, 0x02B42);
COMPANY_FIELD(CompanyScene, pageStartTime, 0x02B44);
COMPANY_FIELD(CompanyScene, showNotice, 0x02B48);
COMPANY_FIELD(CompanyScene, dragging, 0x02B49);
COMPANY_FIELD(CompanyScene, dragTouchY, 0x02B58);
COMPANY_FIELD(CompanyScene, dragHandleY, 0x02B5A);
COMPANY_FIELD(CompanyScene, barTravel, 0x02B5C);
COMPANY_FIELD(CompanyScene, unknown2B4A, 0x02B4A);
COMPANY_FIELD(CompanyScene, unknown2B4C, 0x02B4C);
COMPANY_FIELD(CompanyScene, notice, 0x02B50);
COMPANY_FIELD(CompanyScene, scrollState, 0x02B54);
COMPANY_FIELD(CompanyScene, zoomStepX, 0x02B60);
COMPANY_FIELD(CompanyScene, zoomStepScale, 0x02B68);
COMPANY_FIELD(CompanyScene, scrollSteps, 0x02B6C);
COMPANY_FIELD(CompanyScene, scrollPending, 0x02B6E);
COMPANY_FIELD(CompanyScene, resultTimerDone, 0x02B4B);
COMPANY_FIELD(CompanyScene, detailPending, 0x02B70);
COMPANY_FIELD(CompanyScene, hintPage, 0x02B71);
COMPANY_FIELD(CompanyScene, barAnimation, 0x02B72);
COMPANY_FIELD(CompanyScene, jobStates, 0x02B74);
COMPANY_FIELD(CompanyScene, techniqueStates, 0x02BB4);
COMPANY_FIELD(CompanyScene, zoomDirection, 0x02C34);
COMPANY_FIELD(CompanyScene, startState, 0x02C38);
COMPANY_FIELD(CompanyScene, zoomFrames, 0x02C3C);
COMPANY_FIELD(CompanyScene, spriteFiles, 0x02C40);
COMPANY_FIELD(CompanyScene, spriteFiles.cells, 0x02C48);
COMPANY_FIELD(CompanyScene, lobbyTilemaps, 0x02C50);
COMPANY_FIELD(CompanyScene, jobTilemaps, 0x02CB4);
COMPANY_FIELD(CompanyScene, classTilemaps, 0x02D04);
COMPANY_FIELD(CompanyScene, lessonTilemaps, 0x02D2C);
COMPANY_FIELD(CompanyScene, stepTilemaps, 0x02D90);
COMPANY_FIELD(CompanyScene, dojoTilemaps, 0x02DE0);
COMPANY_FIELD(CompanyScene, problemTilemaps, 0x02E08);
COMPANY_FIELD(CompanyScene, tilemaps2E58, 0x02E58);
COMPANY_FIELD(CompanyScene, hintTilemaps, 0x02F34);
COMPANY_FIELD(CompanyScene, resultTilemaps, 0x02F5C);
COMPANY_FIELD(CompanyScene, tilemaps3074, 0x03074);
COMPANY_FIELD(CompanyScene, windowTilemap1, 0x030C4);
COMPANY_FIELD(CompanyScene, windowTilemap2, 0x030D8);
COMPANY_FIELD(CompanyScene, jobThumbnails, 0x030EC);
COMPANY_FIELD(CompanyScene, jobThumbnail, 0x03114);
COMPANY_FIELD(CompanyScene, palettes, 0x0313C);
COMPANY_FIELD(CompanyScene, labels, 0x03160);
COMPANY_FIELD(CompanyScene, promptSprite, 0x03A28);
COMPANY_FIELD(CompanyScene, speechWindow, 0x03BB8);
COMPANY_FIELD(CompanyScene, keyboard, 0x03FA8);
COMPANY_FIELD(CompanyScene, lists, 0x0F608);
COMPANY_FIELD(CompanyScene, lobbySprites, 0x101D8);
COMPANY_FIELD(CompanyScene, zoomSprites, 0x11038);
COMPANY_FIELD(CompanyScene, jobSprites, 0x11330);
COMPANY_FIELD(CompanyScene, jobListSprites, 0x11D40);
COMPANY_FIELD(CompanyScene, jobDetailSprites, 0x14E20);
COMPANY_FIELD(CompanyScene, classSprites, 0x153E0);
COMPANY_FIELD(CompanyScene, lessonSprites, 0x16F30);
COMPANY_FIELD(CompanyScene, listSprites, 0x18630);
COMPANY_FIELD(CompanyScene, sprites19BC0, 0x19BC0);
COMPANY_FIELD(CompanyScene, stepSprites, 0x1A5D0);
COMPANY_FIELD(CompanyScene, dojoSprites, 0x1B430);
COMPANY_FIELD(CompanyScene, problemSprites, 0x21E90);
COMPANY_FIELD(CompanyScene, sprites22A10, 0x22A10);
COMPANY_FIELD(CompanyScene, hintSprites, 0x22FD0);
COMPANY_FIELD(CompanyScene, brand, 0x0F5F4);
COMPANY_FIELD(CompanyScene, fade, 0x239E0);
COMPANY_FIELD(CompanyScene, fade.done, 0x23A94);
COMPANY_FIELD(CompanyScene, nextRoom, 0x23A9C);
COMPANY_FIELD(CompanyScene, fade.engines, 0x23AA8);
COMPANY_FIELD(CompanyScene, widgets, 0x23ABC);
COMPANY_FIELD(CompanyScene, resourceVtable, 0x23EA4);

/* Globals of the company screen (main bss); names are proposals. */
#define gCompanyDoor target_021a2b5c       /* data_021a2b5c, enum CompanyDoor */
#define gCompanyRoom target_021a2b5d       /* data_021a2b5d, enum CompanyRoom */
#define gCompanyLesson target_021a2b71     /* data_021a2b71, the game lesson (0-2) */
#define gCompanyLessonKind target_021a2b73 /* data_021a2b73, enum CompanyLessonKind */
#define gCompanyEntry target_021a2b76      /* data_021a2b76, the job or technique chosen */
/* data_021a2b72, enum CompanyEntryMode: how the company opens
 * (StartCompanyScene); cleared when the scene ends (LeaveCompanyScene). The
 * microgame editor sets 1 or 2 when it goes back to the company. */
#define gCompanyEntryMode target_021a2b72
enum CompanyEntryMode {
    COMPANY_ENTRY_MENU = 0,        /* in the lobby */
    COMPANY_ENTRY_PROBLEM = 1,     /* in COMPANY_ROOM_PROBLEM, with its leave button */
    COMPANY_ENTRY_HINT = 2         /* in COMPANY_ROOM_HINT */
};
/* What was open and complete when the player came in from the menu. */
#define gGamesMakerOpen target_021a2b6d    /* data_021a2b6d, SaveRecord.gameMakerOpen */
#define gRecordsMakerOpen target_021a2b64  /* data_021a2b64, recordMakerOpen */
#define gComicsMakerOpen target_021a2b6f   /* data_021a2b6f, comicMakerOpen */
#define gDojoOpen target_021a2b6c          /* data_021a2b6c, progressFlags[7] */
#define gCompanyJobGroups target_021a2b61  /* data_021a2b61, CountCompletedJobGroups */
#define gCompanyTechniqueGroups target_021a2b69 /* data_021a2b69, CountCompletedTechniqueGroups */
/* The two lists remember their selection and top row across visits
 * (SetCompanyListSelection and _2B7E_2B7C write them,
 * GetCompanyListSelection and _021ea4b8 read them back). The step
 * list keeps all three game lessons in one numbering: steps from
 * COMPANY_STEP_BASE_* (0, 6, 14), top rows from COMPANY_TOP_BASE_* (0, 3,
 * 8), since lesson 0 has three possible top rows and lesson 1 five. */
#define gCompanyJob target_020c0b5a        /* data_020c0b5a, the selected job */
#define gCompanyJobTop target_021a2b7e     /* data_021a2b7e, the job list's top row */
#define gCompanyStep target_021a2b7a       /* data_021a2b7a, the selected step */
#define gCompanyStepTop target_021a2b7c    /* data_021a2b7c, the step list's top row */
#define COMPANY_STEP_BASE_1 6
#define COMPANY_STEP_BASE_2 14
#define COMPANY_TOP_BASE_1 3
#define COMPANY_TOP_BASE_2 8
/* data_021a2b62: the result of the last technique tried, probably: 1
 * passed (the result room shows CompanyBDojoBResult0, plays
 * COMPANY_SEQ_PASSED and goes on to the explanation pages; otherwise
 * Result1, COMPANY_SEQ_FAILED and "Try again?"). ResetMenuModeWidgets
 * marks the technique complete for 1; 2 makes the scene start in the dojo
 * instead of the result room (ChooseCompanyStartRoom). */
#define gCompanyDojoResult target_021a2b62
#define COMPANY_DOJO_PASSED 1
/* SaveRecord.brand (gSaveManager + 0x28): the brand. */
#define gSaveBrand target_021a2d4c
/* SaveManagerHigh.unknown28b54 (gSaveManager + 0x28B54): the room setup
 * of the problem room stores gCompanyEntry here, and the technique's
 * games are loaded by it: group 9 into the editor (EditTechniqueExample),
 * group 8 by microgame play mode 8 (PlayTechniqueGame). */
#define COMPANY_SAVE_GROUP_TECHNIQUE_PLAY 8
#define COMPANY_SAVE_GROUP_TECHNIQUE_EDIT 9
/* Save group of the jobs (StartCreationLoad). */
#define COMPANY_SAVE_GROUP_JOBS 6

/* Scene modes requested from here (RequestSceneMode). */
#define COMPANY_SCENE_MICROGAME_EDITOR 13  /* ov019 */
#define COMPANY_SCENE_JOB_EDITOR 15        /* ov015 */
#define COMPANY_SCENE_PLAY 19              /* ov020, microgame play */
/* gEditLock values set before them (the kind of session, probably). */
#define COMPANY_EDIT_TECHNIQUE_EXAMPLE 1   /* CommitMenuRecordSelection */
#define COMPANY_EDIT_JOB 2                 /* ExitSceneToMode15 */
#define COMPANY_EDIT_LESSON 4              /* technique play and edit */
/* gPlayMode for a technique's game (ov020 mode 8 loads the creation of
 * group 8 at SaveManagerHigh.unknown28b54). */
#define COMPANY_PLAY_MODE_TECHNIQUE 8

/* ---- Callbacks ------------------------------------------------------------
 * gCompanyCallbacks (data_ov004_021eb480, 162 entries, filled by
 * __sinit_ov004_021ea97c): scene member functions. A fade's `done`, a
 * prompt button or the keyboard gets a copy with the adjustment lowered by
 * SCENE_CALLBACK_ADJUST; the layout tables take entries as the sprites'
 * press handlers. Many entries hold the same function: the 16 copies of
 * SwitchCompanyRoom (it switches to fade.nextRoom) are probably each
 * used by one caller. The entries the sources store, by what they do: */
enum CompanyCallback {
    COMPANY_CALLBACK_RESULT_TO_DOJO = 4,        /* SwitchMenuDisplayMode: "Try again?" no */
    COMPANY_CALLBACK_SHOW_RESULT = 7,           /* LoadMenuTransitionScreen */
    COMPANY_CALLBACK_EDIT_EXAMPLE = 8,          /* CommitMenuRecordSelection */
    COMPANY_CALLBACK_RESULT_TO_PROBLEM = 10,    /* SwitchMenuDisplayMode: "Try again?" yes */
    COMPANY_CALLBACK_LESSONS_TO_STEPS = 13,     /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_RESULT_FRAME_1 = 17,       /* ShowFadeTilemapControl_Fade159 */
    COMPANY_CALLBACK_START_COMIC_LESSON = 18,   /* SelectSceneLevelScript */
    COMPANY_CALLBACK_DOJO_TO_EXPLANATION = 23,  /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_STEPS_TO_LESSONS = 25,     /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_RESULT_FRAME_2 = 26,       /* ShowFadeTilemapControl_Fade15A */
    COMPANY_CALLBACK_BRAND_DONE = 28,           /* SetUpMenuTransitionDisplay */
    COMPANY_CALLBACK_CLASS_TO_LOBBY = 41,       /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_LESSONS_TO_CLASS = 42,     /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_DOJO_TO_LOBBY = 44,        /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_EXAMPLE_LEAVE = 53,        /* ExitMenuSceneAndUpdateState */
    COMPANY_CALLBACK_JOBS_TO_LOBBY = 57,        /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_LOBBY_LEAVE = 58,          /* ExitMenuSceneAndUpdateState */
    COMPANY_CALLBACK_CLASS_TO_LESSONS = 60,     /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_ERASE_JOB = 61,            /* ClearSelectedMenuSlot */
    COMPANY_CALLBACK_PROBLEM_LEAVE = 64,        /* ExitMenuSceneAndUpdateState */
    COMPANY_CALLBACK_START_JOB = 66,            /* ExitSceneToMode15 */
    COMPANY_CALLBACK_START_STEP = 68,           /* SelectSceneLevelScript */
    COMPANY_CALLBACK_OPEN_BRAND_KEYBOARD = 79,  /* InitializeSceneNameEditor_021e8b80 */
    COMPANY_CALLBACK_EXPLANATION_TO_DOJO = 81,  /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_ENTER_DOOR = 94,           /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_RETRY_NO = 95,             /* SetSceneState5AndResetSound */
    COMPANY_CALLBACK_SAVED_START_JOB = 99,      /* StartFadeAndSetCursor_330 */
    COMPANY_CALLBACK_START_SAVED_JOB = 102,     /* ExitSceneToMode15 */
    COMPANY_CALLBACK_SHOW_PAGE_PICTURE = 103,   /* RefreshMenuSelectionAndFade */
    COMPANY_CALLBACK_SAVED_SWITCH_ROOM = 114,   /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_BRAND_MESSAGE = 121,       /* ResetMenuStorageMessage */
    COMPANY_CALLBACK_DOJO_TO_PROBLEM = 125,     /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_START_RECORD_LESSON = 127, /* SelectSceneLevelScript */
    COMPANY_CALLBACK_PROBLEM_TO_DOJO = 128,     /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_PLAY_TECHNIQUE = 129,      /* ResetSceneModeSettings */
    COMPANY_CALLBACK_RETRY_YES = 130,           /* SetSceneState6AndResetSound */
    COMPANY_CALLBACK_RESULT_TO_EXPLANATION = 134, /* SwitchMenuDisplayMode */
    COMPANY_CALLBACK_OPEN_TECHNIQUE = 149,      /* StartNewRecordScene */
    COMPANY_CALLBACK_BRAND_TYPED = 157,         /* WriteEditedTextAndShowControl_Ov004 */
    COMPANY_CALLBACKS = 162
};
#define gCompanyCallbacks target_021eb480  /* data_ov004_021eb480 */

#endif
