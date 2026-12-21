#include "wwdiy/center_exchange.h"

/* The same for the receiving handle. */
int HasReceiveStopped(CenterScene *scene) {
    int state;
    state = *(volatile int *)&(*(CenterLink *volatile *)&scene->link)->dataIn.recv.base.state;
    switch (state) { case MP_HANDLE_IDLE: case MP_HANDLE_FAILED: return 1; default: return 0; }
}
