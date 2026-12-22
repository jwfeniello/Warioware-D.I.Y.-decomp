#include "wwdiy/center_exchange.h"

 LoadShelfHeaders();
 SendToPartner();        /* SendToPartner */
 ReceiveFromPartner();           /* ReceiveFromPartner */
#define gShelfHeaders target_021c5d28  /* gSaveManager.headers */
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern int gShelfHeaders;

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
