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
