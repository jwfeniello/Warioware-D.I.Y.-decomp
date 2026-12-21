/* GameSpy serverbrowsing: servers waiting to be freed. */
#include "wwdiy/net_stack.h"

int SBServerSetNext();

/* Puts a removed server in front of the list of servers to free. */
void AddServerToDeadlist(SBServerList *list, SBServer *server) {
    SBServer *first;

    first = list->deadList;
    if (first == 0) {
        SBServerSetNext(server, 0);
    } else {
        SBServerSetNext(server, first);
    }
    list->deadList = server;
}
