/* GameSpy natneg: the per-frame work. */
#include "wwdiy/net_stack.h"
#include "wwdiy/decls/main_data.h"

int NegotiateThink();
int ArrayLength();
int ArrayNth();

/* Runs every negotiation, last first, since one that ends leaves the list.
 * Without any it still runs once, to look for packets. */
void NNThink(void) {
    int i;

    if ((gNegotiateList == 0) || (ArrayLength() == 0)) {
        NegotiateThink(NULL);
        return;
    }
    i = ArrayLength(gNegotiateList) - 1;
    if (i < 0) {
        return;
    }
    do {
        ArrayNth(gNegotiateList, i);
        NegotiateThink();
        i -= 1;
    } while (i >= 0);
}
