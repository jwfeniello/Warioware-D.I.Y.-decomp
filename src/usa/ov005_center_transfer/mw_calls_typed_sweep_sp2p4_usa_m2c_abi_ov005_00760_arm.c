/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkControl ov005_022026c4_usa_m2c_abi_sweep_sp2p4_natural
#define GetReceiveBody ov005_02202954_usa_m2c_abi_sweep_sp2p4_natural
#define GetSendBody ov005_022029dc_usa_m2c_abi_sweep_sp2p4_natural
#define GetReceiveBuffer target_02202904
#define GetSendBuffer target_0220298c
#define MoveSelectionMark target_022026f8
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern int GetReceiveBuffer();       /* GetReceiveBuffer */
extern int GetSendBuffer();       /* GetSendBuffer */
void MoveSelectionMark();

/* Moves the red frame to a control; each list that can hold one has a copy of
 * the frame. */
void MarkControl(CenterScene *scene, MenuSprite *control) {
    int i;

    if (control == 0) {
        return;
    }
    i = 0;
    do {
        MoveSelectionMark(scene, control, i);
        i += 1;
    } while (i < 4);
}

/* Where the body of a creation being received goes, behind its header, and
 * the most it can take. */
int GetReceiveBody(int scene, void **kind, int *size) {
    int total;
    int body;

    total = 0;
    body = GetReceiveBuffer(scene, kind, &total) + SAVE_HEADER_SIZE;
    if (size != 0) {
        *size = total - SAVE_HEADER_SIZE;
    }
    return body;
}

/* The same for the creation loaded to be sent. */
int GetSendBody(int scene, void **kind, int *size) {
    int total;
    int body;

    total = 0;
    body = GetSendBuffer(scene, kind, &total) + SAVE_HEADER_SIZE;
    if (size != 0) {
        *size = total - SAVE_HEADER_SIZE;
    }
    return body;
}
