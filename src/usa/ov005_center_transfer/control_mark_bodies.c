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
