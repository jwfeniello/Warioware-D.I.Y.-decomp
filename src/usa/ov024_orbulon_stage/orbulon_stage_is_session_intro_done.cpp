#include "wwdiy/orbulon_stage.h"

// Every frame of the opening before a session: the column of smoke rises
// behind the rocket and sinks again. True after 240 ticks.
extern "C" int OrbulonStage_IsSessionIntroDone(OrbulonStage *stage, int time) {
  int ticks = STAGE_TICKS(time);
  for (int i = 0; i < ORBULON_SESSION_STEPS; i++) {
    if (ticks <= gOrbulonSessionScenery[i].end) {
      SetOrbulonMainBg1(stage, gOrbulonSessionScenery[i].mainBg1);
      SetOrbulonMainBg2(stage, gOrbulonSessionScenery[i].mainBg2);
      SetOrbulonSubBg1(stage, gOrbulonSessionScenery[i].subBg1);
      SetOrbulonSubBg2(stage, gOrbulonSessionScenery[i].subBg2);
      ScrollOrbulonSky(stage, 1);
      break;
    }
  }
  return ticks >= 240;
}
