/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPlaySession ov020_021e32fc_usa_SetupSceneObjects
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define LoadPaletteResourceAt target_02007a24
#define SetSceneLayerParams target_02008ddc
#define LoadObjPaletteSlot target_020086c4
#define SetSpriteAnimationIndex target_0200aa2c
#define FillTilemapRange target_02008e20
#define SetupBgWithResource target_02008fc8
#define AttachSpriteWidgetToVector target_020114b0
#define StartPlayRound target_021e3cc0
#define QueueCanvasToVram target_01ff87cc
#define CopyBufferRange target_01ff87e8
#define SetWidgetSpritePriority target_0200a90c
#define SetWidgetListVisibility target_020116a4
#define SelectNextRoundEntry target_021e4e28
#define SetSceneTimerFields target_021e089c
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The widget lists' virtual slot 9 (UpdateWidgetAndChildren in the base
 * vtable), called here on each list. */
struct PlayListClass {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void reset();
};
/* The scene with its two base classes, to convert a scene pointer to its
 * control (+0x38) the way C++ does, with a null check. */
struct PlaySceneData : MicrogamePlayScene { unsigned char data[0x34]; };
struct PlayControlBase { unsigned char first; };
struct PlaySceneObject : PlaySceneData, PlayControlBase {};
#define PLAY_CONTROL(scene) ((unsigned char *)static_cast<PlayControlBase *>((PlaySceneObject *)(scene)))

/* The button tables of the pause menu and the score panel (see
 * __sinit_ov020_021e773c). */
#define gPauseMenuInfos target_021e7a94
#define gScoreButtonInfos target_021e790c

extern "C" {
extern unsigned char gPauseMenuInfos[], gScoreButtonInfos[];
void LoadPaletteResourceAt(PaletteBuffer *, int, unsigned char *resource);
void QueueCanvasToVram(CanvasSurface *, int, int);
void CopyBufferRange(CanvasSurface *, int, int, int);
void SetSceneLayerParams(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
void SetupBgWithResource(BgLayer *, int, unsigned char *, int, int);
void LoadObjPaletteSlot(int, int);
int AttachChildToVector_02010eb0(PlayList *list, void *child);
void SetSpriteAnimParams(void *widget, int palette, int characters, int);
void SetSpriteAnimationIndex(unsigned char *image, int animation);
void SetWidgetSpritePriority(unsigned char *image);
void SetControlVisibility(void *, int);
void SetWidgetListVisibility(PlayList *, int);
void AttachSpriteWidgetToVector(PlayList *list, PlayWidget *widgets, unsigned char *infos, int count,
                                unsigned char *receiver, int palette, int characters, int);
void SelectNextRoundEntry(PlayRoundList *);
void SetSceneTimerFields(MicrogameRuntime *, int tempo);
void StartPlayRound(MicrogamePlay *);
}

/* Puts PLAY_WIDGET_PALETTE into the attributes of an array element. Written
 * at the widget's byte offset: the field form compiles differently for the
 * array elements (the single widgets below use it). */
#define SET_PALETTE(widget) \
    (*(unsigned short *)((unsigned char *)(widget) + OFFSET_OF(PlayWidget, attributes)) = \
         (unsigned short)((*(unsigned short *)((unsigned char *)(widget) + OFFSET_OF(PlayWidget, attributes)) & ~PLAY_WIDGET_PALETTE_MASK) | \
                          PLAY_WIDGET_PALETTE))

/* The sprite animation of the countdown's "3" (UpdateSceneSequence shows
 * 3, 4, 5), the command text, widgets2D04 and the pause button. */
#define COUNTDOWN_ANIMATION 3
#define COMMAND_TEXT_ANIMATION 1
#define WIDGETS_2D04_ANIMATION 15
#define PAUSE_BUTTON_ANIMATION 13
/* The last argument of SetSpriteAnimParams. */
#define SPRITE_PARAM 0x200
#define TEXT_SPRITE_PARAM 0x280
/* ScreenSettings values in play. */
#define PLAY_LAYERS (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ)

/* Sets the session up and starts the first round: lives at gPlayMaxLives,
 * no new high score; the screens' layers, scroll and other settings for
 * play; the BG and OBJ palettes and the BG canvas on both screens; the
 * widget lists reset, with the display's 15 objects, widget27DC, the
 * countdown and the command text attached to the step list; widgets2D04,
 * the pause button (press: PLAY_STEP_PAUSE_BUTTON), the pause menu and the
 * score panel with its labels built and hidden (in PLAY_MODE_SETS_TO_BOSS
 * the pause menu has only the continue button, centred). Then picks the
 * first microgame, gives the runtime the tempo, calls virtual slot 46 and
 * StartPlayRound. Called at the end of the intro steps, and as
 * startIntro and onSessionStart in ov020's own vtable. */
extern "C" void StartPlaySession(MicrogamePlay *play) {
    int i;
    ScreenSettings *screens = gScreens;

    play->lives = gPlayMaxLives;
    play->newHighScore = 0;
    screens[SCREEN_MAIN].layers = PLAY_LAYERS;
    screens[SCREEN_SUB].layers = PLAY_LAYERS;
    screens[SCREEN_MAIN].unknown64 = 0;
    screens[SCREEN_SUB].unknown64 = 0;
    screens[SCREEN_MAIN].unknown6C = 0;
    screens[SCREEN_SUB].unknown6C = 0;
    screens[SCREEN_MAIN].unknown48 = 4;
    screens[SCREEN_SUB].unknown48 = 4;
    screens[SCREEN_MAIN].unknown60 = 6;
    screens[SCREEN_SUB].unknown60 = 6;
    screens[SCREEN_MAIN].bgScroll[0][0] = 0;
    screens[SCREEN_MAIN].bgScroll[0][1] = 0;
    screens[SCREEN_SUB].bgScroll[0][0] = 0;
    screens[SCREEN_SUB].bgScroll[0][1] = 0;
    screens[SCREEN_MAIN].bgScroll[2][0] = 0;
    screens[SCREEN_MAIN].bgScroll[2][1] = 0;
    screens[SCREEN_SUB].bgScroll[2][0] = 0;
    screens[SCREEN_SUB].bgScroll[2][1] = 0;
    LoadPaletteResourceAt(gPalettes, 0x120, play->resources[0]);
    LoadPaletteResourceAt(&gSubBgPalette, 0x120, play->resources[0]);
    LoadPaletteResourceAt(&gMainObjPalette, 0x120, play->resources[1]);
    LoadPaletteResourceAt(&gSubObjPalette, 0x120, play->resources[1]);
    if (gPlayMode == PLAY_MODE_SETS || gPlayMode == PLAY_MODE_SETS_TO_BOSS) {
        switch (gPlayRoundRule) {
        case 0: case 1: case 2: case 3: case 4:
            QueueCanvasToVram(&play->surfaces[2], GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
            break;
        }
    }
    CopyBufferRange(&play->surfaces[3], GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, 0, 0x10000);
    SetSceneLayerParams(gBgLayers, 1, 0);
    SetSceneLayerParams(&gMainBg2, 1, 0);
    SetSceneLayerParams(&gSubBg0, 1, 0);
    SetSceneLayerParams(&gSubBg2, 1, 0);
    SetupBgWithResource(gBgLayers, 0, play->bgResources[2], 0x780, 0x600);
    SetupBgWithResource(&gSubBg0, 0, play->bgResources[2], 0x180, 0x600);
    FillTilemapRange(&gMainBg2, 0);
    FillTilemapRange(&gSubBg2, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[2].visible = 1;
    gBgLayers[3].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[6].visible = 1;
    gBgLayers[7].visible = 1;
    gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = 0;
    gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = 0;
    LoadObjPaletteSlot(0x16, 0);
    LoadObjPaletteSlot(0x17, 0);
    LoadObjPaletteSlot(0x26, 0);
    LoadObjPaletteSlot(0x27, 0);
    ((PlayListClass *)&play->stepList)->reset();
    ((PlayListClass *)&play->pauseMenu)->reset();
    ((PlayListClass *)&play->gameOverPanel)->reset();
    ((PlayListClass *)&play->scorePanel)->reset();
    ((PlayListClass *)&play->list2C2C)->reset();
    ((PlayListClass *)&play->list262C)->reset();
    play->stepList.receiver = PLAY_CONTROL(play);
    for (int i = PLAY_DISPLAY_OBJECT_COUNT - 1; i >= 0; i--)
        AttachChildToVector_02010eb0(&play->stepList,
                                     play->display + PLAY_DISPLAY_OBJECTS + i * PLAY_DISPLAY_OBJECT_SIZE);
    AttachChildToVector_02010eb0(&play->stepList, &play->widget27DC);
    AttachChildToVector_02010eb0(&play->stepList, &play->countdown);
    AttachChildToVector_02010eb0(&play->stepList, &play->commandText);

    SetSpriteAnimParams(&play->widget27DC, play->sprites[PLAY_SPRITES_SCENE].palette,
                        play->sprites[PLAY_SPRITES_SCENE].characters, SPRITE_PARAM);
    play->widget27DC.x = 0x80;
    play->widget27DC.y = 0xc0;
    play->widget27DC.attributes =
        (unsigned short)((play->widget27DC.attributes & ~PLAY_WIDGET_PALETTE_MASK) | PLAY_WIDGET_PALETTE);
    play->widget27DC.imageF4 = 0;

    SetSpriteAnimParams(&play->countdown, play->sprites[PLAY_SPRITES_SCENE].palette,
                        play->sprites[PLAY_SPRITES_SCENE].characters, SPRITE_PARAM);
    SetSpriteAnimationIndex(play->countdown.image, COUNTDOWN_ANIMATION);
    play->countdown.attributes =
        (unsigned short)((play->countdown.attributes & ~PLAY_WIDGET_PALETTE_MASK) | PLAY_WIDGET_PALETTE);
    play->countdown.x = 0x10;
    play->countdown.y = 0x9a;
    SetControlVisibility(&play->countdown, 0);

    SetSpriteAnimParams(&play->commandText, play->sprites[PLAY_SPRITES_TEXT].palette,
                        play->sprites[PLAY_SPRITES_TEXT].characters, TEXT_SPRITE_PARAM);
    SetSpriteAnimationIndex(play->commandText.image, COMMAND_TEXT_ANIMATION);
    play->commandText.scaled = 1;
    SetWidgetSpritePriority(play->commandText.image);
    play->commandText.attributes =
        (unsigned short)((play->commandText.attributes & ~PLAY_WIDGET_PALETTE_MASK) | PLAY_WIDGET_PALETTE);
    play->commandText.x = 0x80;
    play->commandText.y = 0x60;

    play->commandText.receiver = PLAY_CONTROL(play);
    play->commandText.step = gNoCallback;
    for (i = 0; i < 40; i++) {
        SetSpriteAnimParams(&play->widgets2D04[i], play->sprites[PLAY_SPRITES_SCENE].palette,
                            play->sprites[PLAY_SPRITES_SCENE].characters, SPRITE_PARAM);
        /* The image as a byte offset of the widget: `.image` compiles
         * differently here. */
        SetSpriteAnimationIndex((unsigned char *)&play->widgets2D04[i] + OFFSET_OF(PlayWidget, image), WIDGETS_2D04_ANIMATION);
        SET_PALETTE(&play->widgets2D04[i]);
        play->widgets2D04[i].id = (unsigned char)i;
        play->widgets2D04[i].receiver = PLAY_CONTROL(play);
        AttachChildToVector_02010eb0(&play->list2C2C, &play->widgets2D04[i]);
    }
    play->list2C2C.receiver = PLAY_CONTROL(play);
    SetWidgetListVisibility(&play->list2C2C, 0);

    SetSpriteAnimParams(&play->pauseButton, play->sprites[PLAY_SPRITES_SCENE].palette,
                        play->sprites[PLAY_SPRITES_SCENE].characters, SPRITE_PARAM);
    SetSpriteAnimationIndex(play->pauseButton.image, PAUSE_BUTTON_ANIMATION);
    play->pauseButton.attributes =
        (unsigned short)((play->pauseButton.attributes & ~PLAY_WIDGET_PALETTE_MASK) | PLAY_WIDGET_PALETTE);
    play->pauseButton.x = 0xe3;
    play->pauseButton.y = 0xe;
    play->pauseButton.touchWidth = 0x18;
    play->pauseButton.touchHeight = 8;
    play->pauseButton.receiver = PLAY_CONTROL(play);
    PLAY_SET_CALLBACK(play->pauseButton.press, PLAY_STEP_PAUSE_BUTTON);
    SetControlVisibility(&play->pauseButton, 0);

    AttachSpriteWidgetToVector(&play->pauseMenu, play->pauseMenuItems, gPauseMenuInfos, 3,
                               PLAY_CONTROL(play), play->sprites[PLAY_SPRITES_SCENE].palette,
                               play->sprites[PLAY_SPRITES_SCENE].characters, SPRITE_PARAM);
    AttachSpriteWidgetToVector(&play->scorePanel, play->scoreButtons, gScoreButtonInfos, 2,
                               PLAY_CONTROL(play), play->sprites[PLAY_SPRITES_SCENE].palette,
                               play->sprites[PLAY_SPRITES_SCENE].characters, SPRITE_PARAM);
    if (gPlayMode == PLAY_MODE_SETS_TO_BOSS) {
        SetControlVisibility(&play->pauseMenuItems[2], 0);
        play->pauseMenuItems[1].x = 0x80;
    }
    SetControlVisibility(&play->gameOverPanel, 0);
    play->gameOverPanel.receiver = PLAY_CONTROL(play);
    for (i = 0; i < 3; i++)
        SET_PALETTE(&play->pauseMenuItems[i]);
    for (i = 0; i < 2; i++)
        SET_PALETTE(&play->scoreButtons[i]);
    SetControlVisibility(&play->pauseMenu, 0);
    SetControlVisibility(&play->scorePanel, 0);
    play->scorePanel.receiver = PLAY_CONTROL(play);

    play->labels[PLAY_LABEL_TITLE].x = 8;
    play->labels[PLAY_LABEL_TITLE].y = 0x18;
    play->labels[PLAY_LABEL_SUBTITLE].x = 0xf8;
    play->labels[PLAY_LABEL_SUBTITLE].y = 0xb0;
    play->labels[PLAY_LABEL_SCORE_HEADING].highlighted = 1;
    play->labels[PLAY_LABEL_SCORE_HEADING].x = 0x80;
    play->labels[PLAY_LABEL_SCORE_HEADING].y = 0x38;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_SCORE_HEADING]);
    play->labels[PLAY_LABEL_7].x = 0x8f;
    play->labels[PLAY_LABEL_7].y = 0x6e;
    play->labels[PLAY_LABEL_7].highlighted = 1;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_7]);
    play->labels[PLAY_LABEL_SCORE].x = 0x90;
    play->labels[PLAY_LABEL_SCORE].y = 0x6f;
    play->labels[PLAY_LABEL_SCORE].highlighted = 1;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_SCORE]);
    play->labels[PLAY_LABEL_BEST_HEADING].highlighted = 1;
    play->labels[PLAY_LABEL_BEST_HEADING].x = 0x80;
    play->labels[PLAY_LABEL_BEST_HEADING].y = 0x1e;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_BEST_HEADING]);
    play->labels[PLAY_LABEL_RANK_1].x = 0x80;
    play->labels[PLAY_LABEL_RANK_1].y = 0x50;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_RANK_1]);
    play->labels[PLAY_LABEL_RANK_2].x = 0x80;
    play->labels[PLAY_LABEL_RANK_2].y = 0x6e;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_RANK_2]);
    play->labels[PLAY_LABEL_RANK_3].x = 0x80;
    play->labels[PLAY_LABEL_RANK_3].y = 0x8c;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_RANK_3]);
    play->labels[PLAY_LABEL_BEST_1].x = 0x94;
    play->labels[PLAY_LABEL_BEST_1].y = 0x51;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_BEST_1]);
    play->labels[PLAY_LABEL_BEST_2].x = 0x94;
    play->labels[PLAY_LABEL_BEST_2].y = 0x6f;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_BEST_2]);
    play->labels[PLAY_LABEL_BEST_3].x = 0x94;
    play->labels[PLAY_LABEL_BEST_3].y = 0x8d;
    AttachChildToVector_02010eb0(&play->scorePanel, &play->labels[PLAY_LABEL_BEST_3]);

    play->fade.receiver = PLAY_CONTROL(play);
    play->fade.flag21 = 1;
    SelectNextRoundEntry(&play->rounds);
    SetSceneTimerFields(&play->runtime, gPlayTempo);
    ((PlaySceneObject *)play)->slot46();
    StartPlayRound(play);
}
