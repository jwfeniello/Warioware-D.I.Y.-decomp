/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitShelfLoadQuietly main_0203ef88_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define UpdateSaveLoad target_0202c054
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

typedef struct { unsigned int word[2]; } CallbackWords;
extern int gNoCallback;
extern SaveManager gSaveManager;
extern int gSaveWorkBuffer;        /* SaveManager.workBuffers[0] */
int UpdateSaveLoad(SaveManager *, int *buffer);

/* A step of the button list: waits for a load into the work buffer to end,
 * then takes itself off. */
void WaitShelfLoadQuietly(Shelf *shelf) {
    if (UpdateSaveLoad(&gSaveManager, &gSaveWorkBuffer) == 0) {
        return;
    }
    *(CallbackWords *)&shelf->buttonList.step = *(const CallbackWords *)&gNoCallback;
}
