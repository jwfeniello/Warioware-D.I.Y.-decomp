/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetWeeklyGamesDate ov005_021efc30_usa_related_routine
#define ParseDateText target_021de888
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;
extern int ParseDateText(int *year, int *month, int *day, char *text);

/* The month and day of the list of Weekly Games, from its file name (left
 * alone when there is no list). */
void GetWeeklyGamesDate(CenterScene *scene, int *month, int *day) {
    /* Not used, but the code loads gCenterWork twice. */
    CenterWork *work = gCenterWork;
    int count = gCenterWork->store.weeklyCount;
    if (count <= 0)
        return;
    ParseDateText(0, month, day,
                      (char *)((int)gCenterWork->store.weeklyFile.name + CENTER_FILE_DATE));
}
