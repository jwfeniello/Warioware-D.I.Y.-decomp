/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbInitialize ov030_0224a894_usa_m2c_sweep_sp2p4_frame_1c
#define gGdb target_022568b0
#define gsCoreInitialize target_02051628
#define DWC_InitGHTTP target_02222750
#define DWCi_GdbPrintf target_0224b108
#define str_DWCi_GetLoginTicket_failed target_022522d4
#define DWCi_SetError target_02215b6c
#define DWCi_GdbGetStartRequestErrorCode target_0224b8b4
#define sakeStartup target_020764d8
#define str_sakeStartup_failed_d target_022522f4
#define DWCi_GdbShutdownGsCore target_0224b220
#define DWCi_GdbHandleStartupResult target_0224b8cc
#define sakeSetGame target_02076540
#define sakeSetProfile target_02076574
/* NAMES END */
#include "wwdiy/dwc_move.h"

extern int target_02218e24(char *ticket); /* DWCi_GetLoginTicket */
extern void gsCoreInitialize(void);        /* starts GameSpy's core */
extern void DWC_InitGHTTP(int useProxy); /* starts the GameSpy HTTP requests; the argument is probable */
extern char target_021ccdd4[], target_021cced4[]; /* GameSpy's name and secret key of the game */

/* Starts the game database client for GameSpy game `gameId`, as the player of
 * `user`, who has to be logged in. Returns enum GdbError. */
int DWC_GdbInitialize(int gameId, const UserData *user)
{
    struct {
        char text[28];
    } ticket;
    int sakeResult;

    if (gGdb.state != GDB_STATE_NOT_INITIALIZED) {
        return GDB_ERROR_ALREADY_INITIALIZED;
    }
    if (target_02218e24(ticket.text) == 0) {
        DWCi_GdbPrintf(225, str_DWCi_GetLoginTicket_failed);
        DWCi_SetError(GDB_DWC_NETWORK, DWCi_GdbGetStartRequestErrorCode(GDB_INITIALIZE, GDB_ERROR_LOGIN_TICKET));
        return GDB_ERROR_LOGIN_TICKET;
    }
    gsCoreInitialize();
    sakeResult = sakeStartup(&gGdb.sake);
    if (sakeResult != 0) {
        DWCi_GdbPrintf(237, str_sakeStartup_failed_d, sakeResult);
        DWCi_GdbShutdownGsCore();
        return DWCi_GdbHandleStartupResult(sakeResult);
    }
    sakeSetGame(gGdb.sake, target_021ccdd4, gameId, target_021cced4);
    sakeSetProfile(gGdb.sake, user->profileId, ticket.text);
    DWC_InitGHTTP(0);
    gGdb.state = GDB_STATE_READY;
    gGdb.result = GDB_RESULT_NONE;
    gGdb.operation = GDB_NONE;
    return GDB_ERROR_NONE;
}
