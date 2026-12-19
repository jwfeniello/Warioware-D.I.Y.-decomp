/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasSendStopped ov005_021ff828_usa_field_widths
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Whether the link's sending handle is not at work: idle or failed. */
int HasSendStopped(CenterScene *scene) {
    int state;
    state = *(volatile int *)&(*(CenterLink *volatile *)&scene->link)->dataOut.send.base.state;
    switch (state) { case MP_HANDLE_IDLE: case MP_HANDLE_FAILED: return 1; default: return 0; }
}
