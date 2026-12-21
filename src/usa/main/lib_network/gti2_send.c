/* GameSpy gt2: sends a message of the game. */
#include "wwdiy/net_stack.h"

int gti2SendAppReliable();
int gti2SendAppUnreliable();

/* Sends the game's data, resent until it arrives if `reliable`. */
void gti2Send(Gt2Connection *connection, u8 *message, int length, int reliable) {
    if (reliable != 0) {
        gti2SendAppReliable(connection, message, length);
        return;
    }
    gti2SendAppUnreliable(connection, message, length);
}
