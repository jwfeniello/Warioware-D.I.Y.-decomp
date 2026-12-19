/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCatalog ov005_02202a90_usa_m2c_consensus_sweep_sp2p4_natural
#define gSaveManager target_021a2d24
#define GetKindIndex target_0220247c
#define LoadShelfHeaders target_0202b44c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/center_exchange.h"
#define gShelfHeaders target_021c5d28  /* gSaveManager.headers */
extern int gShelfHeaders;
extern int gSaveManager;
int GetKindIndex(int);
void LoadShelfHeaders(int *, int);
void MI_CpuCopy8(void *, unsigned int, unsigned int);

/* Reads the headers of the player's creations of one kind from the card and,
 * with `copy`, keeps them in catalogs[kind], which the shelf pages show. */
void LoadCatalog(CenterScene *scene, int kind, int copy) {
    LoadShelfHeaders(&gSaveManager, GetKindIndex(kind));
    if (copy == 0) {
        return;
    }
    MI_CpuCopy8(&gShelfHeaders, (kind * CENTER_CATALOG_SIZE) + (int) scene->catalogData, CENTER_CATALOG_SIZE);
}
