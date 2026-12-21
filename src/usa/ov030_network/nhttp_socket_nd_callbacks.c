#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define NHTTP_DestroyRequest_ target_02246a50
int NHTTP_DestroyRequest_(HttpRequest *request);

/* Frees a request that was not sent, and its response. */
int NHTTP_DestroyRequest(HttpRequest *request)
{
    gNhttpFree(request->response);
    return NHTTPi_destroyRequestObject(request);
}

/* Accepts certificates with the error 0x8000 (probably: out of date; the DS's
 * clock may be wrong). */
u32 NHTTPi_CpsAuthCallback(u32 result)
{
    if ((result & 0x8000) != 0)
        result &= ~0x8000;
    return result;
}

void NHTTPi_SetSSLseed(void)
{
    OS_GetLowEntropyData(gNhttpSslSeed);
    CPS_SslAddRandomSeed(gNhttpSslSeed, 32);
}

/* Closes a socket and waits until it is really closed. */
int NHTTPi_SocWaitClose(HttpRequest *request, int socket)
{
    int result;

    for (result = SOC_Close(socket); result == SOCKET_IN_PROGRESS; result = SOC_Close(socket))
        OS_Sleep(500);
    return result;
}

extern int SOC_Recv(int socket, void *dest, int size, int flags);       /* receives */
extern int SOC_Send(int socket, const void *data, int size, int flags); /* sends */

/* What a failed socket call means: canceled, the end of the connection (0) or
 * an error. */
#define SOCKET_RESULT(request, result)                 \
    if (result < 0) {                                  \
        if (request->canceled != 0) {                  \
            return NHTTP_SOCKET_CANCELED;              \
        } else if (result == SOCKET_NOT_CONNECTED) {   \
            return 0;                                  \
        } else {                                       \
            return NHTTP_SOCKET_ERROR;                 \
        }                                              \
    }                                                  \
    return result

int NHTTPi_SocRecv(HttpRequest *request, int socket, void *dest, int size, int flags)
{
    int result;

    result = SOC_Recv(socket, dest, size, flags);
    SOCKET_RESULT(request, result);
}

int NHTTPi_SocSend(HttpRequest *request, int socket, const void *data, int size, int flags)
{
    int result;

    result = SOC_Send(socket, data, size, flags);
    SOCKET_RESULT(request, result);
}

/* Sets the three attributes by which the server's files are chosen. */
int DWCi_NdSetAttr(const char *attr1, const char *attr2, const char *attr3)
{
    DWCi_Ndi_lockGlobal();
    DWCi_Ndi_freeAttr();
    if (nd_setAttr(0, attr1) != 0 && nd_setAttr(1, attr2) != 0 && nd_setAttr(2, attr3) != 0) {
        DWCi_Ndi_unlockGlobal();
        return 1;
    } else {
        DWCi_Ndi_freeAttr();
        DWCi_Ndi_unlockGlobal();
        return 0;
    }
}

/* The value of a base64 character, -1 for any other. The server's base64 has
 * "." and "-" in place of "+" and "/". */
int nd_decodeChar(int text)
{
    u32 character = text;

    if (character >= 'A' && character <= 'Z')
        return character - 'A';
    if (character >= 'a' && character <= 'z')
        return character - ('a' - 26);
    if (character >= '0' && character <= '9')
        return character + (52 - '0');
    if (character == '.')
        return 62;
    if (character == '-')
        return 63;
    return -1;
}

/* How many bytes `length` characters of base64 hold at most. */
int DWCi_Ndi_getDecodeLenBASE64(int length)
{
    return (length >> 2) + ((length >> 2) << 1);
}

/* Gives a request up that was not sent. */
void nd_freeHttp(NdRequest *request, HttpRequest *http)
{
    NHTTP_DestroyRequest_(http);
    DWCi_Ndi_unprepareHttpCallback();
    gNdFree(request);
}

int DWCi_Ndi_initLockGlobal(void)
{
    OS_InitMutex(gNdMutex);
    return 1;
}

void DWCi_Ndi_freeLockGlobal(void)
{
}

int DWCi_Ndi_initHttpCallback(void)
{
    OS_InitMutex(gNdHttpMutex);
    gNdHttpBusy = 0;
    return 1;
}

void DWCi_Ndi_freeHttpCallback(void)
{
}

extern void DWC_ProcessGHTTP(void); /* runs the GameSpy HTTP requests */

/* Runs the game database client, once per frame. */
void DWC_GdbProcess(void)
{
    if (gsCoreIsShutdown() != 2)
        gsCoreThink(0);
    DWC_ProcessGHTTP();
}

/* Ends GameSpy's core. */
void DWCi_GdbShutdownGsCore(void)
{
    gsCoreShutdown();
    gsCoreThink(0);
    if (gsCoreIsShutdown() != 2)
        gsCoreThink(0);
}

/* GameSpy Sake's results of sakeStartup as GDB_ERROR_*, and the DWC error
 * they are reported as. */
int DWCi_GdbStartupResultToError(int sakeResult, int *dwcError)
{
    int error;

    switch (sakeResult) {
    case 0:
        *dwcError = GDB_DWC_NONE;
        error = GDB_ERROR_NONE;
        break;
    case 1:
        *dwcError = GDB_DWC_NETWORK;
        error = 2;
        break;
    case 2:
        *dwcError = GDB_DWC_NETWORK;
        error = 3;
        break;
    case 3:
        *dwcError = GDB_DWC_MEMORY;
        error = GDB_ERROR_MEMORY;
        break;
    default:
        error = GDB_ERROR_UNKNOWN;
        break;
    }
    return error;
}

/* The same for the start of a request. */
int DWCi_GdbStartRequestResultToError(int sakeResult, int *dwcError)
{
    int error;

    *dwcError = GDB_DWC_GDB;
    switch (sakeResult) {
    case 0:
        *dwcError = GDB_DWC_NONE;
        error = GDB_ERROR_NONE;
        break;
    case 1:
        error = 5;
        break;
    case 2:
        *dwcError = GDB_DWC_MEMORY;
        error = GDB_ERROR_MEMORY;
        break;
    case 3:
        error = 6;
        break;
    case 4:
        error = 7;
        break;
    case 5:
        error = 8;
        break;
    case 6:
        error = 9;
        break;
    case 7:
        error = 10;
        break;
    case 8:
        error = 11;
        break;
    case 9:
        error = 12;
        break;
    case 10:
        error = 13;
        break;
    case 11:
        error = 14;
        break;
    case 12:
        error = 15;
        break;
    case 13:
        error = 16;
        break;
    case 14:
        error = GDB_ERROR_UNKNOWN;
        break;
    default:
        error = GDB_ERROR_UNKNOWN;
        break;
    }
    return error;
}

/* The code DWCi_SetError gets: -40000, less 100 for each operation and 1 for
 * each error. */
int DWCi_GdbGetStartRequestErrorCode(int operation, int error)
{
    return -40000 - (error + 100 * operation);
}

/* The answer to an uploaded file as GDB_RESULT_*. */
int DWCi_GdbFileResultToAsyncResult(int fileResult, int *dwcError)
{
    int result;

    *dwcError = GDB_DWC_GDB;
    switch (fileResult) {
    case 0:
        *dwcError = GDB_DWC_NONE;
        result = GDB_RESULT_SUCCESS;
        break;
    case 1:
        result = 23;
        break;
    case 2:
        result = 24;
        break;
    case 3:
        result = 25;
        break;
    case 4:
        result = 26;
        break;
    case 5:
        result = 27;
        break;
    case 6:
        result = 31;
        break;
    case 7:
        result = GDB_RESULT_FILE_UNKNOWN;
        break;
    default:
        result = GDB_RESULT_FILE_UNKNOWN;
        break;
    }
    return result;
}

/* As DWCi_GdbGetStartRequestErrorCode, 50 further, for an answer. */
int DWCi_GdbGetRequestResultErrorCode(int operation, int result)
{
    return -40000 - (result + 100 * operation + 50);
}
