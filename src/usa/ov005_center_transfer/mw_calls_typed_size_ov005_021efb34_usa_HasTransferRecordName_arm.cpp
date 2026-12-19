/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasNewWeeklyGames ov005_021efb34_usa_HasTransferRecordName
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

/* Was the list of Weekly Games renewed in the last week? The store's front
 * page then says "New Weekly Games in stock! ({0}/{1})" (0x0700ad). */
extern "C" int HasNewWeeklyGames(CenterScene *scene) {
    CenterWork *work = gCenterWork;
    if (work->store.weeklyCount &&
        IsDateTextWithinLastWeek(scene, ((DatedName *)work->store.weeklyFile.name)->date))
        return 1;
    return 0;
}
