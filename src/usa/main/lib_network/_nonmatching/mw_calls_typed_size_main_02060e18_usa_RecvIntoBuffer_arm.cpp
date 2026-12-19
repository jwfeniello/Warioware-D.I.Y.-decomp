/* GameSpy GP: receiving. Draft: the build uses the retail code. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiRecvToBuffer main_02060e18_usa_RecvIntoBuffer
#define gpiSetErrorString target_0206a260
#define str_Out_of_memory_020c4bd4 target_020c4bd4
#define str_There_was_an_error_reading_from_a_socket target_020c4c10
#define gsirealloc target_02051214
#define nonport_recv target_020500e8
#define GOAGetLastError target_020501f4
/* NAMES END */
#include "wwdiy/gamespy.h"

extern "C" char str_Out_of_memory_020c4bd4[];
extern "C" char str_There_was_an_error_reading_from_a_socket[];
extern "C" char *gsirealloc(char *memory, int size);
extern "C" void gpiSetErrorString(GPIConnection **connection, const char *text);
extern "C" int nonport_recv(int socket, char *buffer, int length, int flags);
extern "C" int GOAGetLastError(int socket);

#define RECEIVE_SIZE 0x800
#define RECEIVE_LIMIT 0x20000 /* per call */
/* Errors that only mean "nothing there yet". */
#define SOC_EAGAIN (-6)
#define SOC_EINPROGRESS (-26)
#define SOC_ETIMEDOUT (-76)

/* Appends what a socket received to a growing buffer. bytesRead counts the new
 * bytes; isClosed is set if the other side closed the connection. */
extern "C" int gpiRecvToBuffer(GPIConnection **connection, int socket, GPIBuffer *buffer,
                               int *bytesRead, int *isClosed)
{
    char *data = buffer->buffer;
    int size = buffer->size;
    int length = buffer->length;
    int total = 0;
    int closed = 0;
    int received = 0;

    do {
        if (length + RECEIVE_SIZE > size) {
            size = length + RECEIVE_SIZE;
            data = gsirealloc(data, size + 1);
            if (data == 0) {
                gpiSetErrorString(connection, str_Out_of_memory_020c4bd4);
                return GP_MEMORY_ERROR;
            }
            buffer->buffer = data;
            buffer->size = size;
        }
        received = nonport_recv(socket, data + length, size - length, 0);
        if (received == -1) {
            int error = GOAGetLastError(socket);
            if (error != SOC_EAGAIN && error != SOC_EINPROGRESS && error != SOC_ETIMEDOUT) {
                gpiSetErrorString(connection, str_There_was_an_error_reading_from_a_socket);
                return GP_NETWORK_ERROR;
            }
        } else if (received == 0) {
            closed = 1;
        } else {
            length += received;
            total += received;
        }
        data[length] = 0;
    } while (received >= 0 && !closed && total < RECEIVE_LIMIT);
    buffer->buffer = data;
    buffer->length = length;
    buffer->size = size;
    *bytesRead = total;
    *isClosed = closed;
    return GP_NO_ERROR;
}
