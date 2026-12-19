/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateLevelUp ov022_021ea858_usa_UpdateOutroSequence
#define SetControlVisibility target_0200ea20
#define LoadPaletteFromBuffer target_02007b0c
#define PushShownMotionKeyframe target_0200d75c
#define PlaySoundIfEnabled target_02005b84
#define _s32_div_f target_020b3f68
#define WasTouchPressed target_020059d8
#define PlaySoundEffect target_02005ba4
#define StopSoundEffect target_02005bb0
#define ClearMotion target_0200d814
#define GetPaletteIndexForTarget target_02007eb0
#define gTouchInput target_020c97d8
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern u8 gJimmyTPalette[], gJimmyTAdPalette[];
extern JimmyTStep gJimmyTLevelUpSteps[];
/* By JimmyTStage.phone; `end` is not used here. */
extern struct { int bottom, top, end; } gJimmyTAdSteps[];
long long _s32_div_f(int, int);
int WasTouchPressed(void *);
void PlaySoundEffect(u8 *, int);
void StopSoundEffect(u8 *, int);
void PlaySoundIfEnabled(u8 *, int);
int GetPaletteIndexForTarget(int);
void LoadPaletteFromBuffer(PaletteBuffer *, void *, int);
void SetControlVisibility(StageSprite *, int);
void ClearMotion(WidgetMotion *);
void PushShownMotionKeyframe(WidgetMotion *, int, int, int, int, int);
}

/* The division routine leaves the remainder in the high word; plain %
 * links to another symbol than the rest of the build expects. */
#define REMAINDER(n, d) ((int)(_s32_div_f((n), (d)) >> 32))

/* Hook updateLevelUp: the level-up screen. Jimmy dances while the logo
 * slides in; after a fade to black an advertisement for mobile phones runs
 * for 240 ticks ("Got Digits!" on the top screen), where every touch shows
 * the other phone on the bottom screen with a beep; then he dances again
 * and the logo slides out. */
extern "C" void JimmyTStage_UpdateLevelUp(JimmyTStage *stage, int time)
{
    int tick = STAGE_TICKS(time);
    int brightness = 0;
    int bottom;
    int top;
    int i;
    int cycle;

    /* The pictures of this step, and its fade to black. */
    switch (stage->levelUpStep) {
    case JIMMY_LEVEL_UP_LOGO:
        i = 0;
        cycle = REMAINDER(tick, JIMMY_CYCLE_TICKS);
        for (; i < 4; i++) {
            if (cycle <= gJimmyTLevelUpSteps[i].end) {
                bottom = gJimmyTLevelUpSteps[i].bottom;
                top = gJimmyTLevelUpSteps[i].top;
                break;
            }
        }
        if (tick >= 110)
            brightness = -((tick - 110) * 8);
        break;
    case JIMMY_LEVEL_UP_AD: {
        int elapsed = tick - JIMMY_LEVEL_UP_AD_START;
        if (WasTouchPressed(&gTouchInput) != 0) {
            PlaySoundEffect(stage->sound, JIMMY_SOUND_PHONE);
            switch (stage->phone) {
            case 0:
            case 1:
                stage->phone = stage->phone + 1;
                break;
            default:
                stage->phone = 1;
                break;
            }
        }
        bottom = gJimmyTAdSteps[stage->phone].bottom;
        top = gJimmyTAdSteps[stage->phone].top;
        if (elapsed >= 230)
            brightness = -((elapsed - 230) * 8);
        break;
    }
    case JIMMY_LEVEL_UP_RETURN:
        i = 0;
        cycle = REMAINDER(tick - JIMMY_LEVEL_UP_AD_END, JIMMY_CYCLE_TICKS);
        for (; i < 4; i++) {
            if (cycle <= gJimmyTLevelUpSteps[i].end) {
                bottom = gJimmyTLevelUpSteps[i].bottom;
                top = gJimmyTLevelUpSteps[i].top;
                break;
            }
        }
        break;
    }

    /* On to the next step. */
    switch (stage->levelUpStep) {
    case JIMMY_LEVEL_UP_LOGO:
        if (tick >= JIMMY_LEVEL_UP_AD_START) {
            stage->levelUpStep = JIMMY_LEVEL_UP_AD;
            PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_AD);
            LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_BG), gJimmyTAdPalette, 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_BG), gJimmyTAdPalette, 0);
            for (i = 0; i < JIMMY_NOTES; i++)
                SetControlVisibility(&stage->lifeNotes[i], 0);
            for (i = 0; i < JIMMY_SCORE_DIGITS; i++)
                SetControlVisibility(&stage->scoreDigits[i], 0);
            SetControlVisibility(&stage->logo, 0);
            bottom = gJimmyTAdSteps[stage->phone].bottom;
            top = gJimmyTAdSteps[stage->phone].top;
        }
        break;
    case JIMMY_LEVEL_UP_AD:
        if (tick >= JIMMY_LEVEL_UP_AD_END) {
            stage->levelUpStep = JIMMY_LEVEL_UP_RETURN;
            LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_BG), gJimmyTPalette, 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_BG), gJimmyTPalette, 0);
            for (i = 0; i < JIMMY_NOTES; i++)
                SetControlVisibility(&stage->lifeNotes[i], i < stage->play.lives);
            for (i = 0; i < JIMMY_SCORE_DIGITS; i++)
                SetControlVisibility(&stage->scoreDigits[i], 1);
            stage->logo.x = 0;
            stage->logo.y = 0;
            ClearMotion(&stage->logo.motion);
            PushShownMotionKeyframe(&stage->logo.motion, 0, JIMMY_SEQUENCE_LOGO, 180, 127, MOTION_CURVE_HOLD);
            PushShownMotionKeyframe(&stage->logo.motion, 91, JIMMY_SEQUENCE_LOGO, 180, 127, MOTION_CURVE_LINEAR);
            PushShownMotionKeyframe(&stage->logo.motion, 105, JIMMY_SEQUENCE_LOGO, 320, 127, MOTION_CURVE_LINEAR);
            stage->logo.motion.control.loop = 0;
            SetControlVisibility(&stage->logo, 1);
            StopSoundEffect(stage->sound, 0);
            PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_AD_END);
        }
        break;
    case JIMMY_LEVEL_UP_RETURN:
        break;
    }

    JimmyTStage_ShowBottomFrame(stage, bottom);
    JimmyTStage_ShowTopFrame(stage, top, 1, 0);

    if (brightness > 0)
        brightness = 0;
    if (brightness < STAGE_BLACK)
        brightness = STAGE_BLACK;
    gStageDisplay.main.blendMode = DISPLAY_BLEND_BRIGHTNESS;
    gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
    gStageDisplay.main.blend[STAGE_BLEND_BRIGHTNESS] = brightness;
    gStageDisplay.sub.blendMode = DISPLAY_BLEND_BRIGHTNESS;
    gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
    gStageDisplay.sub.blend[STAGE_BLEND_BRIGHTNESS] = brightness;
}
