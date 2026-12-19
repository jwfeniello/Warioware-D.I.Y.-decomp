/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateBoss ov023_021eb7d8_usa_UpdateTravelingSceneSprite
#define FX_SinCosTable_ target_020ba9c0
#define SetControlVisibility target_0200ea20
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define LinearInterpolate target_0200c4b8
#define SetSpriteAnimationIfChanged target_0200aa6c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// The sine and cosine table of the SDK: 4096 pairs, 4.12 fixed point.
extern "C" short FX_SinCosTable_[][2];

// Every frame of the boss screen: the grey forest loops, a ghost floats
// across from right to left on a sine wave (ticks 32-100), and after tick
// 18 Red hides behind Ashley.
extern "C" void AshleyStage_UpdateBoss(AshleyStage *stage, int time)
{
    int ticks = STAGE_TICKS(time);
    int step;

    step = ticks;
    while (step > 60)
        step -= 60;
    ShowAshleySceneryStep(stage, step, gAshleyLoopScenery, ASHLEY_LOOP_SCENERY_STEPS);

    step = ticks;
    while (step > 64)
        step -= 60;
    ShowAshleyFigureStep(stage, step, gAshleyIdleFigure, ASHLEY_IDLE_FIGURE_STEPS);

    if (ticks >= 32 && ticks <= 100) {
        int x = LinearInterpolate(ticks, 32, 100, 272, -32);
        int angle = ticks << 10; angle %= 65536; const short *wave = FX_SinCosTable_[angle >> 4];
        SetControlVisibility(&stage->extras[0], 1);
        stage->extras[0].y = ((wave[0] * 256) >> 16) + 97;
        stage->extras[0].x = x;
    } else {
        SetControlVisibility(&stage->extras[0], 0);
    }

    if (ticks > 18) {
        stage->red.x = ASHLEY_RED_PEEK_X;
        stage->red.y = ASHLEY_RED_PEEK_Y;
        SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_PEEK);
    }
}
