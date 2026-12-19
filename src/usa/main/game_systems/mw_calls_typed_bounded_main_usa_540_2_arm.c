/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBuiltinMnPath main_0202d188_usa_typed_bounded
#define GetBuiltinTPath main_0202d1dc_usa_typed_bounded
#define GetBuiltinTSPath main_0202d230_usa_typed_bounded
#define gBuiltinGamePaths target_020ba428
#define gBuiltinRecordPaths target_020ba158
#define gBuiltinComicPaths target_020ba2c0
#define gTemplateGamePaths target_020ba048
#define gTemplateRecordPaths target_020ba03c
#define gTemplateComicPaths target_020ba024
#define gScriptGuideFiles target_020ba054
#define gGuideRecordPaths target_020ba030
#define gGuideComicPaths target_020ba018
/* NAMES END */
#include "wwdiy/save.h"

/* The ROM paths of the built-in creations, by index: */
extern const char *const gBuiltinGamePaths[];   /* "G/Mn/MN00.GP" ...: the 90 games */
extern const char *const gBuiltinRecordPaths[];   /* "R/Mn/MN00.RP" ...: the 90 records */
extern const char *const gBuiltinComicPaths[];   /* "M/Mn/MN00.MP" ...: the 90 comics */
extern const char *const gTemplateGamePaths[];   /* "G/T/T00.GP" to T02 */
extern const char *const gTemplateRecordPaths[];   /* "R/T/T00.RP", three times */
extern const char *const gTemplateComicPaths[];   /* "M/T/T00.MP", three times */
extern const char *const gScriptGuideFiles[]; /* "G/TS/TS00.GP" to TS02 */
extern const char *const gGuideRecordPaths[];   /* "R/TS/TS00.RP", three times */
extern const char *const gGuideComicPaths[];   /* "M/TS/TS00.MP", three times */

/* The file of built-in item `index`: the games, records and comics that come
 * with the game (SaveRecord.itemStatus). */
const char *GetBuiltinMnPath(int kind, int index)
{
    switch (kind) {
    case SAVE_KIND_GAME:
        return gBuiltinGamePaths[index];
    case SAVE_KIND_RECORD:
        return gBuiltinRecordPaths[index];
    case SAVE_KIND_COMIC:
        return gBuiltinComicPaths[index];
    default:
        return 0;
    }
}

/* The file of a folder T creation, probably what the tutorial lessons start
 * from. */
const char *GetBuiltinTPath(int kind, int index)
{
    switch (kind) {
    case SAVE_KIND_GAME:
        return gTemplateGamePaths[index];
    case SAVE_KIND_RECORD:
        return gTemplateRecordPaths[index];
    case SAVE_KIND_COMIC:
        return gTemplateComicPaths[index];
    default:
        return 0;
    }
}

/* The file of a folder TS creation, the finished samples: the tutorials show
 * parts of the games as a guide (SCRIPT_OP_LOAD_GUIDE). */
const char *GetBuiltinTSPath(int kind, int index)
{
    switch (kind) {
    case SAVE_KIND_GAME:
        return gScriptGuideFiles[index];
    case SAVE_KIND_RECORD:
        return gGuideRecordPaths[index];
    case SAVE_KIND_COMIC:
        return gGuideComicPaths[index];
    default:
        return 0;
    }
}
