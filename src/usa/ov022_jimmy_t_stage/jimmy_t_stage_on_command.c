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
