/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSignalShown ov005_02201bec_usa_m2c
#define SetFooterButton ov005_0220185c_usa_m2c
#define CancelCaseLoad ov005_022022b0_usa_m2c
#define ShowWirelessMark ov005_02201c10_usa_m2c
#define GetKindIndex ov005_0220247c_usa_m2c
#define IsScreenShown ov005_0220286c_usa_m2c
#define IsScreenDark ov005_022028b8_usa_m2c
#define SetSpriteAnimationIndex target_0200aa2c
#define SeekKeyframeToEnd target_0200d3d8
#define SetControlVisibility target_0200ea20
#define CancelPendingSaveOperation target_0202c010
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;

 SetSpriteAnimationIndex();
 SeekKeyframeToEnd();
 SetControlVisibility();
 CancelPendingSaveOperation();
extern int gSaveManager;

/* Slides the signal strength on the top screen in or out, for Nintendo WFC
 * (`wifi`) or the wireless link. */
void SetSignalShown(CenterScene *scene, int shown, signed char wifi) {
    scene->topSprites[CENTER_TOP_SIGNAL].motionFlags = (u8) ((scene->topSprites[CENTER_TOP_SIGNAL].motionFlags & ~CENTER_MOTION_FORWARD) | (shown & 1));
    if (shown != 0) {
        scene->signalOfWifi = wifi;
    }
}

/* Slides a button of the footer (enum CenterButton) in or out, or puts it
 * there at once. */
void SetFooterButton(int scene, int button, int shown, int atOnce) {
    MenuSprite *sprite;

    sprite = (MenuSprite *) ((button * (int) sizeof(MenuSprite)) + (int) ((CenterScene *) scene)->footerButtons);
    sprite->motionFlags = (u8) ((sprite->motionFlags & ~CENTER_MOTION_FORWARD) | (shown & 1));
    if (atOnce == 0) {
        return;
    }
    SeekKeyframeToEnd(sprite->motion);
}

/* Forgets the creation the case was waiting for, and stops loading it. */
void CancelCaseLoad(CenterScene *scene) {
    scene->caseCancelled = 1;
    scene->queuedKind = 3;
    if (scene->caseLoading == 0) {
        return;
    }
    CancelPendingSaveOperation(&gSaveManager);
}

/* Puts one of the three small marks on the top right corner of a menu card:
 * the Wi-Fi mark (`wifi`) or the DS wireless mark. */
void ShowWirelessMark(int scene, int index, MenuSprite *card, int wifi) {
    short animation;
    MenuSprite *mark;

    mark = (MenuSprite *) ((index * (int) sizeof(MenuSprite)) + (int) ((CenterScene *) scene)->wirelessMarks);
    SetControlVisibility(mark, 1);
    mark->x = (short) ((card->x + (unsigned short) card->touchWidth) - 1);
    mark->y = (short) ((card->y - (unsigned short) card->touchHeight) + 6);
    if (wifi != 0) {
        animation = 0xA9;
    } else {
        animation = 0xA8;
    }
    SetSpriteAnimationIndex(mark->image, animation);
}

/* The Center's kind of product as enum SaveKind: the same numbers. */
int GetKindIndex(int kind) {
    int saveKind;

    saveKind = 0;
    switch (kind) {
    case 0:
        break;
    case 2:
        saveKind = SAVE_KIND_COMIC;
        break;
    case 1:
        saveKind = SAVE_KIND_RECORD;
        break;
    }
    return saveKind;
}

/* No fade is running and the screens are lit. */
int IsScreenShown(CenterScene *scene) {
    if ((scene->fade.mode == 0) && (((unsigned int) (scene->fade.flags << 0x1C) >> 0x1F) == 0)) {
        return 1;
    }
    return 0;
}

/* No fade is running and the screens are dark. */
int IsScreenDark(CenterScene *scene) {
    if ((scene->fade.mode == 0) && (((unsigned int) (scene->fade.flags << 0x1C) >> 0x1F) != 0)) {
        return 1;
    }
    return 0;
}
