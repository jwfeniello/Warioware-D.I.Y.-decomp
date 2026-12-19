/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasNewBigNameGames ov005_021efb78_usa_HasTransferRecordName
#define IsDateTextWithinLastWeek target_021efae8
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
int IsDateTextWithinLastWeek(CenterScene *scene, char *date);
}
/* A file name whose date the code takes as a member's address. */
struct DatedName {
    char head[CENTER_FILE_DATE];
    char date[1];
};

/* Was the list of Big Name Games renewed in the last week? The store's
 * front page then says "New Big Name Games in stock!" (0x0700aa). */
extern "C" int HasNewBigNameGames(CenterScene *scene) {
    CenterWork *work = gCenterWork;
    if (work->store.bigNameCount &&
        IsDateTextWithinLastWeek(scene, ((DatedName *)work->store.bigNameFile.name)->date))
        return 1;
    return 0;
}
