/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasNewThemeGames ov005_021efbbc_usa_HasMatchingTransferRecord
#define IsDateTextWithinLastWeek target_021efae8
/* NAMES END */
#include "wwdiy/center.h"
/* The theme files seen as dated names, one CenterNdFile apart. */
struct DatedFile {
    char head[CENTER_FILE_DATE];
    char date[sizeof(CenterNdFile) - CENTER_FILE_DATE];
};
extern "C" {
extern CenterWork *gCenterWork;
int IsDateTextWithinLastWeek(CenterScene *scene, char *date);
}

/* Did the winners of a theme arrive in the last week? The store's front
 * page then says "New Theme Games in stock! (Theme #{0})" (0x0700ac). */
extern "C" int HasNewThemeGames(CenterScene *scene) {
    for (int i = 0; i < (int)gCenterWork->store.themeCount; ++i) {
        if (gCenterWork->store.themeItemCounts[i] &&
            IsDateTextWithinLastWeek(scene, ((DatedFile *)gCenterWork->store.themeFiles)[i].date))
            return 1;
    }
    return 0;
}
