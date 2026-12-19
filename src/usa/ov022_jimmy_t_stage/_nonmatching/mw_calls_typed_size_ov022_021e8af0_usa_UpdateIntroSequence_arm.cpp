/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_IsIntroDone ov022_021e8af0_usa_UpdateIntroSequence
#define QueueCanvasToVram target_01ff87cc
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIfChanged target_0200aa6c
#define CopyTilemapRectangle target_0200906c
#define CopyWholeTilemap target_02008fac
#define gScreens target_020c94f4
#define InterpolateQuadraticOut target_0200c558
#define LoadPaletteFromBuffer target_02007b0c
#define gMainBg1 target_021a0ae4
#define LinearInterpolate target_0200c4b8
#define _s32_div_f target_020b3f68
#define FillTilemapRange target_02008e20
#define PlaySoundIfEnabled target_02005b84
#define JimmyTStage_ShowTopFrame target_021eb1f8
#define GetPaletteIndexForTarget target_02007eb0
#define JimmyTStage_ShowBottomFrame target_021eb180
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern u8 gJimmyTPalette[];
extern JimmyTStep gJimmyTSessionIntroSteps[];
void SetControlVisibility(StageSprite *, int);
void SetSpriteAnimationIfChanged(SpriteImage *, int);
int InterpolateQuadraticOut(int, int, int, int, int);
int LinearInterpolate(int, int, int, int, int);
int _s32_div_f(int, int);
void QueueCanvasToVram(CanvasSurface *, int, int);
void CopyWholeTilemap(BgLayer *, int, Tilemap *);
void CopyTilemapRectangle(BgLayer *, int, int, int, int, Tilemap *, int, int);
void FillTilemapRange(BgLayer *, int);
int GetPaletteIndexForTarget(int);
void LoadPaletteFromBuffer(PaletteBuffer *, void *, int);
void PlaySoundIfEnabled(u8 *, int);
}

/* A BG's vertical scroll. */
#define BOTTOM_SCROLL_Y(bg) gStageDisplay.main.scroll[bg][1]
#define TOP_SCROLL_Y(bg) gStageDisplay.sub.scroll[bg][1]

/* Hook introDone: the stage's opening film. "Are You Ready?": Jimmy's
 * face, then the man in a coat, then a leg, the hem of the coat and a hand
 * (probably he throws the coat off), each fading to black at its end;
 * his silhouette and spotlights scroll in, the lights flash while the logo
 * "Jimmy's Aerobics" rises on the bottom screen; then the same as the
 * session intro: the life notes appear and he dances. Done at 900 ticks. */
extern "C" int JimmyTStage_IsIntroDone(JimmyTStage *stage, int time)
{
    int tick;
    int top;
    int bottomFadeLayers;
    int i;
    int elapsed;
    int bottom;
    int rows;
    int logoY;
    int brightness;
    tick = STAGE_TICKS(time);
    brightness = 0;
    bottomFadeLayers = STAGE_LAYER_BG1 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;

    /* The current step. The words are not faded (OBJ is left out). */
    switch (stage->introStep) {
    case JIMMY_INTRO_STEP_FACE:
        if (tick > 62) {
            brightness = -((tick - 62) * 2);
            SetControlVisibility(&stage->introWords, 1);
        }
        if (tick >= 81)
            SetSpriteAnimationIfChanged(&stage->introWords.image, JIMMY_SEQUENCE_ARE + 1);
        bottomFadeLayers = STAGE_LAYER_BG1 | STAGE_LAYER_BG2;
        break;
    case JIMMY_INTRO_STEP_COAT:
        if (tick > 182) {
            elapsed = tick - 182;
            brightness = -(elapsed * 2);
            if (elapsed <= 8) {
                BOTTOM_SCROLL_Y(2) = 8 - elapsed;
                TOP_SCROLL_Y(2) = 8 - elapsed;
            }
        }
        if (tick >= 201) {
            SetSpriteAnimationIfChanged(&stage->introWords.image, JIMMY_SEQUENCE_YOU + 1);
        } else if (tick > 182) {
            SetSpriteAnimationIfChanged(&stage->introWords.image, JIMMY_SEQUENCE_YOU);
            stage->introWords.x = 128;
            stage->introWords.y = 100;
            SetControlVisibility(&stage->introWords, 1);
        }
        bottomFadeLayers = STAGE_LAYER_BG1 | STAGE_LAYER_BG2;
        break;
    case JIMMY_INTRO_STEP_LEG:
        if (tick > 302) {
            elapsed = tick - 302;
            brightness = -(elapsed * 2);
            if (elapsed <= 8)
                TOP_SCROLL_Y(2) = elapsed * 2;
        }
        if (tick >= 321) {
            SetSpriteAnimationIfChanged(&stage->introWords.image, JIMMY_SEQUENCE_READY + 1);
        } else if (tick > 302) {
            SetSpriteAnimationIfChanged(&stage->introWords.image, JIMMY_SEQUENCE_READY);
            stage->introWords.x = 124;
            stage->introWords.y = 75;
            SetControlVisibility(&stage->introWords, 1);
        }
        bottomFadeLayers = STAGE_LAYER_BG1 | STAGE_LAYER_BG2;
        break;
    case JIMMY_INTRO_STEP_SILHOUETTE:
        BOTTOM_SCROLL_Y(1) = InterpolateQuadraticOut(tick, 361, 420, 0, 32);
        TOP_SCROLL_Y(1) = InterpolateQuadraticOut(tick, 361, 420, 0, 32);
        BOTTOM_SCROLL_Y(2) = InterpolateQuadraticOut(tick, 361, 420, 40, 0);
        TOP_SCROLL_Y(2) = InterpolateQuadraticOut(tick, 361, 420, 40, 0);
        break;
    case JIMMY_INTRO_STEP_LOGO:
        if (_s32_div_f(tick - 1, 10) % 2 != 0) {
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LEGS_B], STAGE_BOTTOM_BG | 2, 0);
            CopyWholeTilemap(&gMainBg2, 0, &stage->introTilemaps[JIMMY_INTRO_LEGS_B]);
        } else {
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LEGS_A], STAGE_BOTTOM_BG | 2, 0);
            CopyWholeTilemap(&gMainBg2, 0, &stage->introTilemaps[JIMMY_INTRO_LEGS_A]);
        }
        /* The logo comes up from the bottom edge: whole rows by copying the
         * tilemap lower, the rest by scrolling. */
        if (tick >= 491 && tick <= 540) {
            stage->introLogoY = LinearInterpolate(tick, 491, 540, 192 << 12, 0);
            gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
            logoY = stage->introLogoY >> 12;
            rows = logoY / 8;
            CopyTilemapRectangle(&gMainBg1, 0, (short)rows, 32, (short)(25 - rows),
                                 &stage->introTilemaps[JIMMY_INTRO_LOGO], 0, 0);
            BOTTOM_SCROLL_Y(1) = (-logoY) % 8;
        }
        break;
    case JIMMY_INTRO_STEP_SESSION: {
        bottom = 0;
        top = 0;
        for (i = 0; i < 9; i++) {
            if (tick - JIMMY_INTRO_LOGO_END <= gJimmyTSessionIntroSteps[i].end) {
                bottom = gJimmyTSessionIntroSteps[i].bottom;
                top = gJimmyTSessionIntroSteps[i].top;
                break;
            }
        }
        JimmyTStage_ShowBottomFrame(stage, bottom);
        if (tick <= JIMMY_INTRO_LOGO_END + 120) {
            JimmyTStage_ShowTopFrame(stage, top, 0, 1);
            if (tick > JIMMY_INTRO_LOGO_END) {
                SetSpriteAnimationIfChanged(&stage->lifeNotes[3].image, JIMMY_SEQUENCE_NOTE_APPEARS);
                SetControlVisibility(&stage->lifeNotes[3], 1);
            }
            if (tick > JIMMY_INTRO_LOGO_END + 30) {
                SetSpriteAnimationIfChanged(&stage->lifeNotes[2].image, JIMMY_SEQUENCE_NOTE_APPEARS);
                SetControlVisibility(&stage->lifeNotes[2], 1);
            }
            if (tick > JIMMY_INTRO_LOGO_END + 60) {
                SetSpriteAnimationIfChanged(&stage->lifeNotes[1].image, JIMMY_SEQUENCE_NOTE_APPEARS);
                SetControlVisibility(&stage->lifeNotes[1], 1);
            }
            if (tick > JIMMY_INTRO_LOGO_END + 90) {
                SetSpriteAnimationIfChanged(&stage->lifeNotes[0].image, JIMMY_SEQUENCE_NOTE_APPEARS);
                SetControlVisibility(&stage->lifeNotes[0], 1);
            }
        } else {
            JimmyTStage_ShowTopFrame(stage, top, 1, 1);
        }
        break;
    }
    }

    /* On to the next step: load its pictures. The tall ones are split, the
     * upper half on the top screen. */
    switch (stage->introStep) {
    case JIMMY_INTRO_STEP_FACE:
        if (tick >= JIMMY_INTRO_FACE_END) {
            stage->introStep = JIMMY_INTRO_STEP_COAT;
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_COAT], STAGE_BOTTOM_BG | 2, 0);
            CopyTilemapRectangle(&gMainBg2, 0, 0, 32, 25, &stage->introTilemaps[JIMMY_INTRO_COAT], 0, 32);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_COAT], STAGE_TOP_BG | 2, 0);
            CopyTilemapRectangle(&gSubBg2, 0, 0, 32, 25, &stage->introTilemaps[JIMMY_INTRO_COAT], 0, 0);
            BOTTOM_SCROLL_Y(2) = 8;
            TOP_SCROLL_Y(2) = 8;
            SetControlVisibility(&stage->introWords, 0);
        }
        break;
    case JIMMY_INTRO_STEP_COAT:
        if (tick >= JIMMY_INTRO_COAT_END) {
            stage->introStep = JIMMY_INTRO_STEP_LEG;
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LEG], STAGE_BOTTOM_BG | 2, 0);
            CopyWholeTilemap(&gMainBg2, 0, &stage->introTilemaps[JIMMY_INTRO_LEG]);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_COAT_TAIL], STAGE_TOP_BG | 2, 0);
            CopyWholeTilemap(&gSubBg2, 0, &stage->introTilemaps[JIMMY_INTRO_COAT_TAIL]);
            BOTTOM_SCROLL_Y(2) = 0;
            TOP_SCROLL_Y(2) = 0;
            SetControlVisibility(&stage->introHand, 1);
            SetControlVisibility(&stage->introWords, 0);
        }
        break;
    case JIMMY_INTRO_STEP_LEG:
        if (tick >= JIMMY_INTRO_LEG_END) {
            stage->introStep = JIMMY_INTRO_STEP_SILHOUETTE;
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_SILHOUETTE], STAGE_BOTTOM_BG | 1, 0);
            CopyTilemapRectangle(&gMainBg1, 0, 0, 32, 28, &stage->introTilemaps[JIMMY_INTRO_SILHOUETTE], 0, 32);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_SILHOUETTE], STAGE_TOP_BG | 1, 0);
            CopyTilemapRectangle(&gSubBg1, 0, 0, 32, 28, &stage->introTilemaps[JIMMY_INTRO_SILHOUETTE], 0, 0);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LIGHTS], STAGE_BOTTOM_BG | 2, 0);
            CopyTilemapRectangle(&gMainBg2, 0, 0, 32, 28, &stage->introTilemaps[JIMMY_INTRO_LIGHTS], 0, 32);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LIGHTS], STAGE_TOP_BG | 2, 0);
            CopyTilemapRectangle(&gSubBg2, 0, 0, 32, 28, &stage->introTilemaps[JIMMY_INTRO_LIGHTS], 0, 0);
            gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
            gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
            BOTTOM_SCROLL_Y(1) = 0;
            TOP_SCROLL_Y(1) = 0;
            BOTTOM_SCROLL_Y(2) = 40;
            TOP_SCROLL_Y(2) = 40;
            SetControlVisibility(&stage->introHand, 0);
            SetControlVisibility(&stage->introWords, 0);
        }
        break;
    case JIMMY_INTRO_STEP_SILHOUETTE:
        if (tick >= JIMMY_INTRO_SILHOUETTE_END) {
            stage->introStep = JIMMY_INTRO_STEP_LOGO;
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LEGS_A], STAGE_BOTTOM_BG | 2, 0);
            CopyWholeTilemap(&gMainBg2, 0, &stage->introTilemaps[JIMMY_INTRO_LEGS_A]);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_AFRO], STAGE_TOP_BG | 2, 0);
            CopyWholeTilemap(&gSubBg2, 0, &stage->introTilemaps[JIMMY_INTRO_AFRO]);
            QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_LOGO], STAGE_BOTTOM_BG | 1, 0);
            FillTilemapRange(&gMainBg1, 0);
            stage->introLogoY = 192 << 12;
            gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
            gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG1;
            BOTTOM_SCROLL_Y(1) = 0;
            TOP_SCROLL_Y(1) = 0;
            BOTTOM_SCROLL_Y(2) = 0;
            TOP_SCROLL_Y(2) = 0;
        }
        break;
    case JIMMY_INTRO_STEP_LOGO:
        if (tick >= JIMMY_INTRO_LOGO_END) {
            stage->introStep = JIMMY_INTRO_STEP_SESSION;
            LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_BG), gJimmyTPalette, 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_BG), gJimmyTPalette, 0);
            BOTTOM_SCROLL_Y(1) = 0;
            TOP_SCROLL_Y(1) = 0;
            BOTTOM_SCROLL_Y(2) = 0;
            TOP_SCROLL_Y(2) = 0;
            gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
            gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG1;
            PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_SESSION_INTRO);
        }
        break;
    case JIMMY_INTRO_STEP_SESSION:
        break;
    }

    if (brightness > 0)
        brightness = 0;
    if (brightness < STAGE_BLACK)
        brightness = STAGE_BLACK;
    gStageDisplay.main.blendMode = DISPLAY_BLEND_BRIGHTNESS;
    gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = bottomFadeLayers;
    gStageDisplay.main.blend[STAGE_BLEND_BRIGHTNESS] = brightness;
    gStageDisplay.sub.blendMode = DISPLAY_BLEND_BRIGHTNESS;
    gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
    gStageDisplay.sub.blend[STAGE_BLEND_BRIGHTNESS] = brightness;
    return tick >= JIMMY_INTRO_END;
}
