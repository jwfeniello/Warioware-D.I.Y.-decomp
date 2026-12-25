/* GameSpy GP: receiving. */
#include "wwdiy/gamespy.h"

extern char str_Out_of_memory_020c4bd4[];
extern char str_There_was_an_error_reading_from_a_socket[];
void *gsirealloc(void *memory, unsigned int size);
void gpiSetErrorString(GPIConnection **connection, const char *text);
int nonport_recv(int socket, char *buffer, int length, int flags);
int GOAGetLastError(int socket);

#define NULL 0
#define RECEIVE_SIZE 0x800
#define RECEIVE_LIMIT 0x20000 /* per call */
/* Errors that only mean "nothing there yet". */
#define SOC_EAGAIN (-6)
#define SOC_EINPROGRESS (-26)
#define SOC_ETIMEDOUT (-76)

/* Appends what a socket received to a growing buffer. bytesRead counts the new
 * bytes; isClosed is set if the other side closed the connection. */
GPResult gpiRecvToBuffer(GPIConnection **connection, int socket, GPIBuffer *buffer,
                         int *bytesRead, GPIBool *isClosed)
{
    char *data;
    int length;
    int size;
    int received;
    int total;
    GPIBool closed;

    data = buffer->buffer;
    length = buffer->length;
    size = buffer->size;
    total = 0;
    closed = GPIFalse;
    do {
        if (length + RECEIVE_SIZE > size) {
            size = length + RECEIVE_SIZE;
            data = gsirealloc(data, (unsigned int)size + 1);
            if (data == NULL) {
                gpiSetErrorString(connection, str_Out_of_memory_020c4bd4);
                return GP_MEMORY_ERROR;
            }
            buffer->buffer = data;
            buffer->size = size;
        }
        received = nonport_recv(socket, &data[length], size - length, 0);
        if (received == -1) {
            int error = GOAGetLastError(socket);
            if (error != SOC_EAGAIN && error != SOC_EINPROGRESS && error != SOC_ETIMEDOUT) {
                gpiSetErrorString(connection, str_There_was_an_error_reading_from_a_socket);
                return GP_NETWORK_ERROR;
            }
        } else if (received == 0) {
            closed = GPITrue;
        } else {
            length += received;
            total += received;
        }
        data[length] = '\0';
    } while (received >= 0 && !closed && total < RECEIVE_LIMIT);
    buffer->buffer = data;
    buffer->length = length;
    buffer->size = size;
    *bytesRead = total;
    *isClosed = closed;
    return GP_NO_ERROR;
}
