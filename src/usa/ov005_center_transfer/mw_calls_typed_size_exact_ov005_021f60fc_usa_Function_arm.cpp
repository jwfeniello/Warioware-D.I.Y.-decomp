/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestStoreGame ov005_021f60fc_usa_Function
#define sprintf target_020ab084
#define strcat target_020ab540
#define gCenterWeeklyPrefix target_02203ae8
#define gCenterBigNamePrefix target_02203af4
#define gCenterThemePrefix target_02203ae4
#define str_03d_022084c8 target_022084c8
#define str_03d_022084d0 target_022084d0
#define GetWeeklyFileSize target_021f09b0
#define GetWeeklyFileNumber target_021f09f4
#define GetBigNameFileNumber target_021f0b54
#define GetBigNameLastDay target_021f0bbc
#define DecodeStoreDate target_021eff84
#define GetStoreThemeNumber target_021f0d7c
#define GetThemeFileSize target_021f0cf0
#define GetThemeFileNumber target_021f0d38
#define ParseDateText target_021de888
#define CompareDates target_021de788
#define MarkStoreGameOutOfStock target_021effe0
#define MI_CpuFill8 target_0209561c
#define strcpy target_020ab428
#define GetTransferHolder target_020263b8
#define Transfer_SetNdAttributes target_02026738
#define Transfer_RequestFile target_020267b0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
extern "C" char target_022082b0[]; /* "" */
extern "C" char gCenterWeeklyPrefix[]; /* "WB" */
extern "C" char gCenterBigNamePrefix[]; /* "FB" */
extern "C" char gCenterThemePrefix[]; /* "TB" */
extern "C" char str_03d_022084c8[]; /* "%03d" */
extern "C" char str_03d_022084d0[]; /* "_%03d" */

extern "C" unsigned int *GetWeeklyFileSize(CenterScene *, int item);
extern "C" u8 *GetWeeklyFileNumber(CenterScene *, int item);
extern "C" unsigned int *target_021f0b10(CenterScene *, int item); /* GetBigNameFileSize */
extern "C" u8 *GetBigNameFileNumber(CenterScene *, int item);
extern "C" int GetBigNameLastDay(CenterScene *, int item);
extern "C" void DecodeStoreDate(CenterScene *, int *year, int *month, int *day, int date);
extern "C" unsigned int GetStoreThemeNumber(CenterScene *, int theme);
extern "C" unsigned int *GetThemeFileSize(CenterScene *, int theme, int item);
extern "C" u8 *GetThemeFileNumber(CenterScene *, int theme, int item);
extern "C" void ParseDateText(int *year, int *month, int *day, void *text);
extern "C" int CompareDates(int, int, int, int, int, int);
extern "C" void MarkStoreGameOutOfStock(CenterScene *);
extern "C" void MI_CpuFill8(void *, int, unsigned int);
extern "C" void strcpy(char *, const char *);
extern "C" void sprintf(char *, const char *, unsigned int);
extern "C" void strcat(char *, const char *);
extern "C" void *GetTransferHolder(void);
extern "C" void Transfer_SetNdAttributes(void *, void *, void *, void *);
extern "C" void Transfer_RequestFile(void *, void *file, void *buffer, unsigned int);

/* A theme's file, with the second date of its name. */
struct ThemeFile { char head[CENTER_FILE_END_DATE]; char endDate[sizeof(CenterNdFile) - CENTER_FILE_END_DATE]; };

/* Asks the download service for the selected game's file: "WB012", "FB003",
 * or "TB005_002" (theme, game). A Big Name game after its last day, or a
 * theme's after the theme's second date, is marked "Out of Stock" instead.
 * Returns 0 when nothing was asked. */
extern "C" int RequestStoreGame(CenterScene *scene)
{
    CenterWork *work = gCenterWork;
    int year, month, day;
    char digits[16];
    void *worker;
    char *file;
    const char *prefix;
    unsigned int size, number, themeGame;
    int item;

    item = work->store.item;

    if (item < 0)
        goto fail;
    year = 0;
    month = 0;
    day = 0;
    size = 0;
    number = 0;
    themeGame = 0;
    file = (char *)&work->store.gameFile;
    prefix = target_022082b0;
    switch (work->store.tab) {
    case CENTER_TAB_WEEKLY:
        prefix = gCenterWeeklyPrefix;
        size = *GetWeeklyFileSize(scene, item);
        number = *GetWeeklyFileNumber(scene, item);
        break;
    case CENTER_TAB_BIG_NAMES:
        prefix = gCenterBigNamePrefix;
        size = *target_021f0b10(scene, item);
        number = *GetBigNameFileNumber(scene, item);
        DecodeStoreDate(scene, &year, &month, &day, GetBigNameLastDay(scene, item));
        break;
    case CENTER_TAB_THEMES: {
        CenterWork *w;
        prefix = gCenterThemePrefix;
        number = GetStoreThemeNumber(scene, work->store.theme);
        size = *GetThemeFileSize(scene, gCenterWork->store.theme, item);
        themeGame = *GetThemeFileNumber(scene, gCenterWork->store.theme, item);
        w = gCenterWork;
        ParseDateText(&year, &month, &day, ((ThemeFile *)w->store.themeFiles)[w->store.theme].endDate);
        break;
    }
    }
    if (year != 0 && year != CENTER_YEAR_BASE) {
        CenterWork *w = gCenterWork;
        if (CompareDates(w->year + CENTER_YEAR_BASE, w->month, w->day, year, month, day) < 0) {
            MarkStoreGameOutOfStock(scene);
            goto fail;
        }
    }
    MI_CpuFill8(file, 0, sizeof(CenterNdFile));
    strcpy(file, prefix);
    if (number > 999)
        number = 999;
    sprintf(digits, str_03d_022084c8, number);
    strcat(file, digits);
    if (themeGame != 0) {
        sprintf(digits, str_03d_022084d0, themeGame);
        strcat(file, digits);
    }
    ((CenterNdFile *)file)->size = size;
    worker = GetTransferHolder();
    Transfer_SetNdAttributes(worker, ((CenterNdFile *)file)->attributes[0],
                               ((CenterNdFile *)file)->attributes[1], ((CenterNdFile *)file)->attributes[2]);
    Transfer_RequestFile(worker, file, scene->transferBuffer, sizeof(scene->transferBuffer));
    return 1;
fail:
    return 0;
}
