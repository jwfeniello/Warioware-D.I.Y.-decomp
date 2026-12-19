/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayRoundIntro ov020_021e11f0_usa_embedded_dispatch
#define gScreens target_020c94f4
#define gPlayGame target_021a2c54
#define gSaveWorkBuffer target_021a5d24
#define gSaveManager target_021a2d24
#define _s32_div_f target_020b3f68
#define GetPaletteIndexForTarget target_02007eb0
#define SetupSpriteWithResource target_02007a40
#define SetControlVisibility target_0200ea20
#define gPlayMode target_021a2c38
#define gSubBg3 target_021a0b5c
#define gSaveManagerHigh target_021cad24
#define WakeThreadLocked target_020934dc
#define QueueCanvasToVram target_01ff87cc
#define PlaySoundIfEnabled target_02005b84
#define SetTilemapFormatAndSize target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define AddDisplayChild target_02010eb0
#define LoadPlayRoundGame target_021e490c
#define gBgLayers target_021a0ad0
#define gTouchInput target_020c97d8
#define gSound target_020ca010
#define OS_CreateThread target_02093140
#define OS_IsThreadTerminated target_02093410
#define WakeThreadIfNotDone target_020933e0
#define IsTouchPanelTouched target_021e1980
#define ShowsRoundButtons target_021e4c80
#define GetItemStatus target_0202a48c
#define SetItemStatus target_0202a478
#define SetItemObtainedDay target_0202a688
#define CallChildVirtual24 target_01ffae74
#define StopSoundEffect target_02005bb0
#define ClearSoundHeap target_02006014
#define SetSpriteAnimationIndex target_0200aa2c
#define QueueMicrogameBackground target_020343f4
#define QueueObjectTiles target_02034408
#define SetPlayMusicTempo target_021e41c4
#define gPlaySteps target_021e77e0
#define gPlayTempo target_020c0b70
#define gPlaySet target_021a2c78
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef signed char s8;
typedef unsigned long long u64;
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern "C" {
extern BgLayer gSubBg3;   /* gBgLayers[7], sub BG3 */
extern u8 gSaveWorkBuffer[];      /* SaveManager.workBuffers[0] */
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
extern u8 gTouchInput[], gSound[];
}
/* _s32_div_f returns the quotient in r0 and the remainder in r1;
 * target_020b3f68_pair is the same routine declared to return both, and
 * SECOND_REG takes the remainder. */
extern "C" {
u64 target_020b3f68_pair(...);
s32 _s32_div_f(...);
s32 GetPaletteIndexForTarget(s32 target);
s32 OS_CreateThread(u8 *thread, void (*entry)(MicrogamePlay *), void *arg, u8 *stackTop, s32 stackSize, s32 priority);
s32 OS_IsThreadTerminated(u8 *thread);
s32 WakeThreadIfNotDone(u8 *thread);
s32 WakeThreadLocked(u8 *thread);
s32 IsTouchPanelTouched(u8 *touch);
s32 ShowsRoundButtons();
u8 GetItemStatus(SaveManager *, s32 kind, s32 item);
void SetItemStatus(SaveManager *, s32 kind, s32 item, s32 status);
void SetItemObtainedDay(SaveManager *, s32 kind, s32 item, s32 day);   /* sets obtainedDay */
void QueueCanvasToVram(u8 *canvas, s32 target, s32 offset);
void CallChildVirtual24(u8 *runtime);
void PlaySoundIfEnabled(u8 *sound, s32 number);
void StopSoundEffect(u8 *sound, s32 frames);
void ClearSoundHeap(u8 *sound, s32 slot);
void SetupSpriteWithResource(void *palette, s32 offset, u8 *source, s32 sourceOffset, s32 bytes);
void SetTilemapFormatAndSize(BgLayer *, s32, s32);
void FillTilemapRange(BgLayer *, u32);
void LoadTileResourceAt(BgLayer *, s32, u8 *tilemap);
void SetSpriteAnimationIndex(u8 *image, s32 animation);
void SetControlVisibility(...);
void AddDisplayChild(u8 *list, u8 *child);
void QueueMicrogameBackground(u8 *display);
void QueueObjectTiles(u8 *display, s32 target);
void SetPlayMusicTempo(MicrogamePlay *);
void LoadPlayRoundGame(MicrogamePlay *);
}

/* The address of a member, computed from a byte pointer (&play->member
 * compiles differently). */
#define AT(member) ((u8 *)play + OFFSET_OF(MicrogamePlay, member))
/* Byte +0x1184 of the display: cleared for an untimed game of the set with
 * music cues, set otherwise; meaning unknown. */
#define DISPLAY_1184 (*(s8 *)(AT(display) + 0x1184))
/* An animation's time per frame (image + 0x34, 20.12; RecordSprite.animationSpeed
 * in wwdiy/record_player.h). */
#define IMAGE_SPEED(image) (*(s32 *)((image) + 0x34))
/* Music cues of the PLAY_SET_MUSIC_CUES set (see StepPlayMicrogame): 13 games
 * of 4 sequences for each of the two music players. */
#define MUSIC_CUE_GAMES 13
#define MUSIC_CUE_PLAY 0x182
#define MUSIC_CUE_PLAY2 0x20E
/* The round buttons jump up one after another, 10 ticks apart from tick 30. */
#define ROUND_BUTTON_START 30
#define ROUND_BUTTON_DELAY 10
/* The phases of the intro, in ticks; the next are PLAY_COMMAND_ZOOM_TICKS
 * and PLAY_INTRO_TICKS. */
#define INTRO_SCORE_TICKS 15
#define INTRO_LOAD_TICKS 60
#define PALETTE(index) ((void *) ((0xC * (index)) + (s32) gPalettes))
/* play->time, previousTime, rounds.selectedId and runtime.untimed, the same
 * way. */
#define SELECTED_ID (*(s32 *)AT(rounds.selectedId))
#define UNTIMED (*(u8 *)AT(runtime.untimed))
#define COMMAND_STEP (*(s32 *)((u8 *)gPlaySteps + PLAY_STEP_COMMAND * 8)) /* .words[0] */
#define PLAY_TIME (*(s32 *)AT(time))
#define PLAY_PREVIOUS_TIME (*(s32 *)AT(previousTime))
/* The virtual slots of a widget list; slot 16 takes a child (the labels
 * are attached again later, so it probably detaches it). */
struct PlayListMethods {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual s32 removeChild(u8 *child);
};
#define STEP_LIST ((PlayListMethods *)AT(stepList))
/* Step PLAY_STEP_ROUND_INTRO (set by StartPlayRound): the first
 * PLAY_INTRO_TICKS of a round, before the microgame starts. Advances the
 * round's time at the play tempo and runs updateRoundStart; in
 * PLAY_MODE_SINGLE a touch skips to the next phase. The round buttons, if
 * the session shows them, jump up one after another. Then, when the time
 * passes
 * - 15 ticks: shows the new score, takes the title and subtitle off, picks
 *   the creation that will be played (gPlayGame) and starts the thread that
 *   loads it (LoadPlayRoundGame);
 * - PLAY_COMMAND_ZOOM_TICKS: waits for the thread, puts the labels back and
 *   sends the game's graphics to VRAM;
 * - PLAY_INTRO_TICKS: starts the microgame: widget27DC (probably the timer, a
 *   long or a short picture; hidden for an untimed game), the frame in the
 *   creation's two colours, the set's music cue, onCommand, and
 *   PLAY_STEP_COMMAND as the next step. A built-in game with status
 *   ITEM_ARRIVED (new from UpdateDailyRecords) becomes ITEM_OBTAINED, dated
 *   today: playing it once puts it on the shelf.
 * Draft: not matching yet. */
extern "C" void StepPlayRoundIntro(MicrogamePlay *play) {
    s32 stepAdjust;
    s32 stepFunction;
    s16 animation;
    s32 previous;
    s32 mainPalette;
    s32 mainPalette2;
    s32 subPalette;
    s32 objPalette;
    s32 ticks;
    s32 height;
    s32 before;
    s32 offset;
    s32 item;
    s32 adjust;
    s32 time;
    s32 mainLayers;
    s32 cue;
    s32 subLayers;
    s32 colorIndex;
    s32 visible;
    s32 inAir;
    s32 hideIndex;
    s32 index;
    u8 flags;
    u8 color;
    u8 logoColor;
    MenuSprite *button;

    if (play->paused != 0) {
        ((MicrogamePlayScene *)play)->whilePaused();
        return;
    }
    PLAY_PREVIOUS_TIME = PLAY_TIME;
    PLAY_TIME += _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
    if ((gPlayMode == PLAY_MODE_SINGLE) && (IsTouchPanelTouched(gTouchInput) != 0)) {
        previous = PLAY_PREVIOUS_TIME;
        if (previous < INTRO_SCORE_TICKS * PLAY_TICK) {
            PLAY_TIME = INTRO_SCORE_TICKS * PLAY_TICK;
        } else if (previous < INTRO_LOAD_TICKS * PLAY_TICK) {
            PLAY_TIME = INTRO_LOAD_TICKS * PLAY_TICK;
        } else if (previous < PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK) {
            PLAY_TIME = PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK;
        } else {
            PLAY_TIME = PLAY_INTRO_TICKS * PLAY_TICK;
            StopSoundEffect(AT(music), 0);
        }
    }
    time = PLAY_TIME;
    ((MicrogamePlayScene *)play)->updateRoundStart(time);
    if (ShowsRoundButtons() != 0) {
        for (index = 0; index < 8;) {
            ticks = ((time / PLAY_TICK) - ROUND_BUTTON_START) - (index * ROUND_BUTTON_DELAY);
            offset = index * PLAY_BUTTON_SIZE;
            height = _s32_div_f(ticks * ticks, 10) + 56;
            button = (MenuSprite *)(AT(roundButtons) + offset);
            flags = button->pad40[0];
            if (height <= 110) {
                inAir = 1;
            } else {
                inAir = 0;
            }
            index += 1;
            button->pad40[0] = ((flags & ~1) | (inAir & 1));
            *(s16 *)((u8 *)play + offset + OFFSET_OF(MicrogamePlay, roundButtons[0].widget.y)) = (s16) height;
        }
    }
    before = PLAY_PREVIOUS_TIME;
    if ((before < INTRO_SCORE_TICKS * PLAY_TICK) && (PLAY_TIME >= INTRO_SCORE_TICKS * PLAY_TICK)) {
        ((MicrogamePlayScene *)play)->showScore();
        STEP_LIST->removeChild(AT(labels[PLAY_LABEL_TITLE]));
        STEP_LIST->removeChild(AT(labels[PLAY_LABEL_SUBTITLE]));
        switch (gPlayMode) {
        default:
            break;
        case PLAY_MODE_TEMPO_RISE:
        case PLAY_MODE_SINGLE:
        case PLAY_MODE_THREE:
        case PLAY_MODE_UNTIL_WON:
        case PLAY_MODE_7:
        case PLAY_MODE_11:
            gPlayGame = (u8 *)gSaveManagerHigh.writeRecord;
            break;
        case PLAY_MODE_SETS:
        case PLAY_MODE_SETS_TO_BOSS:
            gPlayGame = gSaveWorkBuffer;
            break;
        case PLAY_MODE_SLOT_8:
            gPlayGame = gSaveWorkBuffer;
            break;
        case PLAY_MODE_SLOT_9:
            gPlayGame = gSaveWorkBuffer;
            break;
        case PLAY_MODE_PLAYLIST:
            gPlayGame = gSaveWorkBuffer;
            break;
        }
        if ((gPlayMode == PLAY_MODE_SETS) && (gPlaySet == PLAY_SET_MUSIC_CUES)) {
            ClearSoundHeap(gSound, (SECOND_REG(target_020b3f68_pair(play->gamesInLevel, MUSIC_CUE_GAMES)) & 1) + 1);
        }
        OS_CreateThread(AT(thread), LoadPlayRoundGame, play, (u8 *)play + sizeof(MicrogamePlay), 0x1000, 0x12);
        WakeThreadLocked(AT(thread));
    } else if ((before >= INTRO_LOAD_TICKS * PLAY_TICK || PLAY_TIME < INTRO_LOAD_TICKS * PLAY_TICK)
               && before < PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK && PLAY_TIME >= PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK) {
        if (OS_IsThreadTerminated(AT(thread)) == 0) {
            WakeThreadLocked(AT(thread));
            WakeThreadIfNotDone(AT(thread));
        }
        AddDisplayChild(AT(stepList), AT(labels[PLAY_LABEL_TITLE]));
        AddDisplayChild(AT(stepList), AT(labels[PLAY_LABEL_SUBTITLE]));
        QueueMicrogameBackground(AT(display));
        QueueObjectTiles(AT(display), 0x18);
    }
    if (PLAY_TIME >= PLAY_INTRO_TICKS * PLAY_TICK) {
        for (hideIndex = 0; hideIndex < 8; hideIndex++) {
            SetControlVisibility((void *) (hideIndex * PLAY_BUTTON_SIZE + (s32) AT(roundButtons)), 0);
        }
        play->runtime.paused = 0;
        if (gPlayGame[GAME_LENGTH_SETTING] == 1) {
            animation = 2;
        } else {
            animation = 1;
        }
        SetSpriteAnimationIndex(AT(widget27DC.image), animation);
        IMAGE_SPEED(AT(widget27DC.image)) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
        visible = UNTIMED == 0;
        SetControlVisibility(AT(widget27DC), visible);
        adjust = gPlaySteps[PLAY_STEP_COMMAND].words[1] - PLAY_CALLBACK_ADJUST;
        play->stepList.step.words[0] = COMMAND_STEP;
        stepFunction = COMMAND_STEP;
        stepAdjust = adjust;
        play->stepList.step.words[1] = adjust;
        SetControlVisibility(AT(labels[PLAY_LABEL_TITLE]), 1, stepFunction, stepAdjust);
        SetControlVisibility(AT(labels[PLAY_LABEL_SUBTITLE]), 1);
        gScreens[0].unknown60 = 6;
        gScreens[1].unknown60 = 6;
        gScreens[0].unknown64 = 2;
        gScreens[1].unknown64 = 2;
        gScreens[0].unknown6C = 0;
        gScreens[1].unknown6C = 0;
        *(s32 *)gScreens[0].pad70 = 3;
        *(s32 *)gScreens[1].pad70 = 3;
        mainLayers = gScreens[0].layers | SCREEN_LAYER_BG0;
        gScreens[0].layers = mainLayers;
        subLayers = gScreens[1].layers | SCREEN_LAYER_BG0;
        gScreens[1].layers = subLayers;
        gScreens[0].layers = mainLayers | SCREEN_LAYER_BG0;
        gScreens[1].layers = subLayers | SCREEN_LAYER_BG0;
        QueueCanvasToVram(AT(surfaces[0]), 0x14, 0);
        QueueCanvasToVram(AT(surfaces[1]), 0x24, 0);
        LoadTileResourceAt(gBgLayers, 0, AT(bgResources[0]));
        LoadTileResourceAt(&gSubBg0, 0, AT(bgResources[1]));
        SetTilemapFormatAndSize(&gMainBg3, 1, 0);
        SetTilemapFormatAndSize(&gSubBg3, 1, 0);
        FillTilemapRange(&gMainBg3, 0U);
        FillTilemapRange(&gSubBg3, 0U);
        CallChildVirtual24(AT(runtime));
        color = ((CreationHeader *)gPlayGame)->color;
        logoColor = ((CreationHeader *)gPlayGame)->logoColor;
        mainPalette = GetPaletteIndexForTarget(0x14);
        SetupSpriteWithResource(PALETTE(mainPalette), 0x180, AT(resources[2]), logoColor << 5, 0x12);
        mainPalette2 = GetPaletteIndexForTarget(0x14);
        colorIndex = color * 0x10;
        SetupSpriteWithResource(PALETTE(mainPalette2), 0x192, AT(resources[2]), (colorIndex + 9) * 2, 0xE);
        subPalette = GetPaletteIndexForTarget(0x24);
        SetupSpriteWithResource(PALETTE(subPalette), 0x180, AT(resources[3]), color << 5, 0x20);
        objPalette = GetPaletteIndexForTarget(0x28);
        SetupSpriteWithResource(PALETTE(objPalette), 0x1E2, AT(resources[4]), (colorIndex + 1) * 2, 8);
        DISPLAY_1184 = 1;
        if ((gPlayMode == PLAY_MODE_SETS) && (gPlaySet == PLAY_SET_MUSIC_CUES)) {
            cue = SECOND_REG(target_020b3f68_pair(play->gamesInLevel - 1, MUSIC_CUE_GAMES)) * 4;
            PlaySoundIfEnabled(AT(music), cue + MUSIC_CUE_PLAY);
            PlaySoundIfEnabled(AT(music2), cue + MUSIC_CUE_PLAY2);
            SetPlayMusicTempo(play);
            if (UNTIMED == 0) {
                DISPLAY_1184 = 0;
            }
        }
        ((MicrogamePlayScene *)play)->onCommand();
        if ((play->rounds.selectedKind == PLAY_ROUND_BUILTIN) && (GetItemStatus(&gSaveManager, SAVE_KIND_GAME, SELECTED_ID) == ITEM_ARRIVED)) {
            SetItemStatus(&gSaveManager, SAVE_KIND_GAME, SELECTED_ID, ITEM_OBTAINED);
            gSaveManagerHigh.dirty = 1;
            item = SELECTED_ID;
            if (item < SAVE_ITEMS) {
                SetItemObtainedDay(&gSaveManager, SAVE_KIND_GAME, item, (s16) gSaveManager.record.saveDay);
            }
        }
    }
}