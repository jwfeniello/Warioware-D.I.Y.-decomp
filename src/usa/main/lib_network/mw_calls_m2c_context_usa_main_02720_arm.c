/* GameSpy gt2: sends a message of the game. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2Send main_0206e840_usa_context
#define gti2SendAppReliable target_0206e100
#define gti2SendAppUnreliable target_0206e4a0
/* NAMES END */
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
