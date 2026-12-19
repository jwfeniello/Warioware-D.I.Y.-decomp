/* GameSpy natneg: the per-frame work. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNThink main_0207084c_usa_m2c_abi_sweep_sp2p4_natural
#define gNegotiateList target_021cd454
#define NegotiateThink target_0207057c
#define ArrayLength target_0204f800
#define ArrayNth target_0204f808
/* NAMES END */
#include "wwdiy/net_stack.h"

int NegotiateThink();
extern void *gNegotiateList;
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
