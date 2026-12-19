/* GameSpy natneg: the end of a negotiation. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartReport main_0206fe04_usa_refined
#define SendReportPacket target_0206fcb0
#define current_time target_02050664
#define NNCancel target_02070544
/* NAMES END */
#include "wwdiy/net_stack.h"

int SendReportPacket();
u32 current_time();
void NNCancel();

#define REPORT_RETRY_TIME 1000
#define REPORT_RETRY_COUNT 5

/* Records the result. Without a partner or a server there is nobody to
 * report to: the callback gets the result and the negotiation ends. Else the
 * report goes to the matchup server, repeated up to 5 times, a second apart. */
void StartReport(NatNegotiator *negotiator, int result, int socket, u8 *address) {
    negotiator->result = result;
    negotiator->resultSocket = socket;
    if (address != NULL) {
        struct AddressBytes {
            u8 bytes[8];
        };
        *(struct AddressBytes *)negotiator->resultAddress = *(struct AddressBytes *)address;
    }
    if (result == NN_RESULT_DEAD_PARTNER || result == NN_RESULT_NO_SERVER) {
        negotiator->state = NN_STATE_FINISHED;
        negotiator->completedCallback(negotiator->result, negotiator->resultSocket, negotiator->resultAddress,
                                      negotiator->userData);
        NNCancel(negotiator->cookie);
        return;
    }
    SendReportPacket(negotiator);
    negotiator->state = NN_STATE_REPORTING;
    negotiator->retryTime = (int)(current_time() + REPORT_RETRY_TIME);
    negotiator->retryCount = 0;
    negotiator->maxRetryCount = REPORT_RETRY_COUNT;
}
