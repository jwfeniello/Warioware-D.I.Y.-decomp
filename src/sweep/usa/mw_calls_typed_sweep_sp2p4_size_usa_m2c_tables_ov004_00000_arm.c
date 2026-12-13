/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCompanyTilemaps ov004_021e30c0_usa_m2c_tables_sweep_sp2p4_array23_s
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define LoadSceneResourceDefault target_02007a58
/* NAMES END */
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
int LoadTwoResources();
int LoadSceneResourceDefault();
int LoadScreenTilemap();
/* File name tables (.NSCR names in Menu/Company), one per tilemap array. */
extern const char *target_021eb760[];  /* hintTilemaps */
extern const char *target_021eb818[];  /* classTilemaps */
extern const char *target_021eb838[];  /* dojoTilemaps */
extern const char *target_021eb998[];  /* problemTilemaps */
extern const char *target_021eb9a8[];  /* tilemaps3074 */
extern const char *target_021eb9b8[];  /* stepTilemaps */
extern const char *target_021eb9c8[];  /* jobTilemaps */
extern const char *target_021eb9d8[];  /* lessonTilemaps */
extern const char *target_021eb9ec[];  /* lobbyTilemaps */
extern const char *target_021eba20[];  /* tilemaps2E58 */
extern const char *target_021eba4c[];  /* resultTilemaps */
extern int target_021f0db8;            /* "Menu/Company" */
extern int target_021f1030;            /* "Menu/Misc" */
extern int target_021f103c;            /* "MBaseWindow1.NSCR" */
extern int target_021f1050;            /* "MBaseWindow2.NSCR" */
extern int target_021f1064;            /* "CompanyBDojoTRoll.NCLR" */
extern int target_021f107c;            /* "CompanyBDojoBRoll.NCLR" */

/* Loads the tilemaps of every room (from Menu/Misc the two window frames,
 * from Menu/Company the rest) and the two "Roll" palettes. */
void LoadCompanyTilemaps(CompanyScene *scene) {
    int i;

    LoadTwoResources(&target_021f1030);
    LoadScreenTilemap(&scene->windowTilemap1, &target_021f103c, 0, 0);
    LoadScreenTilemap(&scene->windowTilemap2, &target_021f1050, 0, 0);
    LoadTwoResources(&target_021f0db8);
    i = 0;
    do {
        LoadScreenTilemap(&scene->lobbyTilemaps[i], target_021eb9ec[i], 0, 0);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        LoadScreenTilemap(&scene->jobTilemaps[i], target_021eb9c8[i], 0, 0);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        LoadScreenTilemap(&scene->classTilemaps[i], target_021eb818[i], 0, 0);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        LoadScreenTilemap(&scene->lessonTilemaps[i], target_021eb9d8[i], 0, 0);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        LoadScreenTilemap(&scene->stepTilemaps[i], target_021eb9b8[i], 0, 0);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        LoadScreenTilemap(&scene->dojoTilemaps[i], target_021eb838[i], 0, 0);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        LoadScreenTilemap(&scene->problemTilemaps[i], target_021eb998[i], 0, 0);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        LoadScreenTilemap(&scene->tilemaps2E58[i], target_021eba20[i], 0, 0);
        i += 1;
    } while (i < 11);
    i = 0;
    do {
        LoadScreenTilemap(&scene->hintTilemaps[i], target_021eb760[i], 0, 0);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        LoadScreenTilemap(&scene->resultTilemaps[i], target_021eba4c[i], 0, 0);
        i += 1;
    } while (i < 14);
    i = 0;
    do {
        LoadScreenTilemap(&scene->tilemaps3074[i], target_021eb9a8[i], 0, 0);
        i += 1;
    } while (i < 4);
    LoadSceneResourceDefault(scene->palettes[0], &target_021f1064, 0);
    LoadSceneResourceDefault(scene->palettes[1], &target_021f107c, 0);
}
