/* GameSpy serverbrowsing: servers waiting to be freed. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddServerToDeadlist main_020743d8_usa_context
#define SBServerSetNext target_02073918
/* NAMES END */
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
