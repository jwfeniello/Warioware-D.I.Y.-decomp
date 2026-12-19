/* GameSpy sake: address of a file to download. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeGetFileDownloadURL main_02076704_usa_compare_order
#define str_http_s_sake_gs_nintendowifi_net_SakeFileServer_d target_020c7028
#define OS_SNPrintf target_02092cfc
/* NAMES END */
#include "wwdiy/net_stack.h"

extern const char str_http_s_sake_gs_nintendowifi_net_SakeFileServer_d[];
extern int OS_SNPrintf();

/* Writes the URL of file `fileId` into `url` (0x80 bytes). 0 when the game
 * or the profile was not set yet, or the URL is too long. */
int sakeGetFileDownloadURL(SakeState *sake, int fileId, char *url) {
    int profileId;
    int gameId;
    int requestedFileId;

    if (!((sake != NULL) && (url != NULL) && (sake->isGameAuthenticated != 0) &&
          (sake->isProfileAuthenticated != 0)))
        return 0;

    requestedFileId = fileId;
    gameId = sake->gameId;
    profileId = sake->profileId;
    if (0 <= OS_SNPrintf(url, SAKE_MAX_URL_SIZE, str_http_s_sake_gs_nintendowifi_net_SakeFileServer_d, sake->gameName,
                         requestedFileId, gameId, profileId)) {
        return 1;
    }
    return 0;
}
