#include "wwdiy/company.h"
#include "wwdiy/decls/main_system.h"

/* Declared without parameters, as the matched code was built. */
int SetRomDirectory();
int LoadScreenTilemap();
/* File name tables (.NSCR names in Menu/Company), one per tilemap array. */
extern const char *LoadCompanyTilemaps_data_021eb760[];  /* hintTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb818[];  /* classTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb838[];  /* dojoTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb998[];  /* problemTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb9a8[];  /* tilemaps3074 */
extern const char *LoadCompanyTilemaps_data_021eb9b8[];  /* stepTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb9c8[];  /* jobTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb9d8[];  /* lessonTilemaps */
extern const char *LoadCompanyTilemaps_data_021eb9ec[];  /* lobbyTilemaps */
extern const char *LoadCompanyTilemaps_data_021eba20[];  /* tilemaps2E58 */
extern const char *LoadCompanyTilemaps_data_021eba4c[];  /* resultTilemaps */
extern int str_Menu_Company;            /* "Menu/Company" */
extern int str_Menu_Misc_ov004;            /* "Menu/Misc" */
extern int str_MBaseWindow1_NSCR_ov004;            /* "MBaseWindow1.NSCR" */
extern int str_MBaseWindow2_NSCR_ov004;            /* "MBaseWindow2.NSCR" */
extern int str_CompanyBDojoTRoll_NCLR;            /* "CompanyBDojoTRoll.NCLR" */
extern int str_CompanyBDojoBRoll_NCLR;            /* "CompanyBDojoBRoll.NCLR" */

/* Loads the tilemaps of every room (from Menu/Misc the two window frames,
 * from Menu/Company the rest) and the two "Roll" palettes. */
void LoadCompanyTilemaps(CompanyScene *scene) {
    int i;

    SetRomDirectory(&str_Menu_Misc_ov004);
    LoadScreenTilemap(&scene->windowTilemap1, &str_MBaseWindow1_NSCR_ov004, 0, 0);
    LoadScreenTilemap(&scene->windowTilemap2, &str_MBaseWindow2_NSCR_ov004, 0, 0);
    SetRomDirectory(&str_Menu_Company);
    i = 0;
    do {
        LoadScreenTilemap(&scene->lobbyTilemaps[i], LoadCompanyTilemaps_data_021eb9ec[i], 0, 0);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        LoadScreenTilemap(&scene->jobTilemaps[i], LoadCompanyTilemaps_data_021eb9c8[i], 0, 0);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        LoadScreenTilemap(&scene->classTilemaps[i], LoadCompanyTilemaps_data_021eb818[i], 0, 0);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        LoadScreenTilemap(&scene->lessonTilemaps[i], LoadCompanyTilemaps_data_021eb9d8[i], 0, 0);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        LoadScreenTilemap(&scene->stepTilemaps[i], LoadCompanyTilemaps_data_021eb9b8[i], 0, 0);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        LoadScreenTilemap(&scene->dojoTilemaps[i], LoadCompanyTilemaps_data_021eb838[i], 0, 0);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        LoadScreenTilemap(&scene->problemTilemaps[i], LoadCompanyTilemaps_data_021eb998[i], 0, 0);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        LoadScreenTilemap(&scene->tilemaps2E58[i], LoadCompanyTilemaps_data_021eba20[i], 0, 0);
        i += 1;
    } while (i < 11);
    i = 0;
    do {
        LoadScreenTilemap(&scene->hintTilemaps[i], LoadCompanyTilemaps_data_021eb760[i], 0, 0);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        LoadScreenTilemap(&scene->resultTilemaps[i], LoadCompanyTilemaps_data_021eba4c[i], 0, 0);
        i += 1;
    } while (i < 14);
    i = 0;
    do {
        LoadScreenTilemap(&scene->tilemaps3074[i], LoadCompanyTilemaps_data_021eb9a8[i], 0, 0);
        i += 1;
    } while (i < 4);
    LoadPaletteFile(scene->palettes[0], &str_CompanyBDojoTRoll_NCLR, 0);
    LoadPaletteFile(scene->palettes[1], &str_CompanyBDojoBRoll_NCLR, 0);
}
