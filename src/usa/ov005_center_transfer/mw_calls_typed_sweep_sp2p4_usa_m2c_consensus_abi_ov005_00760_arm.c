/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLoadedTitle ov005_02202524_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gSaveWorkBuffer target_021a5d24
#define gSaveWorkBufferTitle target_021a5d40
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* The creation loaded, seen from its header, and its title. */
#define gLoadedTitle gSaveWorkBufferTitle
#define TITLE_END 0x34                 /* the last byte of CreationHeader.title */
extern int gSaveWorkBuffer;
extern int gLoadedTitle;

/* The title of the creation in the save's work buffer, made sure to end; the
 * same for all three kinds, 0 for any other. Used for {11} in the texts
 * ("Send {11}?"). */
int * GetLoadedTitle(CenterScene *scene, int kind) {
    int *title;

    title = 0;
    switch (kind) {
    case SAVE_KIND_COMIC:
        *((signed char *) &gSaveWorkBuffer + TITLE_END) = 0;
        title = &gLoadedTitle;

    default:
        return title;
    case SAVE_KIND_GAME:
        *((signed char *) &gSaveWorkBuffer + TITLE_END) = 0;
        return &gLoadedTitle;
    case SAVE_KIND_RECORD:
        *((signed char *) &gSaveWorkBuffer + TITLE_END) = 0;
        return &gLoadedTitle;
    }
}
