/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicTestMeter ov006_021e0174_usa_UpdateAveragedSceneMeter
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/factory_settings.h"
extern "C" {
void ShowButtonStateAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
}

/* Offset of FactoryScene.micHistory. */
#define MIC_HISTORY 0x11BC0
FACTORY_FIELD(FactoryScene, micHistory, MIC_HISTORY);

/* The microphone test's step (FACTORY_STEP_MIC_METER), every frame: pushes
 * the current level into micHistory (0 until FACTORY_MIC_SETTLE_FRAMES have
 * passed) and shows the mean of the last 8 as meter animation 0-4. The
 * shift addresses the history as scene + i * 4 + MIC_HISTORY, in the retail
 * order; scene->micHistory[i] computes the address differently. */
extern "C" void UpdateMicTestMeter(FactoryScene *scene) {
  for (int i = FACTORY_MIC_HISTORY - 1; i > 0; i--) {
    *(int *)((unsigned char *)scene + i * 4 + MIC_HISTORY) =
        ((int *)((unsigned char *)scene + i * 4 + MIC_HISTORY))[-1];
  }
  int value;
  if ((unsigned)scene->micFrames < FACTORY_MIC_SETTLE_FRAMES)
    value = 0;
  else
    value = FACTORY_MIC_BASE + (scene->micInput.level >> 8);
  scene->micHistory[0] = value;
  int total = 0;
  for (int i = 0; i < FACTORY_MIC_HISTORY; i++)
    total += scene->micHistory[i];
  int mean = total / FACTORY_MIC_HISTORY;
  int level;
  if (mean > FACTORY_MIC_LEVEL_4)
    level = 4;
  else if (mean > FACTORY_MIC_LEVEL_3)
    level = 3;
  else if (mean > FACTORY_MIC_LEVEL_2)
    level = 2;
  else if (mean > FACTORY_MIC_LEVEL_1)
    level = 1;
  else
    level = 0;
  ShowButtonStateAndPlaySound(scene, &scene->micMeter, 0, level, 0);
}
