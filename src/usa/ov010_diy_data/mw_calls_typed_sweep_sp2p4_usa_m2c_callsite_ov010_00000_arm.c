/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDiyData ov010_021de8b4_usa_m2c_callsite_sweep_sp2p4_natural
#define CallInitializeScenePromptControls target_0203566c_a3
#define SetUpDiyData target_021dea88
/* NAMES END */
#include "wwdiy/diy_data.h"

extern unsigned char target_0219f010[];
/* Declared with three arguments (the _a3 link name); the retail call
 * passes the global and 1 as well. */
void  CallInitializeScenePromptControls(int, int, int);
void SetUpDiyData(void *);

/* The scene's start (Thunk_StartSceneTransition): sets the two system
 * values, initializes the scene base's prompt controls and sets the screen
 * up (func_ov010_021dea88). */
void StartDiyData(DiyData *data) {
    *(int *)(target_0219f010 + DIY_DATA_SYSTEM_D8) = DIY_DATA_SYSTEM_D8_VALUE;
    *(signed char *)(target_0219f010 + DIY_DATA_SYSTEM_BUSY) = 1;
    CallInitializeScenePromptControls((int) data, (int) target_0219f010, 1);
    SetUpDiyData(data);
}
