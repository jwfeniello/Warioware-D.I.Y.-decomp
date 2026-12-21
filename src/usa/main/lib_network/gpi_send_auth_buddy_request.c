/* GameSpy GP: accepting a buddy request. */
#include "wwdiy/gamespy.h"

void gpiAppendStringToBuffer(GPIConnection **connection, GPIBuffer *buffer, const char *text);
void gpiAppendIntToBuffer(GPIConnection **connection, GPIBuffer *buffer, int value);
extern char str_authadd[];
extern char str_sesskey_020c4a08[];
extern char str_fromprofileid[];
extern char str_sig_020c4a24[];
extern char str_final_020c4a2c[];

/* Tells the server that this profile may have us as a buddy; the signature
 * came with its request. */
int gpiSendAuthBuddyRequest(GPIConnection **connection, GPIProfile *profile)
{
    GPIConnection *client = *connection;

    gpiAppendStringToBuffer(connection, &client->outputBuffer, str_authadd);
    gpiAppendStringToBuffer(connection, &client->outputBuffer, str_sesskey_020c4a08);
    gpiAppendIntToBuffer(connection, &client->outputBuffer, client->sessionKey);
    gpiAppendStringToBuffer(connection, &client->outputBuffer, str_fromprofileid);
    gpiAppendIntToBuffer(connection, &client->outputBuffer, profile->profileId);
    gpiAppendStringToBuffer(connection, &client->outputBuffer, str_sig_020c4a24);
    gpiAppendStringToBuffer(connection, &client->outputBuffer, profile->authSig);
    gpiAppendStringToBuffer(connection, &client->outputBuffer, str_final_020c4a2c);
    return GP_NO_ERROR;
}
