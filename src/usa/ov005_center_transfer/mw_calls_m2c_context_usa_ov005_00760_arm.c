/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExchangeCatalogs ov005_022024a8_usa_context
#define SendToPartner target_021ff5e0
#define ReceiveFromPartner target_021ff694
#define gSaveManager target_021a2d24
#define LoadShelfHeaders target_0202b44c
#define GetKindIndex target_0220247c
/* NAMES END */
#include "wwdiy/center_exchange.h"

 LoadShelfHeaders();
 SendToPartner();        /* SendToPartner */
 ReceiveFromPartner();           /* ReceiveFromPartner */
#define gShelfHeaders target_021c5d28  /* gSaveManager.headers */
extern int gShelfHeaders;
extern int gSaveManager;
extern int GetKindIndex();

/* Exchanges the catalogs of one kind with the partner: the headers of all 91
 * slots of the shelf go out (`send`, read from the card first with `load`) and
 * the partner's come into catalogs[kind] (`receive`). */
void ExchangeCatalogs(CenterScene *scene, int kind, int send, int receive, unsigned char load) {
    if (send != 0) {
        if (load != 0) {
            LoadShelfHeaders((int) &gSaveManager, GetKindIndex(kind));
        }
        SendToPartner(scene, CENTER_PORT_DATA, &gShelfHeaders, CENTER_CATALOG_SIZE);
    }
    if (receive == 0) {
        return;
    }
    ReceiveFromPartner(scene, CENTER_PORT_DATA, (kind * CENTER_CATALOG_SIZE) + (int) scene->catalogData, CENTER_CATALOG_SIZE);
}
