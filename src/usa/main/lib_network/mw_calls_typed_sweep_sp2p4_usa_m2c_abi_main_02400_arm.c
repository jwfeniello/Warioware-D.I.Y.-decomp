/* GameSpy ghttp: the type of a post, and two states of a request. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiPostGetContentType main_0205a75c_usa_m2c_abi_sweep_sp2p4_natural
#define ghiDoLookupPending main_0205bfe0_usa_m2c_abi_sweep_sp2p4_natural
#define ghiDoWaiting main_0205c7e8_usa_m2c_abi_sweep_sp2p4_natural
#define ghiCallProgressCallback target_020574bc
#define str_empty_020c4500 target_020c4500
#define str_application_dime target_020c4504
#define str_multipart_form_data_boundary_Qr4G823s23d_7d118e0 target_020c4518
#define str_text_xml target_020c455c
#define str_application_x_www_form_urlencoded target_020c4568
#define GOAGetLastError target_020501f4
#define GSISocketSelect target_02050204
#define gsiGetResolvedIP target_020505d0
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

extern char str_empty_020c4500[];
extern char str_application_dime[];
extern char str_multipart_form_data_boundary_Qr4G823s23d_7d118e0[];
extern char str_text_xml[];
extern char str_application_x_www_form_urlencoded[];

void ghiCallProgressCallback(GHIConnection *connection, const char *data, int length);
int GOAGetLastError(int socket);
int GSISocketSelect(int socket, int *canRead, int *canWrite, int *hasError);
int gsiGetResolvedIP(GSResolveHandle *handle);

/* Text of a request's Content-Type header. */
const char *ghiPostGetContentType(GHIConnection *connection)
{
    GHIPost *post = connection->post;

    if (post == NULL)
        return str_empty_020c4500;
    if (post->useDIME != 0)
        return str_application_dime;
    if (post->hasFiles != 0)
        return str_multipart_form_data_boundary_Qr4G823s23d_7d118e0;
    if (post->hasSoap != 0)
        return str_text_xml;
    return str_application_x_www_form_urlencoded;
}

/* GHTTPLookupPending: takes the server's address over once it is known. */
void ghiDoLookupPending(GHIConnection *connection)
{
    connection->serverIP = gsiGetResolvedIP(connection->lookup);
    if (connection->serverIP == -1) {
        connection->lookup = NULL;
        connection->completed = 1;
        connection->result = GHTTPHostLookupFailed;
        return;
    }
    if (connection->serverIP == 0) {
        connection->state = GHTTPLookupPending;
        ghiCallProgressCallback(connection, NULL, 0);
        return;
    }
    connection->lookup = NULL;
    connection->state = GHTTPConnecting;
    ghiCallProgressCallback(connection, NULL, 0);
}

/* GHTTPWaiting: until the first byte of the answer arrives. */
void ghiDoWaiting(GHIConnection *connection)
{
    int canRead;
    int hasError;
    int result = GSISocketSelect(connection->socket, &canRead, NULL, &hasError);

    if (result == -1 || (result == 1 && hasError != 0)) {
        connection->completed = 1;
        connection->result = GHTTPSocketFailed;
        connection->socketError = result != -1 ? 0 : GOAGetLastError(connection->socket);
        return;
    }
    if (result != 1)
        return;
    if (canRead == 0)
        return;
    connection->state = GHTTPReceivingStatus;
    ghiCallProgressCallback(connection, NULL, 0);
}
