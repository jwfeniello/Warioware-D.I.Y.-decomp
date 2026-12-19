/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_IsIntroDone ov025_021e9838_usa_UpdateIntroSequence
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define ClearMotion target_0200d814
#define CopyTilemapRectangle target_0200906c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define SetSpriteAnimationIndex target_0200aa2c
#define PushAnimationKeyframe target_0200d7bc
#define LoadSceneBackgroundCharData target_02008a28
#define UpdateSpriteImageMatrix target_0200a90c
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define StartInterpolationReversed target_0200c558
#define gPalettes target_021a0a6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible);
int _s32_div_f(int, int);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                             int curve);
void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                           int curve, int flags, int sound);
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
void LoadSceneBackgroundCharData(int target, const void *chars, int, int);
void CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                          int sourceX, int sourceY);
void SetSpriteAnimationIndex(SpriteImage *image, int animation);
void UpdateSpriteImageMatrix(SpriteImage *image);
void PlaySoundIfEnabled(unsigned char *player, int sound);
void PlaySoundEffect(unsigned char *handle, int sound);
int StartInterpolationReversed(int time, int start, int end, int from, int to);
}

/* Not byte-matched yet. */
/* introDone (slot 45): the intro, like an old console being switched on.
 * A black screen, white from tick 10 and a garbled title for a moment after
 * tick 60; then the title board "SUPER 9-VOLT" over the street. The
 * skateboard rolls in, 9-Volt runs after it (ticks 166 to 205), leaps on and
 * rides on the spot. From tick 181 "GAME START!!" is shown, with the bridge
 * music; from 331 to 420 the street scrolls away from the title. */
extern "C" int NineVoltStage_IsIntroDone(NineVoltStage *stage, int time)
{
    int tick = time >> 12;
    int i;

    if (stage->introStep == 0 && tick > 61) {
        WidgetMotion *motion;
        stage->introStep = 1;
        LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltStreetPalette, 0);
        LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltStreetPalette, 0);
        LoadTileResourceAt(&gMainBg2, 0, &stage->skyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->skySub);
        LoadSceneBackgroundCharData(STAGE_BOTH_BG2, gNineVoltStreetChars, 0, 1);

        motion = &stage->nineVolt.motion;
        stage->nineVolt.x = 0;
        stage->nineVolt.y = 0;
        ClearMotion(motion);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(120), NINE_VOLT_ANIM_KEEP, -32, -32,
                                MOTION_CURVE_HOLD);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(166), NINE_VOLT_ANIM_RUN, -22, 127,
                                MOTION_CURVE_LINEAR);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(205), NINE_VOLT_ANIM_RUN, 112, 127,
                                MOTION_CURVE_LINEAR);
        PushAnimationKeyframe(motion, NINE_VOLT_TICKS_CALL(206), NINE_VOLT_ANIM_LEAP, 110, 125,
                              MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_JUMP);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(220), NINE_VOLT_ANIM_LEAP, 115, 69,
                                MOTION_CURVE_EASE_OUT);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(225), NINE_VOLT_ANIM_LEAP, 115, 69,
                                MOTION_CURVE_EASE_IN);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(235), NINE_VOLT_ANIM_LEAP, 120, 125,
                                MOTION_CURVE_EASE_IN);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(236), NINE_VOLT_ANIM_RIDE, 120, 125,
                                MOTION_CURVE_EASE_IN);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(255), NINE_VOLT_ANIM_RIDE, 120, 125,
                                MOTION_CURVE_EASE_IN);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(256), NINE_VOLT_ANIM_PUSH, 120, 125,
                                MOTION_CURVE_EASE_IN);
        stage->nineVolt.motion.control.loop = 0;
        SetControlVisibility(&stage->nineVolt, 1);

        motion = &stage->board.motion;
        stage->board.x = 0;
        stage->board.y = 0;
        ClearMotion(motion);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(120), NINE_VOLT_ANIM_BOARD, -22, 125,
                                MOTION_CURVE_EASE_OUT);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(150), NINE_VOLT_ANIM_BOARD, 120, 125,
                                MOTION_CURVE_HOLD);
        PushShownMotionKeyframe(motion, NINE_VOLT_TICKS_CALL(236), NINE_VOLT_ANIM_KEEP, -32, -32,
                                MOTION_CURVE_HOLD);
        stage->board.motion.control.loop = 0;
        SetControlVisibility(&stage->board, 1);

        ClearMotion(&stage->message.motion);
        SetSpriteAnimationIndex(stage->message.image, NINE_VOLT_ANIM_GAME_START);
        UpdateSpriteImageMatrix(stage->message.image);
        stage->message.x = 128;
        stage->message.y = 60;
        SetControlVisibility(&stage->message, 0);

        ClearMotion(&stage->goSign.motion);
        SetSpriteAnimationIndex(stage->goSign.image, NINE_VOLT_SUB_GO);
        stage->goSign.x = 512;
        stage->goSign.y = 99;
        SetControlVisibility(&stage->goSign, 1);

        for (i = 0; i < NINE_VOLT_DIGITS; i++)
            SetControlVisibility(&stage->topScoreDigits[i], 1);
        SetControlVisibility(&stage->livesLabel, 1);
        SetControlVisibility(&stage->nameLabel, 1);
        SetControlVisibility(&stage->livesIcon, 1);
        stage->bridgeMusicStarted = 0;
        stage->skateSoundPlayed = 0;
    }

    switch (stage->introStep) {
    case 0:
        if (tick > 60) {
            /* Through pointers, as the original loads both addresses. */
            *(int *)&gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
            *(int *)&gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
            CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->introMain[NINE_VOLT_INTRO_TITLE], 0, 0);
            CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->introSub[NINE_VOLT_INTRO_TITLE], 0, 0);
            LoadTileResourceAt(&gMainBg2, 0, &stage->introMain[NINE_VOLT_INTRO_GARBLED_SKY]);
            LoadTileResourceAt(&gSubBg2, 0, &stage->introSub[NINE_VOLT_INTRO_GARBLED_SKY]);
        } else if (tick > 9) {
            LoadTileResourceAt(&gMainBg2, 0, &stage->introMain[NINE_VOLT_INTRO_WHITE]);
            LoadTileResourceAt(&gSubBg2, 0, &stage->introSub[NINE_VOLT_INTRO_WHITE]);
        }
        break;
    case 1: {
        int scroll;
        if (tick > 180) {
            SetControlVisibility(&stage->message, 1);
            if (stage->bridgeMusicStarted == 0) {
                PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_BRIDGE);
                stage->bridgeMusicStarted = 1;
            }
        }
        if (tick >= 331 && tick <= NINE_VOLT_INTRO_TICKS) {
            stage->scroll = StartInterpolationReversed(tick, 331, NINE_VOLT_INTRO_TICKS, 0,
                                                       NINE_VOLT_SCROLL_LENGTH << 12);
            if (stage->skateSoundPlayed == 0) {
                PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_SKATEBOARD);
                stage->skateSoundPlayed = 1;
            }
        }
        scroll = stage->scroll >> 12;
        if (scroll <= NINE_VOLT_SCROLL_WRAP) {
            gScreens[SCREEN_MAIN].bgScroll[1][0] = scroll;
            gScreens[SCREEN_SUB].bgScroll[1][0] = scroll;
        } else {
            gScreens[SCREEN_MAIN].bgScroll[1][0] = scroll - NINE_VOLT_SCROLL_WRAP;
            gScreens[SCREEN_SUB].bgScroll[1][0] = scroll - NINE_VOLT_SCROLL_WRAP;
            CopyTilemapRectangle(&gMainBg1, 0, 0, 48, 24, &stage->introMain[NINE_VOLT_INTRO_TITLE], 32, 0);
            CopyTilemapRectangle(&gSubBg1, 0, 0, 48, 24, &stage->introSub[NINE_VOLT_INTRO_TITLE], 32, 0);
        }
        scroll = stage->scroll >> 12;
        stage->message.x = 128 - scroll;
        stage->goSign.x = 512 - scroll;
        for (i = 0; i < NINE_VOLT_DIGITS; i++)
            stage->topScoreDigits[i].x = i * 8 + 142 - scroll;
        break;
    }
    }

    return tick >= NINE_VOLT_INTRO_TICKS;
}
