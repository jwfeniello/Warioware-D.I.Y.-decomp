/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreHandlesDone ov005_021fe940_usa_m2c_sweep_sp2p4_natural
#define AreHandlesDoneB ov005_021ffa80_usa_m2c_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Whether the link's transfers are done: the sending and/or the receiving
 * handle of the data (`commands` 0) or of the commands. A handle that is idle
 * or failed marks the link as failed, which WatchLinkErrors reports. */
int AreHandlesDone(CenterScene *scene, int commands, int send, int receive) {
    int receiveState;
    int sendState;
    int sendDone;
    int receiveDone;
    int failed;
    MpSRHandle *receiver;
    MpSRHandle *sender;

    if (send == 0) {
        sendDone = 1;
    } else {
        sendDone = 0;
    }
    if (receive == 0) {
        receiveDone = 1;
    } else {
        receiveDone = 0;
    }
    failed = 0;
    if (send != 0) {
        if (commands != 0) {
            sender = (MpSRHandle *) &scene->link->commandOut;
        } else {
            sender = (MpSRHandle *) &scene->link->dataOut;
        }
        sendState = sender->state;
        switch (sendState) {
        case MP_HANDLE_DONE:
            sendDone = 1;
            break;
        case MP_HANDLE_IDLE:
        case MP_HANDLE_FAILED:
            failed = 1;
            break;
        }
    }
    if (receive != 0) {
        if (commands != 0) {
            receiver = (MpSRHandle *) &scene->link->commandIn;
        } else {
            receiver = (MpSRHandle *) &scene->link->dataIn;
        }
        receiveState = receiver->state;
        switch (receiveState) {
        case MP_HANDLE_DONE:
            receiveDone = 1;
            break;
        case MP_HANDLE_IDLE:
        case MP_HANDLE_FAILED:
            failed = 1;
            break;
        }
    }
    if (failed != 0) {
        scene->linkFailed = 1;
    }
    if ((sendDone != 0) && (receiveDone != 0)) {
        return 1;
    }
    return 0;
}

/* The same with the arguments in another order. */
int AreHandlesDoneB(CenterScene *scene, int send, int receive, int commands) {
    int sendState;
    int receiveState;
    int sendDone;
    int receiveDone;
    int failed;
    MpSRHandle *sender;
    MpSRHandle *receiver;

    sendDone = 0;
    receiveDone = 0;
    failed = 0;
    if (send != 0) {
        if (commands != 0) {
            sender = (MpSRHandle *) &scene->link->commandOut;
        } else {
            sender = (MpSRHandle *) &scene->link->dataOut;
        }
        sendState = sender->state;
        switch (sendState) {
        case MP_HANDLE_DONE:
            sendDone = 1;
            break;
        case MP_HANDLE_IDLE:
        case MP_HANDLE_FAILED:
            failed = 1;
            break;
        }
    } else {
        sendDone = 1;
    }
    if (receive != 0) {
        if (commands != 0) {
            receiver = (MpSRHandle *) &scene->link->commandIn;
        } else {
            receiver = (MpSRHandle *) &scene->link->dataIn;
        }
        receiveState = receiver->state;
        switch (receiveState) {
        case MP_HANDLE_DONE:
            receiveDone = 1;
            break;
        case MP_HANDLE_IDLE:
        case MP_HANDLE_FAILED:
            failed = 1;
            break;
        }
    } else {
        receiveDone = 1;
    }
    if (failed != 0) {
        scene->linkFailed = 1;
    }
    if ((sendDone != 0) && (receiveDone != 0)) {
        return 1;
    }
    return 0;
}
