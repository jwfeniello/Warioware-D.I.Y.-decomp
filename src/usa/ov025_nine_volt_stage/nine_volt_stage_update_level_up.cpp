#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible);
int _s32_div_f(int, int);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                             int curve);
void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                           int curve, int flags, int sound);
void QueueObjCharData(OamSystem *system, int target, unsigned char *chars, int offset, int compressed);
int WasTouchPressed(unsigned char *touch);
void PlaySoundEffect(unsigned char *handle, int sound);
void PlaySoundIfEnabled(unsigned char *player, int sound);
int RandomRangeInclusive_01ff80b4(RandomState *random, int low, int high);
void SetStageSpritePosition_ov025(StageSprite *sprite, int x, int y);
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void ShowNineVoltCastle(NineVoltStage *stage);
void ShowNineVoltStreet(NineVoltStage *stage);
extern unsigned char gTouchInput[]; /* the touch panel state */

void NineVoltStage_UpdateLevelUp(NineVoltStage *stage, int time);
}

/* The castle scene, in ticks: it appears at 118 and is left at 358; the
 * screens go black, within two ticks, 8 ticks before the one and 10 ticks
 * before the other. */
#define CASTLE_ENTER 118
#define CASTLE_LEAVE 358

/* updateLevelUp (slot 69): the interlude after a cycle of the stage. 9-Volt
 * has ridden out of the picture (NineVoltStage_OnLevelUp); the screens fade to
 * black and show a castle, whose gate he rides into. A touch of the screen
 * raises his flag over the battlements and sets off four fireworks, in a
 * random order. Then the street again, with 9-Volt riding in from the left. */
void NineVoltStage_UpdateLevelUp(NineVoltStage *stage, int time) {
    int tick = time >> 12;
    int castleTick;
    int brightness = 0;

    switch (stage->castleStep) {
    case NINE_VOLT_CASTLE_LEAVING:
        if (tick >= CASTLE_ENTER - 8)
            brightness = -((tick - (CASTLE_ENTER - 8)) * 8);
        break;
    case NINE_VOLT_CASTLE_SHOWN: {
        castleTick = tick - CASTLE_ENTER;
        if (stage->flagRaised == 0 && WasTouchPressed(gTouchInput) != 0) {
            int order[NINE_VOLT_FIREWORKS];
            int i;
            stage->castleSprites[NINE_VOLT_CASTLE_FLAG].x = 0;
            stage->castleSprites[NINE_VOLT_CASTLE_FLAG].y = 0;
            ClearMotion(&stage->castleSprites[NINE_VOLT_CASTLE_FLAG].motion);
            PushShownMotionKeyframe(&stage->castleSprites[NINE_VOLT_CASTLE_FLAG].motion,
                                    NINE_VOLT_TICKS_CALL(0), NINE_VOLT_CASTLE_ANIM_FLAG, 192, 84,
                                    MOTION_CURVE_LINEAR);
            PushShownMotionKeyframe(&stage->castleSprites[NINE_VOLT_CASTLE_FLAG].motion,
                                    NINE_VOLT_TICKS_CALL(15), NINE_VOLT_CASTLE_ANIM_FLAG, 192, 24,
                                    MOTION_CURVE_HOLD);
            stage->castleSprites[NINE_VOLT_CASTLE_FLAG].motion.control.loop = 0;
            SetControlVisibility(&stage->castleSprites[NINE_VOLT_CASTLE_FLAG], 1);
            PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_FLAG);
            for (i = 0; i < NINE_VOLT_FIREWORKS; i++)
                order[i] = i;
            for (i = 0; i < NINE_VOLT_FIREWORKS; i++) {
                int other = RandomRangeInclusive_01ff80b4(&gRandom, 0, NINE_VOLT_FIREWORKS - 1);
                int swapped = order[i];
                order[i] = order[other];
                order[other] = swapped;
            }
            /* Each firework bursts five times, 60 ticks apart, 16 after the
             * one before it in the order. */
            for (int i = 0; i < NINE_VOLT_FIREWORKS; i++) {
                StageSprite *firework = &stage->castleSprites[i + NINE_VOLT_CASTLE_FIREWORK];
                int start;
                SetStageSpritePosition_ov025(firework, 0, 0);
                ClearMotion(&firework->motion);
                PushShownMotionKeyframe(&firework->motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP,
                                        -64, -64, MOTION_CURVE_HOLD);
                start = order[i] << 4;
                PushAnimationKeyframe(&firework->motion, NINE_VOLT_TICKS_CALL(start),
                                      NINE_VOLT_CASTLE_ANIM_FIREWORK, gNineVoltFireworkX[i], gNineVoltFireworkY[i],
                                      MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_FIREWORK);
                PushAnimationKeyframe(&firework->motion, NINE_VOLT_TICKS_CALL(start + 60),
                                      NINE_VOLT_CASTLE_ANIM_FIREWORK, gNineVoltFireworkX[i], gNineVoltFireworkY[i],
                                      MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_FIREWORK);
                PushAnimationKeyframe(&firework->motion, NINE_VOLT_TICKS_CALL(start + 120),
                                      NINE_VOLT_CASTLE_ANIM_FIREWORK, gNineVoltFireworkX[i], gNineVoltFireworkY[i],
                                      MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_FIREWORK);
                PushAnimationKeyframe(&firework->motion, NINE_VOLT_TICKS_CALL(start + 180),
                                      NINE_VOLT_CASTLE_ANIM_FIREWORK, gNineVoltFireworkX[i], gNineVoltFireworkY[i],
                                      MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_FIREWORK);
                PushAnimationKeyframe(&firework->motion, NINE_VOLT_TICKS_CALL(start + 240),
                                      NINE_VOLT_CASTLE_ANIM_FIREWORK, gNineVoltFireworkX[i], gNineVoltFireworkY[i],
                                      MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_FIREWORK);
                firework->motion.control.loop = 0;
                SetControlVisibility(firework, 1);
            }
            stage->flagRaised = 1;
        }
        if (castleTick >= CASTLE_LEAVE - 10 - CASTLE_ENTER)
            brightness = -((castleTick - (CASTLE_LEAVE - 10 - CASTLE_ENTER)) * 8);
        break;
    }
    case NINE_VOLT_CASTLE_RETURNED:
        break;
    }

    switch (stage->castleStep) {
    case NINE_VOLT_CASTLE_LEAVING:
        if (tick >= CASTLE_ENTER) {
            int i;
            LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gNineVoltCastleObjPalette, 0);
            LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gNineVoltCastleObjPalette, 0);
            QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE,
                             gNineVoltCastleObjChars, 0, 1);
            SetControlVisibility(&stage->nineVolt, 0);
            stage->castleSprites[NINE_VOLT_CASTLE_RIDER].x = 0;
            stage->castleSprites[NINE_VOLT_CASTLE_RIDER].y = 0;
            ClearMotion(&stage->castleSprites[NINE_VOLT_CASTLE_RIDER].motion);
            PushShownMotionKeyframe(&stage->castleSprites[NINE_VOLT_CASTLE_RIDER].motion,
                                    NINE_VOLT_TICKS_CALL(0), NINE_VOLT_CASTLE_ANIM_RIDE, -22, 125,
                                    MOTION_CURVE_HOLD);
            PushAnimationKeyframe(&stage->castleSprites[NINE_VOLT_CASTLE_RIDER].motion,
                                  NINE_VOLT_TICKS_CALL(14), NINE_VOLT_CASTLE_ANIM_RIDE, -22, 125,
                                  MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN,
                                  NINE_VOLT_SOUND_SKATEBOARD);
            PushShownMotionKeyframe(&stage->castleSprites[NINE_VOLT_CASTLE_RIDER].motion,
                                    NINE_VOLT_TICKS_CALL(89), NINE_VOLT_CASTLE_ANIM_RIDE, 200, 125,
                                    MOTION_CURVE_EASE_OUT);
            PushShownMotionKeyframe(&stage->castleSprites[NINE_VOLT_CASTLE_RIDER].motion,
                                    NINE_VOLT_TICKS_CALL(90), NINE_VOLT_ANIM_KEEP, -64, -64,
                                    MOTION_CURVE_HOLD);
            stage->castleSprites[NINE_VOLT_CASTLE_RIDER].motion.control.loop = 0;
            SetControlVisibility(&stage->castleSprites[NINE_VOLT_CASTLE_RIDER], 1);
            SetSpriteAnimationIndex(stage->castleSprites[NINE_VOLT_CASTLE_NAME].image,
                                    NINE_VOLT_CASTLE_ANIM_NAME);
            stage->castleSprites[NINE_VOLT_CASTLE_NAME].x = 48;
            stage->castleSprites[NINE_VOLT_CASTLE_NAME].y = 20;
            SetControlVisibility(&stage->castleSprites[NINE_VOLT_CASTLE_NAME], 1);
            SetSpriteAnimationIndex(stage->castleSprites[NINE_VOLT_CASTLE_ICON].image,
                                    NINE_VOLT_CASTLE_ANIM_HELMET);
            stage->castleSprites[NINE_VOLT_CASTLE_ICON].x = 96;
            stage->castleSprites[NINE_VOLT_CASTLE_ICON].y = 21;
            SetControlVisibility(&stage->castleSprites[NINE_VOLT_CASTLE_ICON], 1);
            SetSpriteAnimationIndex(stage->castleSprites[NINE_VOLT_CASTLE_LIVES].image,
                                    (short)(stage->play.lives + NINE_VOLT_CASTLE_ANIM_LIVES));
            stage->castleSprites[NINE_VOLT_CASTLE_LIVES].x = 120;
            stage->castleSprites[NINE_VOLT_CASTLE_LIVES].y = 20;
            SetControlVisibility(&stage->castleSprites[NINE_VOLT_CASTLE_LIVES], 1);
            SetControlVisibility(&stage->block, 0);
            for (i = 0; i < NINE_VOLT_DIGITS; i++)
                SetControlVisibility(&stage->scoreDigits[i], 0);
            SetControlVisibility(&stage->livesLabel, 0);
            SetControlVisibility(&stage->nameLabel, 0);
            SetControlVisibility(&stage->livesIcon, 0);
            gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
            gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
            ShowNineVoltCastle(stage);
            STAGE_BG_PRIORITY(SCREEN_SUB, 1) = 0;
            stage->castleStep = NINE_VOLT_CASTLE_SHOWN;
            PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_CASTLE);
        }
        break;
    case NINE_VOLT_CASTLE_SHOWN:
        if (tick >= CASTLE_LEAVE) {
            int i;
            LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gNineVoltObjPalette, 0);
            LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gNineVoltObjPalette, 0);
            QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gNineVoltMainObjChars, 0, 1);
            QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gNineVoltSubObjChars, 0, 1);
            for (i = 0; i < NINE_VOLT_CASTLE_SPRITES; i++)
                SetControlVisibility(&stage->castleSprites[i], 0);
            for (i = 0; i < NINE_VOLT_FIREWORKS; i++) {
                StageSprite *firework = &stage->castleSprites[i + NINE_VOLT_CASTLE_FIREWORK];
                ClearMotion(&firework->motion);
            }
            stage->nineVolt.x = 0;
            stage->nineVolt.y = 0;
            ClearMotion(&stage->nineVolt.motion);
            PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0),
                                    NINE_VOLT_ANIM_RIDE, -22, 125, MOTION_CURVE_HOLD);
            PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(30),
                                    NINE_VOLT_ANIM_RIDE, -22, 125, MOTION_CURVE_EASE_OUT);
            PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(59),
                                    NINE_VOLT_ANIM_RIDE, 120, 125, MOTION_CURVE_EASE_OUT);
            stage->nineVolt.motion.control.loop = 0;
            SetControlVisibility(&stage->nineVolt, 1);
            ShowNineVoltStreet(stage);
            stage->fromCastle = 1;
            for (i = 0; i < NINE_VOLT_DIGITS; i++)
                SetControlVisibility(&stage->scoreDigits[i], 1);
            SetControlVisibility(&stage->livesLabel, 1);
            SetControlVisibility(&stage->nameLabel, 1);
            SetControlVisibility(&stage->livesIcon, 1);
            STAGE_BG_PRIORITY(SCREEN_SUB, 1) = 1;
            stage->castleStep = NINE_VOLT_CASTLE_RETURNED;
            PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_CASTLE_OUT);
        }
        break;
    case NINE_VOLT_CASTLE_RETURNED:
        break;
    }

    if (brightness > 0)
        brightness = 0;
    if (brightness < -16)
        brightness = -16;
    STAGE_EFFECT_MODE(SCREEN_MAIN) = STAGE_EFFECT_FADE;
    STAGE_EFFECT_LAYERS(SCREEN_MAIN) = STAGE_EFFECT_FADE_LAYERS;
    STAGE_BRIGHTNESS(SCREEN_MAIN) = brightness;
    STAGE_EFFECT_MODE(SCREEN_SUB) = STAGE_EFFECT_FADE;
    STAGE_EFFECT_LAYERS(SCREEN_SUB) = STAGE_EFFECT_FADE_LAYERS;
    STAGE_BRIGHTNESS(SCREEN_SUB) = brightness;
}
