#include "wwdiy/ashley_stage.h"

// The sine and cosine table of the SDK: 4096 pairs, 4.12 fixed point.
extern "C" const short FX_SinCosTable_[][2];

#define GHOST_WAVE_HEIGHT 16
#define GHOST_Y 97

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
        int angle = ticks << 10;
        angle %= 65536;
        SetControlVisibility(&stage->extras[0], 1);
        stage->extras[0].x = x;
        stage->extras[0].y =
            (short)((FX_SinCosTable_[angle >> 4][0] * GHOST_WAVE_HEIGHT) >> 12) + GHOST_Y;
    } else {
        SetControlVisibility(&stage->extras[0], 0);
    }

    if (ticks > 18) {
        stage->red.x = ASHLEY_RED_PEEK_X;
        stage->red.y = ASHLEY_RED_PEEK_Y;
        SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_PEEK);
    }
}
