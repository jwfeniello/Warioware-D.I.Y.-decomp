#include "wwdiy/diy_data.h"

extern unsigned char target_0219f010[];
/* Declared with three arguments (the _a3 link name); the retail call
 * passes the global and 1 as well. */
void  StartSceneBase(int, int, int);
void SetUpDiyData(void *);

/* The scene's start (Thunk_StartDiyData): sets the two system
 * values, initializes the scene base's prompt controls and sets the screen
 * up (func_ov010_021dea88). */
void StartDiyData(DiyData *data) {
    *(int *)(target_0219f010 + DIY_DATA_SYSTEM_D8) = DIY_DATA_SYSTEM_D8_VALUE;
    *(signed char *)(target_0219f010 + DIY_DATA_SYSTEM_BUSY) = 1;
    StartSceneBase((int) data, (int) target_0219f010, 1);
    SetUpDiyData(data);
}
