/* GameSpy qr2: address checks of query senders. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define qr2_expire_ip_verify main_020722a8_usa_m2c_sweep_sp2p4_natural_s
#define current_time target_02050664
/* NAMES END */
#include "wwdiy/net_stack.h"

u32 current_time();

#define IP_VERIFY_TIME 4000

/* Frees the challenges that were not answered within 4 seconds. */
void qr2_expire_ip_verify(Qr2Record *record) {
    int i;
    u32 now;

    i = 0;
    now = current_time();
    do {
        if ((record->ipVerify[i].address != 0) && ((u32)(now - record->ipVerify[i].createTime) > IP_VERIFY_TIME)) {
            record->ipVerify[i].address = 0;
        }
        i += 1;
    } while (i < QR2_IP_VERIFY_COUNT);
}
