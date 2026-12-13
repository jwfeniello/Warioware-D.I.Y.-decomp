/* The D.I.Y. Studio screen (ov003, scene mode 5): the room the main menu's
 * first option leads to. Its three options are the Super MakerMatic 21
 * (making games, records and comics), the D.I.Y. Data (play records) and
 * an Internet message board; the texts are bank 0x22 (MesgHouseW.bmg). A
 * desk calendar on the screen shows today's date in sprite digits.
 *
 * Until something can be made (SaveRecord.unknown06b6-06b8 all zero, see
 * DiyStudio.makingUnlocked) the MakerMatic is hidden and cannot be chosen,
 * and the first visit shows the "finish Lesson 1 first" message.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. DIY_STUDIO_FIELD checks each named field's
 * offset when a source includes this header. To add a field: split the pad
 * that covers its offset and add a check. C and C++ compatible; it
 * includes wwdiy/scene.h and wwdiy/menu_ui.h. */
#ifndef WWDIY_DIY_STUDIO_H
#define WWDIY_DIY_STUDIO_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"

#define DIY_STUDIO_CAT2(a, b) a##b
#define DIY_STUDIO_CAT(a, b) DIY_STUDIO_CAT2(a, b)
#define DIY_STUDIO_FIELD(type, field, offset) \
    typedef char DIY_STUDIO_CAT(diy_studio_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define DIY_STUDIO_CHECK(condition) \
    typedef char DIY_STUDIO_CAT(diy_studio_check_, __LINE__)[(condition) ? 1 : -1]

/* Scene modes (RequestSceneMode; the scene factory at 0x02026e10 and the
 * overlay loader at 0x02027794 map them to overlays). */
#define SCENE_MODE_MAIN_MENU 2         /* ov001 */
#define SCENE_MODE_MAKE_SLOTS 3        /* ov008 */
#define SCENE_MODE_STUDIO 5            /* ov003 */
#define SCENE_MODE_MESSAGE_BOARD 30    /* ov009 */
#define SCENE_MODE_DIY_DATA 31         /* ov010 */

/* The options, in gStudioSelection and in SceneSprite.id of the option
 * buttons. */
enum StudioOption {
    STUDIO_OPTION_MAKERMATIC = 0,  /* scene mode 3 (ov008) */
    STUDIO_OPTION_DIY_DATA = 1,    /* scene mode 31 (ov010) */
    STUDIO_OPTION_MESSAGE_BOARD = 2, /* scene mode 30 (ov009) */
    STUDIO_OPTIONS = 3
};

/* Messages: bank 0x22, MesgHouseW.bmg. */
#define STUDIO_MESSAGE_BANK 0x22
#define STUDIO_MESSAGE(index) (0x220000 + (index))
#define STUDIO_MESSAGE_LESSON_FIRST 0       /* "Welcome to D.I.Y. Studio! ... finish Lesson 1" */
#define STUDIO_MESSAGE_MAKERMATIC 1         /* "I am the Super MakerMatic 21" */
#define STUDIO_MESSAGE_DIY_DATA 2           /* "Here in your D.I.Y. Data" */
#define STUDIO_MESSAGE_LOCKED_MAKERMATIC 3  /* empty */
#define STUDIO_MESSAGE_LOCKED_DIY_DATA 4    /* "D.I.Y. Data refers to your play records" */
#define STUDIO_MESSAGE_LOCKED_BOARD 5       /* "Check this Internet message board" */
#define STUDIO_MESSAGE_BOARD 6              /* "The most popular message board" */

/* SaveRecord.flags bit set once the "finish Lesson 1" message was shown. */
#define STUDIO_SAVE_FLAG_LESSON_SHOWN 0x40000

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* The speech window drawn around the studio's messages is a MenuMask
 * (wwdiy/menu_ui.h, ConstructSceneTextWidget / DestroySceneObject). */
#define STUDIO_SPEECH_OPEN 1           /* MASK_OPENING */
#define STUDIO_SPEECH_CLOSE 2          /* MASK_CLOSING */

/* Bits of the scene base's message window (SceneBase.messageWindow + 0xCC,
 * scene offset 0x24B4), as UpdateSceneControl reads them; the window type
 * belongs to the shared menu code. */
#define STUDIO_TEXT_STATE_OFFSET 0xCC  /* in SceneBase.messageWindow */
#define STUDIO_TEXT_MORE 0x08          /* probably more text to come: shows infoSprites[2] */
#define STUDIO_TEXT_DONE 0x04          /* probably the message has been read */
/* SceneBase.messageWindow + 0xCD (0x24B5): set to 1 while making is
 * locked (meaning unknown). */
#define STUDIO_TEXT_LOCKED_OFFSET 0xCD

/* The buttons (layout records at data_ov003_021dfda8). */
enum StudioButton {
    STUDIO_BUTTON_OPTION = 0,      /* 0-2: the three objects, one per StudioOption */
    STUDIO_BUTTON_HIGHLIGHT = 3,   /* 3-5: their animations; animation 1 when selected */
    STUDIO_BUTTON_CURSOR = 6,      /* moves to the selected object; its animation is the option */
    STUDIO_BUTTON_OPEN = 7,        /* bottom right: enter the selected option */
    STUDIO_BUTTON_BACK = 8,        /* bottom left: back to the main menu */
    STUDIO_BUTTONS = 9
};

/* The other sprites (layout records at data_ov003_021df570): the calendar
 * digits use sprite animation STUDIO_DIGIT_ANIMATION + digit, the weekday
 * STUDIO_WEEKDAY_ANIMATION + day of the week. */
enum StudioInfoSprite {
    STUDIO_INFO_LOCKED_0 = 0,      /* hidden while making is locked */
    STUDIO_INFO_FADE = 1,          /* InitSceneFadeAnimation; hidden while locked */
    STUDIO_INFO_TEXT_MORE = 2,     /* shown while STUDIO_TEXT_MORE is set */
    STUDIO_INFO_YEAR = 5,          /* 5-8: the four year digits */
    STUDIO_INFO_MONTH_TENS = 9,    /* hidden below October */
    STUDIO_INFO_MONTH = 10,
    STUDIO_INFO_DAY_TENS = 11,
    STUDIO_INFO_DAY = 12,
    STUDIO_INFO_WEEKDAY = 13,
    STUDIO_INFO_SPRITES = 14
};
#define STUDIO_DIGIT_ANIMATION 0x38
#define STUDIO_WEEKDAY_ANIMATION 0x42

/* The callback table data_ov003_021dfa00 (13 entries; __sinit_ov003 copies
 * some into the button layout records). The entries hold scene member
 * functions; a stored copy has its adjustment lowered by
 * SCENE_CALLBACK_ADJUST. */
enum StudioCallback {
    STUDIO_CALLBACK_SELECT = 0,        /* HandleCalendarButtonAnimation (also 4, 7, 9, 11, 12) */
    STUDIO_CALLBACK_ENTER_OPTION = 1,  /* RequestSceneModeForSelection */
    STUDIO_CALLBACK_LESSON_MESSAGE = 2, /* ConfigureScenePrompt */
    STUDIO_CALLBACK_LEAVE = 3,         /* FreeField10_021df3b0 */
    STUDIO_CALLBACK_OPEN = 5,          /* StartFadeAndSetCursor_021df264 */
    STUDIO_CALLBACK_BACK = 6,          /* ActivateButtonAndResetCursor_Ov003 */
    STUDIO_CALLBACK_WAIT_MESSAGE = 8,  /* UpdateSceneControl */
    STUDIO_CALLBACK_MESSAGE_CLOSED = 10, /* ResetStateAndClearFlag */
    STUDIO_CALLBACKS = 13
};

typedef struct DiyStudio {
    SceneBase base;                /* 0x0000 */
    /* 0x24C8 the files of the studio's sprites: files[0] palette, files[1]
     * texture. */
    SceneSpriteSet sprites;
    SceneList buttonList;          /* 0x24D8 */
    SceneSprite buttons[STUDIO_BUTTONS];       /* 0x25B0 enum StudioButton */
    SceneList infoList;            /* 0x32A0 */
    SceneSprite infoSprites[STUDIO_INFO_SPRITES]; /* 0x3378 enum StudioInfoSprite */
    SceneFade fade;                /* 0x4798 */
    MenuMask speech;               /* 0x4874 */
    /* 0x4C64 0 while nothing can be made yet: SaveRecord.unknown06b6-06b8
     * (one byte per creation kind) are all zero. */
    unsigned char makingUnlocked;
    unsigned char pad4C65[3];
    /* 0x4C68 the scene's virtual base (ConstructResourceHandle builds it,
     * the constructors store its vtable). The code finds it through the
     * offset in vtable[-3] and passes its field +0x1C (STUDIO_VIRTUAL_BASE_TIME,
     * probably the frame time, as in ov020) to the control's slot 3. */
    void *virtualBaseVtable;
    unsigned char virtualBase[0x4C8C - 0x4C6C];
} DiyStudio;
#define STUDIO_VIRTUAL_BASE_TIME 0x1C
DIY_STUDIO_FIELD(DiyStudio, sprites, 0x24C8);
DIY_STUDIO_FIELD(DiyStudio, buttonList, 0x24D8);
DIY_STUDIO_FIELD(DiyStudio, buttons, 0x25B0);
DIY_STUDIO_FIELD(DiyStudio, buttons[STUDIO_BUTTON_CURSOR], 0x2E50);
DIY_STUDIO_FIELD(DiyStudio, infoList, 0x32A0);
DIY_STUDIO_FIELD(DiyStudio, infoSprites, 0x3378);
DIY_STUDIO_FIELD(DiyStudio, fade, 0x4798);
DIY_STUDIO_FIELD(DiyStudio, fade.done, 0x484C);
DIY_STUDIO_FIELD(DiyStudio, speech, 0x4874);
DIY_STUDIO_FIELD(DiyStudio, speech.done, 0x4928);
DIY_STUDIO_FIELD(DiyStudio, makingUnlocked, 0x4C64);
DIY_STUDIO_FIELD(DiyStudio, virtualBaseVtable, 0x4C68);
DIY_STUDIO_CHECK(sizeof(DiyStudio) == 0x4C8C);

/* Globals. */
#define gStudioSelection target_021a2cbc   /* data_021a2cbc: enum StudioOption */
#define gStudioCallbacks target_021dfa00   /* data_ov003_021dfa00 */

#endif
