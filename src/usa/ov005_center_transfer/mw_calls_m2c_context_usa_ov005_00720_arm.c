/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasLinkError ov005_021fff88_usa_context
#define HasWifiRequestFailed ov005_02200448_usa_context
#define IsDateReached ov005_02201504_usa_context
#define GetTransferHolder target_020263b8
#define Transfer_HasError target_020264ac
#define Transfer_HasDownloadFailed target_02026714
#define Transfer_HasStorageFailed target_020267f0
#define CompareDates target_021de788
#define GetLinkErrorMessage target_021ff998
/* NAMES END */
#include "wwdiy/center_exchange.h"

 GetTransferHolder();
extern int Transfer_HasError();    /* the worker reports an error */
extern int Transfer_HasDownloadFailed();     /* statusNdFailed */
extern int Transfer_HasStorageFailed();     /* statusStorageFailed */
extern int CompareDates();             /* year, month, day, year, month, day: 1 if the first is earlier, 0, -1 */
extern int GetLinkErrorMessage();
extern unsigned char *gCenterWork;

/* Whether the link is watched and has an error: steps then stop working. */
int HasLinkError(CenterScene *scene) {
    if (scene->watchesLink == 0) {
        return 0;
    }
    if (GetLinkErrorMessage(scene) >= 0) {
        return 1;
    }
    return 0;
}

/* Whether something failed on Nintendo WFC: the connection, a storage request
 * (`storage`) or a download (`download`). */
int HasWifiRequestFailed(CenterScene *scene, int storage, int download) {
    void **worker;

    worker = (void **) GetTransferHolder();
    if (Transfer_HasError(worker) != 0) {
        return 1;
    }
    if ((storage != 0) && (Transfer_HasStorageFailed((int) worker) != 0)) {
        return 1;
    }
    if ((download != 0) && (Transfer_HasDownloadFailed(worker) != 0)) {
        return 1;
    }
    return 0;
}

/* Whether the day given has come, by the server's clock. */
int IsDateReached(int scene, int year, int month, int day) {
    if (CompareDates(year, month, day, CENTER_WIFI->date.year + CENTER_YEAR_BASE, CENTER_WIFI->date.month, CENTER_WIFI->date.day) >= 0) {
        return 1;
    }
    return 0;
}
