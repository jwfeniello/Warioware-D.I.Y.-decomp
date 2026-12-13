/* The D.I.Y. Studio's D.I.Y. Data screen (ov010, scene mode 31): the
 * studio's second option (STUDIO_OPTION_DIY_DATA in wwdiy/diy_studio.h,
 * "D.I.Y. Data refers to your play records"). C++ class COData (RTTI name
 * at 021e1d30); graphics in Menu/OData (OData* files) and the prompt frame
 * Menu/Misc/MBaseWindow1.NSCR; texts in bank 0x39, MesgOData.bmg.
 *
 * The top screen shows play statistics in sprite digits (statDigits). The
 * bottom screen shows the 120 medals ("D.I.Y. Shop Manager" ... "Perfect
 * Shooter"), 30 to a page on four pages side by side, 256 pixels apart; the
 * arrows slide between pages. Touching a medal shows its title, its
 * description in two lines, its number and, for some, a reward icon; a
 * locked medal shows "????????????" and a description with "???" in it.
 * When every medal is earned the screen once says "You've earned all the
 * medals!" (DIY_DATA_SAVE_FLAG_ALL_MEDALS).
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. DIY_DATA_FIELD checks each named field's offset
 * when a source includes this header. To add a field: split the pad that
 * covers its offset and add a check. C and C++ compatible, plain C types
 * only; it includes wwdiy/menu_ui.h (and wwdiy/scene.h through it). */
#ifndef WWDIY_DIY_DATA_H
#define WWDIY_DIY_DATA_H
#include "wwdiy/menu_ui.h"

#define DIY_DATA_CAT2(a, b) a##b
#define DIY_DATA_CAT(a, b) DIY_DATA_CAT2(a, b)
#define DIY_DATA_FIELD(type, field, offset) \
    typedef char DIY_DATA_CAT(diy_data_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define DIY_DATA_CHECK(condition) \
    typedef char DIY_DATA_CAT(diy_data_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Medals ---------------------------------------------------------------- */
#define DIY_DATA_MEDALS 120
#define DIY_DATA_PAGE_MEDALS 30
#define DIY_DATA_LAST_PAGE 3           /* pages 0-3 */
#define DIY_DATA_PAGE_WIDTH 256        /* pixels between pages */
#define DIY_DATA_PAGE_FRAMES 16        /* frames of a page slide */
/* Medal sprites more than 32 pixels off the screen (x < -32 or > 288) are
 * hidden while a page slides. */
#define DIY_DATA_VISIBLE_LEFT (-32)
#define DIY_DATA_VISIBLE_RIGHT 288

/* Messages: bank 0x39, MesgOData.bmg. */
#define DIY_DATA_MESSAGE_BANK 0x39
#define DIY_DATA_MESSAGE_ALL_MEDALS 0x390000    /* "You've earned all the medals!" */
#define DIY_DATA_MESSAGE_TITLE 0x390001         /* + medal */
#define DIY_DATA_MESSAGE_LOCKED_TITLE 0x390079  /* "????????????" */
#define DIY_DATA_MESSAGE_DESCRIPTION 0x39007A   /* + medal */
#define DIY_DATA_MESSAGE_LOCKED_DESCRIPTION 0x3900F3 /* + medal: the description with "???" */
/* Medals 30-35 ("Rookie Creator" ... "Legendary Creator", "Your game
 * [name] has sold 50+ ... 500+ copies") put a game name into their
 * description as message argument DIY_DATA_GAME_NAME_ARG: name
 * medal - 30 of gMedalGameNames. */
#define DIY_DATA_FIRST_GAME_MEDAL 30
#define DIY_DATA_LAST_GAME_MEDAL 35
#define DIY_DATA_GAME_NAME_ARG 11
#define DIY_DATA_GAME_NAME_BYTES 25

/* The save data (SaveRecord, wwdiy/save.h), through symbols of their own:
 *   gMedalStates     record.unlockStage (0x2C31): per medal, enum MedalState
 *   gSaveFlags       record.flags (0x2B2C)
 *   gMedalGameNames  record.medalGameNames (0x2CDC): six game names of
 *                    DIY_DATA_GAME_NAME_BYTES bytes, one per medal 30-35
 *                    (probably the game that reached that many sales) */
#define gMedalStates target_021a5955
#define gSaveFlags target_021a5850
#define gMedalGameNames target_021a5a00
/* SaveRecord.flags bit set once "You've earned all the medals!" was shown
 * (SetFlag800AndMarkDirty, the prompt's close callback). */
#define DIY_DATA_SAVE_FLAG_ALL_MEDALS 0x800

/* gMedalStates values. UpdateUnlockFlags sets 0 -> 1 when the medal's
 * condition holds; ApplyUnlockRewards moves 1 or 2 on by 2, and by 2 more
 * when it grants a reward (wwdiy/save.h). Odd values are medals not looked
 * at yet: they show a "new" mark, and selecting one adds 1 and marks the
 * save dirty (SelectSceneGridEntry). */
enum MedalState {
    MEDAL_LOCKED = 0,              /* IsSceneGridEntryEmpty; frame animation 36 */
    MEDAL_EARNED_NEW = 1,          /* IsSceneEntryTypeSelectable: 1, 3 and 5 */
    MEDAL_EARNED = 2,
    MEDAL_CHECKED_NEW = 3,         /* probably: rewards checked, none granted */
    MEDAL_CHECKED = 4,
    MEDAL_REWARDED_NEW = 5,        /* IsEntryType5Or6: the reward icon is shown */
    MEDAL_REWARDED = 6
};

/* Bytes of the global at data_0219f010 (layout unknown; see
 * HOME_SYSTEM_BUSY in wwdiy/record_home.h). */
#define DIY_DATA_SYSTEM_BUSY 0xD3      /* byte: 1 while the screen is open */
#define DIY_DATA_SYSTEM_D8 0xD8        /* int: 30 while the screen is open; meaning unknown */
#define DIY_DATA_SYSTEM_D8_VALUE 30

/* ---- Sprite animations (OData.NANR) ------------------------------------------ */
#define DIY_DATA_ANIM_LOCKED_FRAME 36  /* medalFrames[i] of a locked medal (35 otherwise) */
#define DIY_DATA_ANIM_NUMBER_DIGIT 158 /* + digit: the medal number in the details */
#define DIY_DATA_ANIM_PAGE 168         /* + page: pageNumber */
#define DIY_DATA_ANIM_STAT_DIGIT 173   /* + digit: statDigits */
#define DIY_DATA_ANIM_REWARD 187       /* + icon: rewardIcon */
/* The page arrows' animations when pressed: the first keyframes of their
 * motion, then the resting one. */
#define DIY_DATA_ANIM_NEXT_PRESSED 0x1F
#define DIY_DATA_ANIM_NEXT 0x1E
#define DIY_DATA_ANIM_PREVIOUS_PRESSED 0x21
#define DIY_DATA_ANIM_PREVIOUS 0x20
/* The details panel's motion when a medal is selected (keyframes at 0 and
 * 14). */
#define DIY_DATA_ANIM_PANEL 37

/* ---- Sounds (base.sounds[0]) ------------------------------------------------- */
#define DIY_DATA_SOUND_PAGE 5
#define DIY_DATA_SOUND_SELECT 14

/* ---- Statistics ---------------------------------------------------------------
 * The numbers on the top screen: each is shown in statDigits[first ...
 * first + digits - 1], ones first, with leading zeros hidden
 * (DisplayDecimalDigits), capped at the largest number that fits. The
 * setup (func_ov010_021dea88) shows: */
enum DiyDataStat {
    /* SaveRecord.unknown2cac, 6 digits at the top left; probably the copies
     * sold of the player's brand (medals 23-29 count 100+ to 4,000+). */
    DIY_DATA_STAT_2CAC = 0,
    DIY_DATA_STAT_GAMES = 6,       /* lifetimeCounters[SAVE_KIND_GAME], 4 digits */
    DIY_DATA_STAT_RECORDS = 10,    /* lifetimeCounters[SAVE_KIND_RECORD], 4 digits */
    DIY_DATA_STAT_COMICS = 14,     /* lifetimeCounters[SAVE_KIND_COMIC], 4 digits */
    DIY_DATA_STAT_TOTAL = 18,      /* the sum of the three, 5 digits */
    /* SaveRecord.unknown2cc8, 3 digits at the top right; UpdateUnlockFlags
     * awards medals 111-113 ("Entered first / second / fifth design
     * challenge") at 1, 2, 5: probably design challenges entered. */
    DIY_DATA_STAT_2CC8 = 23,
    /* SaveRecord.unknown2cbc, 3 digits; medals 45-46 at 10 and 20 ("Shipped
     * a total of 10 / 20 job games"): probably job games shipped. */
    DIY_DATA_STAT_2CBC = 26,
    /* SaveRecord.unknown2cc0, 4 digits; medals 89-93 at 1, 5, 10, 20, 30
     * ("Connected to a friend's DS for the first ... 30th time"): probably
     * connections to another DS. */
    DIY_DATA_STAT_2CC0 = 29,
    DIY_DATA_STAT_DIGITS = 33
};
#define DIY_DATA_DIGIT_BASE 10

/* ---- Callbacks -----------------------------------------------------------
 * The scene's handler table data_ov010_021e1920 (126 entries). Copies are
 * stored with the adjustment lowered by SCENE_CALLBACK_ADJUST. */
#define gDiyDataHandlers target_021e1920
enum DiyDataHandler {
    DIY_DATA_HANDLER_MEDAL = 0,        /* SelectSceneGridEntry: 0-18, 22 and 26-125, one per medal */
    DIY_DATA_HANDLER_LEAVE = 19,       /* ExitSceneAndCommitSave_021df6cc, after the fade-out */
    DIY_DATA_HANDLER_SHOW_DETAILS = 20, /* ShowSceneGridEntryDetails: the panel's done callback */
    DIY_DATA_HANDLER_ALL_MEDALS_SHOWN = 21, /* SetFlag800AndMarkDirty: the prompt's close callback */
    DIY_DATA_HANDLER_BACK = 23,        /* StartFadeAndSetCursor_021df664: the back button */
    DIY_DATA_HANDLER_NEXT_PAGE = 24,   /* SlideControlForward */
    DIY_DATA_HANDLER_PREVIOUS_PAGE = 25, /* SlideControlBackward */
    DIY_DATA_HANDLERS = 126
};

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* The details sprites (detail[], layout data_ov010_021e0128). Code that
 * indexes them uses detail[DIY_DATA_DETAIL_...]. */
enum DiyDataDetailSprite {
    DIY_DATA_DETAIL_PANEL = 0,     /* (128, 160) */
    DIY_DATA_DETAIL_TITLE = 1,     /* (150, 144): 24 x 2-tile text */
    DIY_DATA_DETAIL_LINE = 2,      /* 2-3: the description's two lines, y 161 and 172 */
    DIY_DATA_DETAIL_NUMBER = 4,    /* 4-6: the medal number, hundreds first, at y 133 */
    DIY_DATA_DETAIL_REWARD = 7,    /* (239, 130): the reward icon */
    DIY_DATA_DETAIL_SPRITES = 8
};
#define DIY_DATA_TEXT_WIDTH 24         /* tiles of the title and line images */
/* The reward icon of each medal (data_ov010_021e00b0, signed bytes; -1
 * none), shown for MEDAL_REWARDED_NEW and MEDAL_REWARDED. */
#define gMedalRewardIcons target_021e00b0

typedef struct DiyData {
    SceneBase base;                /* 0x0000 */
    SceneSpriteSet sprites;        /* 0x24C8 OData.NCER and OData.NANR */
    /* 0x24D8 MBaseWindow1.NSCR (ConstructSceneControlBase, ReleaseTileBuffer):
     * the frame of the "all medals" prompt. */
    unsigned char windowTilemap[0x14];
    MenuList buttonList;           /* 0x24EC */
    /* 0x25C4 [0] the back button (32, 177); [1] at (128, 96), animation
     * 172, hidden while a page slides (use unknown). */
    MenuSprite buttons[2];
    MenuList statList;             /* 0x28A4 */
    MenuSprite statDigits[DIY_DATA_STAT_DIGITS]; /* 0x297C enum DiyDataStat */
    /* 0x58EC the details of the selected medal. */
    MenuList detailList;
    union {
        MenuSprite detail[DIY_DATA_DETAIL_SPRITES];
        struct {
            /* 0x59C4 selecting a medal plays its motion; when it ends,
             * ShowSceneGridEntryDetails draws the texts. */
            MenuSprite detailPanel;
            MenuSprite detailTitle;                /* 0x5B34 */
            MenuSprite detailLines[2];             /* 0x5CA4 */
            MenuSprite detailNumber[3];            /* 0x5F84 */
            MenuSprite rewardIcon;                 /* 0x63D4 */
        };
    };
    /* 0x6544 the medals of all four pages; its x is -scrollX. */
    MenuList gridList;
    union {
        MenuSprite gridSprites[3 * DIY_DATA_MEDALS + 1];
        struct {
            /* 0x661C the medals' frames, 7 to a row 28 pixels apart;
             * press: SelectSceneGridEntry (id = medal). */
            MenuSprite medalFrames[DIY_DATA_MEDALS];
            MenuSprite cursor;                     /* 0x1129C on the selected medal */
            MenuSprite medalPictures[DIY_DATA_MEDALS]; /* 0x1140C animation 38 + medal */
            MenuSprite newMarks[DIY_DATA_MEDALS];  /* 0x1C08C 14 pixels above the medal */
        };
    };
    MenuList pageList;             /* 0x26D0C */
    union {
        MenuSprite pageSprites[3];
        struct {
            MenuSprite pageNumber;                 /* 0x26DE4 (147, 172): DIY_DATA_ANIM_PAGE + page */
            MenuSprite previousPage;               /* 0x26F54 (104, 174): SlideControlBackward */
            MenuSprite nextPage;                   /* 0x270C4 (208, 174): SlideControlForward */
        };
    };
    SceneFade fade;                /* 0x27234 */
    int page;                      /* 0x27310 0-3 */
    int selectedMedal;             /* 0x27314 */
    /* 0x27318 the pages' scroll: scrollFrom to scrollTo (-256 * page)
     * over DIY_DATA_PAGE_FRAMES (scrollFrames counts down). */
    int scrollX;
    int scrollFrom;                /* 0x2731C */
    int scrollTo;                  /* 0x27320 */
    int scrollFrames;              /* 0x27324 */
    /* 0x27328 per medal: its "new" mark is shown (the medal was new when
     * the screen opened). */
    unsigned char medalNew[DIY_DATA_MEDALS];
    unsigned char pad273A0[0x27494 - 0x273A0];
    /* 0x27494 the scene's virtual base (ConstructResourceHandle builds it,
     * the constructors store its vtable). The code finds it through the
     * offset in vtable[-3] and passes its field +0x1C
     * (DIY_DATA_VIRTUAL_BASE_TIME, probably the frame time) on. */
    void *virtualBaseVtable;
    unsigned char virtualBase[0x274B8 - 0x27498];
} DiyData;
#define DIY_DATA_VIRTUAL_BASE_TIME 0x1C
DIY_DATA_FIELD(DiyData, sprites, 0x24C8);
DIY_DATA_FIELD(DiyData, windowTilemap, 0x24D8);
DIY_DATA_FIELD(DiyData, buttonList, 0x24EC);
DIY_DATA_FIELD(DiyData, buttons, 0x25C4);
DIY_DATA_FIELD(DiyData, buttons[1], 0x2734);
DIY_DATA_FIELD(DiyData, statList, 0x28A4);
DIY_DATA_FIELD(DiyData, statDigits, 0x297C);
DIY_DATA_FIELD(DiyData, detailList, 0x58EC);
DIY_DATA_FIELD(DiyData, detailPanel, 0x59C4);
DIY_DATA_FIELD(DiyData, detailPanel.motion, 0x59E8);
DIY_DATA_FIELD(DiyData, detailPanel.motionFlags, 0x59F0);
DIY_DATA_FIELD(DiyData, detailPanel.done, 0x5A78);
DIY_DATA_FIELD(DiyData, detailTitle, 0x5B34);
DIY_DATA_FIELD(DiyData, detailTitle.image, 0x5BFC);
DIY_DATA_FIELD(DiyData, detailLines, 0x5CA4);
DIY_DATA_FIELD(DiyData, detailLines[1].image, 0x5EDC);
DIY_DATA_FIELD(DiyData, detailNumber, 0x5F84);
DIY_DATA_FIELD(DiyData, detailNumber[2].image, 0x632C);
DIY_DATA_FIELD(DiyData, rewardIcon, 0x63D4);
DIY_DATA_FIELD(DiyData, rewardIcon.image, 0x649C);
DIY_DATA_FIELD(DiyData, gridList, 0x6544);
DIY_DATA_FIELD(DiyData, gridList.x, 0x6558);
DIY_DATA_FIELD(DiyData, gridSprites, 0x661C);
DIY_DATA_FIELD(DiyData, cursor, 0x1129C);
DIY_DATA_FIELD(DiyData, medalPictures, 0x1140C);
DIY_DATA_FIELD(DiyData, newMarks, 0x1C08C);
DIY_DATA_FIELD(DiyData, pageList, 0x26D0C);
DIY_DATA_FIELD(DiyData, pageNumber, 0x26DE4);
DIY_DATA_FIELD(DiyData, pageNumber.image, 0x26EAC);
DIY_DATA_FIELD(DiyData, previousPage, 0x26F54);
DIY_DATA_FIELD(DiyData, nextPage, 0x270C4);
DIY_DATA_FIELD(DiyData, fade, 0x27234);
DIY_DATA_FIELD(DiyData, fade.motion, 0x27258);
DIY_DATA_FIELD(DiyData, fade.done, 0x272E8);
DIY_DATA_FIELD(DiyData, fade.sound, 0x272F4);
DIY_DATA_FIELD(DiyData, page, 0x27310);
DIY_DATA_FIELD(DiyData, selectedMedal, 0x27314);
DIY_DATA_FIELD(DiyData, scrollX, 0x27318);
DIY_DATA_FIELD(DiyData, scrollFrames, 0x27324);
DIY_DATA_FIELD(DiyData, medalNew, 0x27328);
DIY_DATA_FIELD(DiyData, virtualBaseVtable, 0x27494);
DIY_DATA_CHECK(sizeof(DiyData) == 0x274B8);

/* The grid's columns: column c of medal i is gridSprites[c + i]. Code that
 * indexes the medals uses these: indexing the named arrays may compile
 * differently. */
#define DIY_DATA_GRID_FRAME 0
#define DIY_DATA_GRID_CURSOR 120
#define DIY_DATA_GRID_PICTURE 121
#define DIY_DATA_GRID_NEW 241

#endif
