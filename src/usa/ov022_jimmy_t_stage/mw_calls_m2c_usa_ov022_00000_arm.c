/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnCommand ov022_021e9bdc_usa_m2c
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

void JimmyTStage_ShowBottomFrame();
void JimmyTStage_ShowTopFrame();

/* Hook onCommand: shows the first frame of the zoom in between Jimmy's
 * legs, and puts BG2 of both screens behind priority 0. */
void JimmyTStage_OnCommand(JimmyTStage *stage) {
    gStageDisplay.main.priority[2] = 1;
    gStageDisplay.sub.priority[2] = 1;
    JimmyTStage_ShowBottomFrame(stage, JIMMY_ZOOM_BOTTOM);
    JimmyTStage_ShowTopFrame(stage, JIMMY_GAME_TOP + 2, 1, 0);
}
