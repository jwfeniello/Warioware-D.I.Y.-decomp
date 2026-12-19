/* The routines the Center's sources share (ov005, with wwdiy/center.h):
 * pages, the paperwork of a step, the prompts, the link to the partner and
 * the buttons. Declared by address, so that a source calls them under the
 * name its NAMES block gives; the comments say what they do.
 *
 * How a screen of the Center works:
 *
 * - A page is a routine (scene, show, enter, moving). It is called with
 *   show 1 when it opens and show 0 when it closes, each time twice: first
 *   with moving 1, before the slide, then with moving 0. `enter` says
 *   whether the board itself comes or goes: 0 is a change between two pages
 *   on the same board. ChangePage (0x021fbd50) slides from page to page,
 *   SetPage (0x021fbcd8) changes behind a fade.
 * - A step (CenterScene.requestStep) is what an exchange waits for. A step
 *   puts the next one there when its condition holds. The scene control's
 *   own step (SetControlStep 0x021fc004) runs it, see StartStep.
 * - A link guard (0x021fff34) is what happens when the partner is lost.
 * - While a product travels, a figure carries a box over the top screen
 *   (ShowDelivery 0x021fae40) and another one walks in the prompt window.
 *
 * C and C++ compatible. */
#ifndef WWDIY_CENTER_CALLS_H
#define WWDIY_CENTER_CALLS_H
#include "wwdiy/center.h"

/* The fade of fadeOut and StartDisplayFade, in frames. */
#define CENTER_FADE_FRAMES 16
/* CenterScene.soundA: a loop while the player waits. */
#define CENTER_SOUND_WAITING 38
#define CENTER_SOUND_STOP_FRAMES 15
/* &scene->cards[card], for sources in which that index compiles to another
 * addition. */
typedef struct CenterSpriteBytes { unsigned char bytes[0x170]; } CenterSpriteBytes;
#define CENTER_CARD_SPRITE(scene, card) \
    ((MenuSprite *)&((CenterSpriteBytes *)(scene)->cards)[card])
/* Carriers of ShowCarriers (0x021fc8ec), the figures in the
 * prompt window. */
enum CenterCarrier {
    CENTER_CARRIER_WAITING = 1,
    CENTER_CARRIER_DS_OUT = 2,     /* a product to the partner's DS, and back */
    CENTER_CARRIER_DS_OUT_BACK = 3,
    CENTER_CARRIER_WII_OUT = 4,
    CENTER_CARRIER_WII_IN_BACK = 6,
    CENTER_CARRIER_DS_IN = 7,
    CENTER_CARRIER_DS_IN_BACK = 8,
    CENTER_CARRIER_WII_OUT_BACK = 9,
    CENTER_CARRIER_WII_IN = 10
};
/* Routes of StartDelivery (0x021fae40), the delivery on the
 * top screen: 0 and 1 from this DS to the partner's (as guest and as host,
 * probably), 5 and 6 the other way. */
enum CenterRoute {
    CENTER_ROUTE_DS_OUT = 0,
    CENTER_ROUTE_DS_OUT_B = 1,
    CENTER_ROUTE_WII_OUT = 2,
    CENTER_ROUTE_DS_IN_HOST = 5,
    CENTER_ROUTE_DS_IN_GUEST = 6,
    CENTER_ROUTE_WII_IN = 7
};

#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback target_020bfc00;      /* gNoCallback */
extern SceneCallback target_02204fa0[512]; /* gCenterSteps */
extern SceneCallback target_02205fa0[149]; /* gCenterSteps2: its entries 512 on */
extern unsigned char target_021a2760[];    /* gMessageBank */
extern const char target_022082b0[];       /* "" */

/* ---- Main binary ---- */
const char *target_0200c3cc(void *bank, int message);              /* GetMessageString */
void target_0200c250(MenuTextBuffer *buffer, int index, const char *text); /* SetMessageArg {index} */
void target_0200c084(MenuTextBuffer *buffer, const char *text);    /* ExpandTextMarkers */
void target_0200ea20(void *control, int visible);                  /* SetControlVisibility */
void target_0200f274(void *control, int frames);                   /* StartMotionDelay */
void target_02005ba4(void *sound, int effect);                     /* PlaySoundEffect */
void target_02005bb0(void *sound, int frames);                     /* StopSoundEffect */
void target_02012198(SceneFade *fade, int mode, int frames, int unknown, int wait); /* StartDisplayFade */
void target_0202c25c(void *saveManager);                           /* WriteSaveAndWait */
/* Prompt windows (menu_ui.h): two buttons, OK, cancel, none. The callbacks
 * run once the window has closed. */
void target_02038290(CenterScene *scene, void *control, SceneCallback onFirst, SceneCallback onSecond,
                     SceneCallback onOpen, SceneCallback confirmFirst, SceneCallback confirmSecond); /* ShowPromptChoice2 */
void target_02038514(CenterScene *scene, SceneCallback onClose, SceneCallback onOpen); /* ShowPromptSingleA */
void target_02038600(CenterScene *scene, SceneCallback onClose, SceneCallback onOpen); /* ShowPromptSingleB */
void target_020386ec(CenterScene *scene, void *control, SceneCallback onClose); /* ShowPromptPlain */
void target_020387d4(CenterScene *scene);                          /* CancelPromptWindow: closes it */
void target_020360ac(CenterScene *scene);                          /* PressPromptChoiceSecond: answers "No" */

/* ---- Pages and fades ---- */
/* Opens a page behind the fade. */
void target_021fbcd8(CenterScene *scene, SceneCallback page, int enter);
/* Slides to another page; `button`, if any, is the one pressed. */
void target_021fbd50(CenterScene *scene, MenuSprite *button, SceneCallback page, int enter);
/* Fades in, then runs `done`. */
void target_02202800(CenterScene *scene, SceneCallback done);
/* Fades out (slowly: after 8 frames), the top and/or the touch screen, then
 * runs `done`. */
void target_0220276c(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
/* The step of the scene's control; its adjustment is lowered by
 * SCENE_CALLBACK_ADJUST. SetPromptCallback of the older names. */
void target_021fc004(CenterScene *scene, int set, SceneCallback step);
/* 1 unless a page change is under way; marks that the control's step ran. */
int target_021fc1d8(CenterScene *scene);
void target_021fa784(CenterScene *scene, int layout);              /* sets the touch screen's BGs */
void target_021fa5b0(CenterScene *scene, int layout);              /* sets the top screen's BGs */
void target_021fb9c4(CenterScene *scene);                          /* draws CenterScene.heading */
int target_0220286c(CenterScene *scene);                           /* 1: no fade is running */
int target_022028b8(CenterScene *scene);                           /* 1: faded out, probably */
int target_02202b54(CenterScene *scene);                           /* 1: a prompt window is fully open */

/* ---- Steps and the link ---- */
/* Puts `step` into requestStep. StartStep waits for the prompt window, the
 * loader and the link; StartPendingStep only for the first two. */
void target_021fc26c(CenterScene *scene, SceneCallback step);
void target_021fc0dc(CenterScene *scene, SceneCallback step);
void target_021fc350(CenterScene *scene, SceneCallback step);      /* the same for the store's downloads, probably */
/* Guards the link: `lost` runs when the partner is gone. */
void target_021fff34(CenterScene *scene, int on, int input, SceneCallback lost);
void target_021fff00(CenterScene *scene);                          /* no guard */
void target_021ff514(CenterScene *scene, int unknown);             /* ends the connection */
void target_021ffb5c(CenterScene *scene, SceneCallback done);      /* ends it with a window, then `done` */
/* Commands and data, see CenterLinkCommand. */
void target_021ff748(CenterScene *scene, unsigned char command);   /* sends one */
unsigned char target_021e5a34(CenterLink *link, int take);         /* the partner's command, 0 none */
void target_021e6cbc(CenterLink *link);                            /* forgets the own command */
void target_021ff5e0(CenterScene *scene, int unknown, const void *data, int size); /* sends */
void target_021ff694(CenterScene *scene, int unknown, void *data, int size);       /* receives */
void target_022024a8(CenterScene *scene, int kind, int send, int receive, int unknown); /* swaps a catalog */
/* 1 when the transfers asked for are done; a failed one sets linkFailed. */
int target_021ffa80(CenterScene *scene, int out, int in, int commands);
int target_021fe940(CenterScene *scene, int commands, int out, int in);
/* 1 when the link is gone; sets linkFailed. */
int target_021fffb4(CenterScene *scene);                           /* the sending side */
int target_021fffd8(CenterScene *scene);                           /* the receiving side */
int target_0220139c(CenterScene *scene);                           /* productKind is a kind; else linkFailed */

/* ---- The delivery on the top screen ---- */
void target_021fae40(CenterScene *scene, int route, int back, int loaded);
void target_021e6ec4(CenterScene *scene);                          /* the transfer is complete: the carrier arrives */
int target_021fafc0(CenterScene *scene);                           /* 1: it has arrived */
void target_021faf08(CenterScene *scene, SceneCallback done);      /* hides it, then `done` */
void target_021fb6cc(CenterScene *scene);                          /* puts the room back */

/* ---- Texts, prompts and buttons ---- */
void target_021fc71c(CenterScene *scene, const char *text, int unknown); /* the worker's speech on the top screen */
void target_021fcb2c(CenterScene *scene, const char *text, void *control, BgLayer *window); /* sizes a prompt window */
MenuSprite *target_021fc8ec(CenterScene *scene, int carrier);      /* shows figures in the window, enum CenterCarrier */
const char *target_02202524(CenterScene *scene, int kind);         /* title of the product chosen; 0 none */
void target_0220185c(CenterScene *scene, int button, int shown, int now); /* a footer button; `now`: without moving */
void target_0220193c(CenterScene *scene);                          /* hides them all */
void target_02201bec(CenterScene *scene, int shown, int unknown);  /* the wireless strength mark */
void target_02201a5c(CenterScene *scene, void *sprite, int state, int sound); /* a card's animation */
void target_022025a8(CenterScene *scene, int style);               /* the red frames' pictures */
void target_02201b00(CenterScene *scene, MenuSprite *sprite, SceneCallback reset); /* moves the red frame: `reset` clears the old card */
void target_02201c10(CenterScene *scene, int mark, MenuSprite *card, int wfc); /* the DS mark on a card */
void target_02201974(CenterScene *scene, const char *text, int x, int y, int flags, int color); /* draws into text28BD8 */

/* ---- The shelf ---- */
void target_021fcbf4(CenterScene *scene, int enter, int own, int kind, int slot); /* loads and shows the shelf */
void target_021fce78(CenterScene *scene, int kind, int sound, int locked); /* the tabs Games, Records, Comics */
void target_02201e48(CenterScene *scene, int open, int now, int source);  /* the chosen product's case */
void target_02201cac(CenterScene *scene, int shown, int now);      /* the book button above the shelf */
void target_021fce5c(CenterScene *scene);
#ifdef __cplusplus
}
#endif
#endif
