/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_http_s_sake_gs_nintendowifi_net_SakeFileServer_u target_020c7084
#define OS_SNPrintf target_02092cfc
#define str_http_s_sake_gs_nintendowifi_net_SakeFileServer_d target_020c7028
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

/* GameSpy SAKE file upload URL. */

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK str_http_s_sake_gs_nintendowifi_net_SakeFileServer_d;
extern M2C_UNK str_http_s_sake_gs_nintendowifi_net_SakeFileServer_u;
extern s32 OS_SNPrintf();

s32 main_02076770_usa_sakeGetFileUploadURL(void *service, s8 *url) {
    M2C_UNK profileId;
    M2C_UNK gameId;

    if (!((service != NULL) && (url != NULL) && (M2C_FIELD(service, s32 *, 0) != 0) &&
          (M2C_FIELD(service, s32 *, 0x24) != 0)))
        return 0;

    gameId = M2C_FIELD(service, s32 *, 0x14);
    profileId = M2C_FIELD(service, s32 *, 0x28);
    if (0 <= OS_SNPrintf(url, 0x80U, &str_http_s_sake_gs_nintendowifi_net_SakeFileServer_u, service + 4, gameId, profileId)) {
        return 1;
    }
    return 0;
}
