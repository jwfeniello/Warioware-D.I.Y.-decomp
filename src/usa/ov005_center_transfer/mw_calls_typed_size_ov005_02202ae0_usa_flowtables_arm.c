/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsInCatalog ov005_02202ae0_usa_flowtables
#define IsCreationHeaderValid target_0202da58
#define IsSameCreation target_0202daa4
/* NAMES END */
#include "wwdiy/center_exchange.h"
int IsCreationHeaderValid(void *);
int IsSameCreation(void *, void *);

/* Looks for a creation (by its header) in catalogs[kind]: whether it is there,
 * and in which slot. */
int IsInCatalog(CenterScene *scene, int kind, int wanted, int *slotOut) {
    int slot;
    void *header;

    for (slot = 0; slot < SAVE_ITEMS; slot += 1) {
        header = scene->catalogData + (kind * CENTER_CATALOG_SIZE) + (slot << 8);
        if ((IsCreationHeaderValid(header) != 0) && (IsSameCreation(header, (void *) wanted) != 0)) {
            if (slotOut != 0) {
                *slotOut = slot;
            }
            return 1;
        }
    }
    return 0;
}
