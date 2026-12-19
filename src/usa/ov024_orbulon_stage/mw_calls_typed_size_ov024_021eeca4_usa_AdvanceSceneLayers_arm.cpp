/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_IsSessionIntroDone ov024_021eeca4_usa_AdvanceSceneLayers
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonSubBg2 target_021ef2e0
#define ScrollOrbulonSky target_021ef5f8
/* NAMES END */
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
