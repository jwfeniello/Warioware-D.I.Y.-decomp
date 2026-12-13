/* The D.I.Y. Studio's message board (ov009, scene mode 30): the studio's
 * third option (STUDIO_OPTION_MESSAGE_BOARD in wwdiy/diy_studio.h). C++
 * class CBrowser (RTTI name at 021e1d08); graphics in Menu/Browser (the
 * Browser B* files on the main screen, which is the touch screen, the T*
 * files on the sub screen); texts in bank 0x21, MesgBrowser.bmg; music
 * 0x13A on base.sounds[1]. The medal list calls it the "D.I.Y. Forum".
 *
 * The bottom screen lists the threads, one 19-pixel row each, with a
 * scroll bar and up and down arrows; touching a row shows that thread's
 * title and up to four posts on the top screen. Which threads are there,
 * and in what order, comes from the save (gBoardThreadOrder and
 * gBoardThreadStates below); CollectUnlockedItems runs when the screen
 * starts (InitSceneAndStart), probably adding the threads of the day.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MESSAGE_BOARD_FIELD checks each named field's
 * offset when a source includes this header. To add a field: split the pad
 * that covers its offset and add a check. C and C++ compatible, plain C
 * types only; it includes wwdiy/menu_ui.h (and wwdiy/scene.h through it). */
#ifndef WWDIY_MESSAGE_BOARD_H
#define WWDIY_MESSAGE_BOARD_H
#include "wwdiy/menu_ui.h"

#define MESSAGE_BOARD_CAT2(a, b) a##b
#define MESSAGE_BOARD_CAT(a, b) MESSAGE_BOARD_CAT2(a, b)
#define MESSAGE_BOARD_FIELD(type, field, offset) \
    typedef char MESSAGE_BOARD_CAT(message_board_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MESSAGE_BOARD_CHECK(condition) \
    typedef char MESSAGE_BOARD_CAT(message_board_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Threads and messages ------------------------------------------------
 * Thread t has a title, BOARD_MESSAGE_TITLE + t, and up to four posts,
 * each a text (BOARD_MESSAGE_POST) and an author name (BOARD_MESSAGE_AUTHOR);
 * an empty text ends the thread. Each text starts with a tag
 * [[2:xxxxNN]] that DrawOrientedTaggedText hands back in the second word
 * of its tag state: the title's NN is the thread's icon (0-6), the
 * author's the author's picture (0-19), the post's its number of lines. */
#define BOARD_THREADS 128
#define BOARD_POSTS 4
#define BOARD_MESSAGE_BANK 0x21
#define BOARD_MESSAGE_POST(thread, post) (0x210000 + (thread) * BOARD_POSTS + (post))
#define BOARD_MESSAGE_AUTHOR(thread, post) (0x210200 + (thread) * BOARD_POSTS + (post))
#define BOARD_MESSAGE_TITLE 0x210400   /* + thread */
#define BOARD_ICONS 7                  /* title tag values 0-6 */
#define BOARD_AUTHOR_PICTURES 20       /* author tag values 0-19 */

/* The save data (SaveRecord, wwdiy/save.h). The code reads both arrays
 * through symbols of their own, besides gSaveManager + offset:
 *   gBoardThreadOrder  record.threadOrder (0x2B31): the thread ids, in
 *                      the order of the list
 *   gBoardThreadStates record.threadStates (0x2BB1): per thread id,
 *                      enum BoardThreadState
 * The list shows the threads whose state is not BOARD_THREAD_NONE; their
 * number is MessageBoard.threadCount. */
#define gBoardThreadOrder target_021a5855
#define gBoardThreadStates target_021a58d5
#define BOARD_SAVE_THREAD_ORDER 0x2B31     /* offset in gSaveManager */
#define BOARD_SAVE_THREAD_STATES 0x2BB1
enum BoardThreadState {
    BOARD_THREAD_NONE = 0,         /* not on the board */
    BOARD_THREAD_UNREAD = 1,       /* opening it sets BOARD_THREAD_READ and marks the save dirty */
    BOARD_THREAD_READ = 2
};

/* Bytes of the global at data_0219f010 (layout unknown; see
 * HOME_SYSTEM_BUSY in wwdiy/record_home.h). The screen sets them on start
 * and clears them when it leaves. */
#define BOARD_SYSTEM_BUSY 0xD3         /* byte: 1 while the screen is open */
#define BOARD_SYSTEM_D8 0xD8           /* int: 30 while the screen is open; meaning unknown */
#define BOARD_SYSTEM_D8_VALUE 30

/* ---- Sizes --------------------------------------------------------------- */
#define BOARD_ROW_HEIGHT 19            /* pixels per thread row */
#define BOARD_PAGE_ROWS 7              /* rows visible at once; the list scrolls to (threadCount - 7) rows */
#define BOARD_ROW_SPRITES 20           /* sprites per row column, reused as the list scrolls */
/* The columns of MessageBoard.rowSprites[] (also named one by one):
 * column c of row sprite i is rowSprites[c + i]. */
enum BoardRowColumn {
    BOARD_ROW_TITLE = 0,
    BOARD_ROW_NUMBER = 20,
    BOARD_ROW_ICON = 40,
    BOARD_ROW_NEW = 60,
    BOARD_ROW_BUTTON = 80
};
#define BOARD_ROWS_DRAWN 16            /* row sprites RefreshMenuListEntrySprites fills; 16-19 stay hidden */
/* The row sprites are placed from row (scrollY / BOARD_ROW_GROUP_PIXELS) *
 * BOARD_ROW_GROUP, and the row list's y is -(scrollY % BOARD_ROW_GROUP_PIXELS). */
#define BOARD_ROW_GROUP 9
#define BOARD_ROW_GROUP_PIXELS (BOARD_ROW_GROUP * BOARD_ROW_HEIGHT)   /* 171 */
/* Main BG1 (BrowserBThread.NSCR, the row backgrounds) scrolls by
 * scrollY % BOARD_BG_REPEAT_PIXELS: eight rows. */
#define BOARD_BG_REPEAT_PIXELS (8 * BOARD_ROW_HEIGHT)                  /* 152 */
#define BOARD_PAGE_PIXELS (BOARD_PAGE_ROWS * BOARD_ROW_HEIGHT)         /* 133: one touch on the bar track */
#define BOARD_SCROLL_FRAMES 8          /* frames of a scroll; also the repeat delay while held */
#define BOARD_SELECT_SCROLL_SPEED 12   /* pixels a frame while the list scrolls to the first new thread */

/* The thread window on the top screen (sub BG0, BrowserTWindow.NSCR, and
 * the detail sprites) slides by MessageBoard.detailY: 0 shown,
 * BOARD_DETAIL_HIDDEN_Y out of view. */
#define BOARD_DETAIL_HIDDEN_Y 160
#define BOARD_DETAIL_FRAMES 8

/* ---- Sounds (played on base.sounds[0]) ------------------------------------ */
#define BOARD_SOUND_SCROLL 5
#define BOARD_SOUND_SELECT 14          /* a thread is opened */
#define BOARD_SOUND_GRAB 44            /* the scroll bar thumb is touched */
#define BOARD_SOUND_DRAG 46            /* while the thumb moves; stopped while it rests */
#define BOARD_SOUND_DROP 45            /* the thumb is let go */
/* PlaySoundEffectAlt arguments: probably fade-out frames for the sound
 * playing (the drag sound is stopped with 1 while the thumb rests, and with
 * 8 when it is let go). */
#define BOARD_SOUND_STOP_REST 1
#define BOARD_SOUND_STOP_DROP 8
#define BOARD_MUSIC 0x13A              /* on base.sounds[1] */

/* ---- Steps (MessageBoard.sequence, UpdateMenuListScrollAnimation) -------- */
enum BoardStep {
    /* The start screen (startList) is shown; one thread title is drawn a
     * frame, and after 0x78000 ticks (20.12) the next step starts. */
    BOARD_STEP_START = 0,
    /* The rest of the titles are drawn and startSprites[1] shrinks; after
     * 0x10000 ticks the start screen is hidden, the main screen shows BG0,
     * BG1 and OBJ, and the cursor goes to the first thread with a new mark. */
    BOARD_STEP_CLOSE_START = 1,
    /* The list scrolls to the selected row; once there (and after 0x18000
     * ticks) the thread opens and the controls are unlocked. */
    BOARD_STEP_SCROLL_TO_NEW = 2,
    BOARD_STEP_IDLE = 3,           /* the thread window slides in */
    /* A row was touched (HandleSceneTouchInput_ov009): the window slides out, the
     * new thread is drawn, and it slides in again (BOARD_STEP_IDLE). */
    BOARD_STEP_CHANGE_THREAD = 4
};
#define BOARD_START_TIME 0x78000
#define BOARD_CLOSE_START_TIME 0x10000
#define BOARD_OPEN_TIME 0x18000
#define BOARD_SLIDE_TIME 0x2000
/* The main screen layers after the start screen: BG0, BG1 and OBJ
 * (ScreenSettings.layers bits; BG2 holds the start screen). */
#define BOARD_LAYERS_LIST (SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_OBJ)

/* ---- Callbacks -----------------------------------------------------------
 * The scene's handler table data_ov009_021e1b80 (45 entries). Copies are
 * stored with the adjustment lowered by SCENE_CALLBACK_ADJUST; __sinit_ov009
 * puts the press handlers into the sprite layout records. */
#define gBoardHandlers target_021e1b80
enum BoardHandler {
    BOARD_HANDLER_DRAG_THUMB = 0,      /* BeginScrollBarDrag; also 37-44 (the thumb sprites) */
    BOARD_HANDLER_PAGE = 1,            /* PageScrollBarAtTouch (the bar track) */
    BOARD_HANDLER_PAGE_REPEAT = 2,     /* RepeatScrollBarPage: step while the track is held */
    BOARD_HANDLER_ROW = 3,             /* HandleSceneTouchInput_ov009; 3-17 and 30-34, one per row button */
    BOARD_HANDLER_BACK = 18,           /* StartFadeAndSetCursor_021dffdc: the back button */
    BOARD_HANDLER_LEAVE = 19,          /* ExitSceneAndCommitSave_021e0044, after the fade-out */
    BOARD_HANDLER_DRAG = 20,           /* UpdateScrollBarDrag: step while the thumb is held */
    BOARD_HANDLER_DROP = 21,           /* SelectEntryAndPlaySound: the thumb is let go */
    BOARD_HANDLER_PAGE_STOP = 22,      /* ClearSceneCallbackSlots; also 23 */
    BOARD_HANDLER_DOWN_REPEAT = 24,    /* ScrollListDownStep: step while the down arrow is held */
    BOARD_HANDLER_DOWN_RELEASE = 25,   /* ActivateControlResetMotionD; also 26 */
    BOARD_HANDLER_UP_REPEAT = 27,      /* ScrollListPageBackward: step while the up arrow is held */
    BOARD_HANDLER_UP_RELEASE = 28,     /* ActivateControlResetMotionC; also 29 */
    BOARD_HANDLER_DOWN = 35,           /* ScrollMenuListDown: the down arrow */
    BOARD_HANDLER_UP = 36,             /* ScrollMenuListUp: the up arrow */
    BOARD_HANDLERS = 45
};

/* The arrows and the bar track set MenuSprite.leave (wwdiy/menu_ui.h)
 * together with `release`. */

/* A step sequence (ClearFiveWords, AdvanceSequenceCounter), as
 * TitleSequence in wwdiy/title_screen.h: each frame the requested step,
 * if any, becomes the step with its frames and time reset; otherwise
 * frames counts up and time adds the frame time. */
typedef struct BoardSequence {
    int step;                      /* +0x00 enum BoardStep */
    int next;                      /* +0x04 the step to start, -1 none */
    int frames;                    /* +0x08 frames in the step */
    int time;                      /* +0x0C 20.12 ticks in the step */
    int previousTime;              /* +0x10 */
} BoardSequence;
MESSAGE_BOARD_CHECK(sizeof(BoardSequence) == 0x14);

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* The scroll bar sprites (scrollBar[], layout data_ov009_021e206c), x 234. */
enum BoardScrollBarSprite {
    BOARD_BAR_TRACK = 0,           /* touch area (y 81); press: PageScrollBarAtTouch */
    BOARD_BAR_THUMB = 1,           /* 1-7: the thumb, in 16-pixel pieces; press: BeginScrollBarDrag */
    BOARD_BAR_THUMB_TOP = 8,       /* the thumb's top end, 8 pixels above thumbY[0] */
    BOARD_BAR_THUMB_BOTTOM = 9,    /* the bottom end, 8 pixels below thumbY[6] */
    BOARD_BAR_UP = 10,             /* the up arrow (y 16): ScrollMenuListUp */
    BOARD_BAR_DOWN = 11,           /* the down arrow (y 144): ScrollMenuListDown */
    BOARD_BAR_SPRITES = 12
};
#define BOARD_THUMB_PIECES 7
#define BOARD_THUMB_PIECE_HEIGHT 16
#define BOARD_THUMB_TOP 33             /* y of the first piece */
/* The thumb is (7 / threadCount) of BOARD_THUMB_SPAN pixels, plus one piece. */
#define BOARD_THUMB_SPAN 102
/* The lowest y of the thumb's bottom end plus the drag travel. */
#define BOARD_THUMB_TRAVEL_END 137

/* The sprites of the thread window (Browser1 sprites, layout
 * data_ov009_021e10d8), on the top screen: MessageBoard.detail[], also
 * named one by one in MessageBoard. Code that indexes them per post uses
 * detail[BOARD_DETAIL_... + post]: indexing the named arrays compiles
 * differently. */
enum BoardDetailSprite {
    BOARD_DETAIL_TITLE = 0,
    BOARD_DETAIL_POST_FRAME = 1,       /* 1-4 */
    BOARD_DETAIL_AUTHOR_PICTURE = 5,   /* 5-8 */
    BOARD_DETAIL_AUTHOR_NAME = 9,      /* 9-12 */
    BOARD_DETAIL_POST_BALLOON = 13,    /* 13-16 */
    BOARD_DETAIL_POST_TEXT = 17,
    BOARD_DETAIL_SPRITES = 27          /* 18-26 have no animation; use unknown */
};
#define BOARD_POST_TEXT_WIDTH 24       /* postText image, in tiles */
#define BOARD_POST_TEXT_HEIGHT 16
#define BOARD_POST_LINE_HEIGHT 11
#define BOARD_POST_TOP 72              /* y of the first post's balloon */
#define BOARD_POST_SPACING 31          /* between balloons, plus 11 a line from the third line on */

typedef struct MessageBoard {
    SceneBase base;                /* 0x0000 */
    /* 0x24C8 Browser0.NCER.P and Browser0.NANR.P: the sprites of the lists
     * on the main screen. */
    SceneSpriteSet sprites;
    /* 0x24D8 Browser1.NCER and Browser1.NANR: the thread window's sprites. */
    SceneSpriteSet detailSpriteFiles;
    /* 0x24E8 per thread id: its title image has been drawn
     * (DrawTaggedEntryLabel). */
    unsigned char titleDrawn[BOARD_THREADS];
    /* 0x2568 per thread id: the title drawn into a 20 x 2-tile image,
     * copied to the row's title sprite by RefreshMenuListEntrySprites. */
    CanvasSurface titleImages[BOARD_THREADS];
    int titleIcons[BOARD_THREADS]; /* 0x3968 per thread id: the title tag, 0-6 */
    /* 0x3B68 per thread id: the "new" mark is shown. Set when the title is
     * drawn while the thread is BOARD_THREAD_UNREAD; cleared when another
     * row is touched after it was opened. */
    unsigned char threadNew[BOARD_THREADS];
    MenuList backList;             /* 0x3BE8 */
    MenuSprite backButton;         /* 0x3CC0 (32, 177): StartFadeAndSetCursor_021dffdc */
    /* 0x3E30 the thread rows; their y is -(scrollY % BOARD_ROW_GROUP_PIXELS). */
    MenuList rowList;
    /* 0x3F08 five columns of BOARD_ROW_SPRITES sprites (layout
     * data_ov009_021e236c, rows 19 pixels apart from y 24). */
    union {
        MenuSprite rowSprites[5 * BOARD_ROW_SPRITES];
        struct {
            MenuSprite rowTitles[BOARD_ROW_SPRITES];   /* 0x3F08 x 138: titleImages[thread] */
            MenuSprite rowNumbers[BOARD_ROW_SPRITES];  /* 0x5BC8 x 34: animation 33 + row */
            MenuSprite rowIcons[BOARD_ROW_SPRITES];    /* 0x7888 x 50: titleIcons[thread] */
            MenuSprite rowNewMarks[BOARD_ROW_SPRITES]; /* 0x9548 x 22: threadNew[thread] */
            /* 0xB208 x 122, touch areas; id BOARD_ROW_BUTTON_ID + i, press
             * HandleSceneTouchInput_ov009. */
            MenuSprite rowButtons[BOARD_ROW_SPRITES];
        };
    };
    /* 0xCEC8 moves with the rows: its y is -scrollY. */
    MenuList cursorList;
    MenuSprite cursor;             /* 0xCFA0 x 120, at the selected row */
    MenuSprite listTopEnd;         /* 0xD110 y 12; shown while scrollY is 16 or less */
    /* 0xD280 y 590; shown while scrollY is within 16 pixels of the end. */
    MenuSprite listBottomEnd;
    MenuList scrollBarList;        /* 0xD3F0 */
    MenuSprite scrollBar[BOARD_BAR_SPRITES]; /* 0xD4C8 enum BoardScrollBarSprite */
    /* 0xE608 the thread window; its y is detailY. */
    MenuList detailList;
    union {
        MenuSprite detail[BOARD_DETAIL_SPRITES];
        struct {
            MenuSprite detailTitle;               /* 0xE6E0 (128, 44): the thread's title */
            MenuSprite postFrames[BOARD_POSTS];   /* 0xE850 x 18: shown per post */
            MenuSprite authorPictures[BOARD_POSTS]; /* 0xEE10 x 35: the author tag's picture */
            MenuSprite authorNames[BOARD_POSTS];  /* 0xF3D0 x 70: the author's name, 6 x 2 tiles */
            /* 0xF990 x 167: the post balloons; animation = lines - 2, at
             * least 0. */
            MenuSprite postBalloons[BOARD_POSTS];
            /* 0xFF50 (167, 66): the posts' text, one 24 x 16-tile image. */
            MenuSprite postText;
            MenuSprite detail100C0[9];            /* 0x100C0 no animation; use unknown */
        };
    };
    /* 0x10DB0 the start screen's sprites, hidden at the end of
     * BOARD_STEP_CLOSE_START. */
    MenuList startList;
    MenuSprite startSprites[2];    /* 0x10E88 (174, 144) and (128, 72) */
    SceneFade fade;                /* 0x11168 */
    BoardSequence sequence;        /* 0x11244 */
    int threadCount;               /* 0x11258 threads on the board (state not BOARD_THREAD_NONE) */
    int selectedRow;               /* 0x1125C */
    int selectedThread;            /* 0x11260 gBoardThreadOrder[selectedRow] */
    /* 0x11264 the list's scroll position in pixels, from scrollFrom to
     * scrollTarget over BOARD_SCROLL_FRAMES (scrollFrames counts down). */
    int scrollY;
    int scrollTarget;              /* 0x11268 0 to (threadCount - 7) * 19 */
    int scrollFrom;                /* 0x1126C */
    int scrollFrames;              /* 0x11270 */
    /* 0x11274 frames until a held arrow or track scrolls again. */
    int repeatTimer;
    int dragStartX;                /* 0x11278 the touch when the thumb was grabbed */
    int dragStartY;                /* 0x1127C */
    int dragStartThumbY;           /* 0x11280 thumbY[0] then */
    int thumbTravel;               /* 0x11284 pixels the thumb can move */
    int thumbY[BOARD_THUMB_PIECES]; /* 0x11288 y of each thumb piece at the top of the list */
    /* 0x112A4 the thread window's y offset: detailFrom to detailTo over
     * BOARD_DETAIL_FRAMES (detailFrames counts down). */
    int detailY;
    int detailTo;                  /* 0x112A8 */
    int detailFrom;                /* 0x112AC */
    int detailFrames;              /* 0x112B0 */
    /* 0x112B4 set while the held thumb rests (the drag sound is stopped). */
    unsigned char dragResting;
    unsigned char pad112B5[3];
    /* 0x112B8 the scene's virtual base (ConstructResourceHandle builds it,
     * the constructors store its vtable). The code finds it through the
     * offset in vtable[-3] and passes its field +0x1C
     * (BOARD_VIRTUAL_BASE_TIME, probably the frame time) on. */
    void *virtualBaseVtable;
    unsigned char virtualBase[0x112DC - 0x112BC];
} MessageBoard;
#define BOARD_VIRTUAL_BASE_TIME 0x1C
#define BOARD_ROW_BUTTON_ID 80         /* rowButtons[i].id = 80 + i */
MESSAGE_BOARD_FIELD(MessageBoard, sprites, 0x24C8);
MESSAGE_BOARD_FIELD(MessageBoard, detailSpriteFiles, 0x24D8);
MESSAGE_BOARD_FIELD(MessageBoard, titleDrawn, 0x24E8);
MESSAGE_BOARD_FIELD(MessageBoard, titleImages, 0x2568);
MESSAGE_BOARD_FIELD(MessageBoard, titleImages[0].pixels, 0x256C);
MESSAGE_BOARD_FIELD(MessageBoard, titleIcons, 0x3968);
MESSAGE_BOARD_FIELD(MessageBoard, threadNew, 0x3B68);
MESSAGE_BOARD_FIELD(MessageBoard, backList, 0x3BE8);
MESSAGE_BOARD_FIELD(MessageBoard, backButton, 0x3CC0);
MESSAGE_BOARD_FIELD(MessageBoard, rowList, 0x3E30);
MESSAGE_BOARD_FIELD(MessageBoard, rowList.y, 0x3E46);
MESSAGE_BOARD_FIELD(MessageBoard, rowSprites, 0x3F08);
MESSAGE_BOARD_FIELD(MessageBoard, rowNumbers, 0x5BC8);
MESSAGE_BOARD_FIELD(MessageBoard, rowIcons, 0x7888);
MESSAGE_BOARD_FIELD(MessageBoard, rowNewMarks, 0x9548);
MESSAGE_BOARD_FIELD(MessageBoard, rowButtons, 0xB208);
MESSAGE_BOARD_FIELD(MessageBoard, cursorList, 0xCEC8);
MESSAGE_BOARD_FIELD(MessageBoard, cursorList.y, 0xCEDE);
MESSAGE_BOARD_FIELD(MessageBoard, cursor, 0xCFA0);
MESSAGE_BOARD_FIELD(MessageBoard, listTopEnd, 0xD110);
MESSAGE_BOARD_FIELD(MessageBoard, listBottomEnd, 0xD280);
MESSAGE_BOARD_FIELD(MessageBoard, scrollBarList, 0xD3F0);
MESSAGE_BOARD_FIELD(MessageBoard, scrollBar, 0xD4C8);
MESSAGE_BOARD_FIELD(MessageBoard, scrollBar[BOARD_BAR_THUMB].y, 0xD64E);
MESSAGE_BOARD_FIELD(MessageBoard, scrollBar[BOARD_BAR_THUMB_TOP].y, 0xE05E);
MESSAGE_BOARD_FIELD(MessageBoard, scrollBar[BOARD_BAR_THUMB_BOTTOM].y, 0xE1CE);
MESSAGE_BOARD_FIELD(MessageBoard, detailList, 0xE608);
MESSAGE_BOARD_FIELD(MessageBoard, detailList.y, 0xE61E);
MESSAGE_BOARD_FIELD(MessageBoard, detail, 0xE6E0);
MESSAGE_BOARD_FIELD(MessageBoard, postFrames, 0xE850);
MESSAGE_BOARD_FIELD(MessageBoard, authorPictures, 0xEE10);
MESSAGE_BOARD_FIELD(MessageBoard, authorNames, 0xF3D0);
MESSAGE_BOARD_FIELD(MessageBoard, postBalloons, 0xF990);
MESSAGE_BOARD_FIELD(MessageBoard, postText, 0xFF50);
MESSAGE_BOARD_FIELD(MessageBoard, postText.image, 0x10018);
MESSAGE_BOARD_FIELD(MessageBoard, detail100C0, 0x100C0);
MESSAGE_BOARD_FIELD(MessageBoard, startList, 0x10DB0);
MESSAGE_BOARD_FIELD(MessageBoard, startSprites, 0x10E88);
MESSAGE_BOARD_FIELD(MessageBoard, startSprites[1].image, 0x110C0);
MESSAGE_BOARD_FIELD(MessageBoard, fade, 0x11168);
MESSAGE_BOARD_FIELD(MessageBoard, fade.done, 0x1121C);
MESSAGE_BOARD_FIELD(MessageBoard, sequence, 0x11244);
MESSAGE_BOARD_FIELD(MessageBoard, sequence.time, 0x11250);
MESSAGE_BOARD_FIELD(MessageBoard, threadCount, 0x11258);
MESSAGE_BOARD_FIELD(MessageBoard, selectedThread, 0x11260);
MESSAGE_BOARD_FIELD(MessageBoard, scrollY, 0x11264);
MESSAGE_BOARD_FIELD(MessageBoard, repeatTimer, 0x11274);
MESSAGE_BOARD_FIELD(MessageBoard, dragStartX, 0x11278);
MESSAGE_BOARD_FIELD(MessageBoard, thumbTravel, 0x11284);
MESSAGE_BOARD_FIELD(MessageBoard, thumbY, 0x11288);
MESSAGE_BOARD_FIELD(MessageBoard, thumbY[BOARD_THUMB_PIECES - 1], 0x112A0);
MESSAGE_BOARD_FIELD(MessageBoard, detailY, 0x112A4);
MESSAGE_BOARD_FIELD(MessageBoard, detailFrames, 0x112B0);
MESSAGE_BOARD_FIELD(MessageBoard, dragResting, 0x112B4);
MESSAGE_BOARD_FIELD(MessageBoard, virtualBaseVtable, 0x112B8);
MESSAGE_BOARD_CHECK(sizeof(MessageBoard) == 0x112DC);

/* startSprites[1].image + 0x10: BOARD_STEP_CLOSE_START writes a shrinking
 * value there before SetWidgetSpritePriority (probably the sprite's
 * scale; 0x155 per remaining 20.12 tick unit). */
#define BOARD_START_SPRITE_SCALE 0x10
#define BOARD_START_SCALE_STEP 0x155

#endif
