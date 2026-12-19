/* GameSpy GP: sending. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiSendFromBuffer main_02060f68_usa_refined
#define memmove target_020a8c64
#define gpiSendData target_02060c04
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

void memmove(void *destination, const void *source, unsigned int size);
extern int gpiSendData(GPIConnection **connection, int socket, const char *data,
                       int length, int *isClosed, int *bytesSent, const char *name);

/* Sends a buffer as far as the socket takes it. With clipSentData the sent
 * part is removed from the buffer, otherwise only its position moves. */
int gpiSendFromBuffer(GPIConnection **connection, int socket, GPIBuffer *buffer,
                      int *isClosed, int clipSentData, const char *name)
{
    int closed;
    int sent;
    int result;
    int length;
    int total;
    int remaining;
    char *data;
    int position;

    length = buffer->length;
    position = buffer->position;
    data = buffer->buffer;
    remaining = length - position;
    total = 0;
    if (remaining == 0)
        return GP_NO_ERROR;
    do {
        result = gpiSendData(connection, socket, data + (position + total), remaining,
                             &closed, &sent, name);
        if (result != GP_NO_ERROR)
            return result;
        if (sent != 0) {
            remaining -= sent;
            total += sent;
        }
    } while (sent != 0 && remaining != 0);
    if (clipSentData != 0) {
        if (total > 0) {
            memmove(data, data + total, remaining + 1);
            length -= total;
        }
    } else {
        position += total;
    }
    buffer->length = length;
    buffer->position = position;
    if (isClosed != NULL)
        *isClosed = closed;
    return GP_NO_ERROR;
}
