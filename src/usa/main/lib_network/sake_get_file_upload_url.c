/* GameSpy sake: address for uploading a file. */
#include "wwdiy/net_stack.h"

extern const char str_http_s_sake_gs_nintendowifi_net_SakeFileServer_u[];
extern int OS_SNPrintf();

/* Writes the URL that takes uploads of this profile into `url` (0x80 bytes);
 * returns 0 under the same conditions as the download. */
int sakeGetFileUploadURL(SakeState *sake, char *url) {
    int profileId;
    int gameId;

    if (!((sake != NULL) && (url != NULL) && (sake->isGameAuthenticated != 0) &&
          (sake->isProfileAuthenticated != 0)))
        return 0;

    gameId = sake->gameId;
    profileId = sake->profileId;
    if (0 <= OS_SNPrintf(url, SAKE_MAX_URL_SIZE, str_http_s_sake_gs_nintendowifi_net_SakeFileServer_u, sake->gameName,
                         gameId, profileId)) {
        return 1;
    }
    return 0;
}
