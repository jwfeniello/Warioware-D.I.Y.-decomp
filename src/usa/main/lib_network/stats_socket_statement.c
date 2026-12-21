/* GameSpy: answers of the stats server, and buffers of gt2. */
#include "wwdiy/gamespy.h"

int CanReceiveOnSocket(int socket);
void ProcessPlayerAuth(char *message, int length);
void ProcessGetPid(char *message, int length);
void ProcessGetData(char *message, int length);
void ProcessSetData(char *message, int length);
extern char str_pauthr_020c5ab8[];
extern char str_getpidr_020c5ac4[];
extern char str_getpdr_020c5ad0[];
extern char str_setpdr_020c5adc[];
extern GSStatsSocketData gStatsSocketData;
void *gsimalloc(unsigned int size);
int strncmp(const char *a, const char *b, unsigned int size);

int IsStatsConnected(void)
{
    if (gStatsSocketData.socket != GS_NO_SOCKET)
        return 1;
    return 0;
}

int SocketReadable(int socket)
{
    return CanReceiveOnSocket(socket);
}

/* Handles one message of the stats server by the command it starts with. The
 * library asks for \getpidr\ twice. */
void ProcessStatement(char *message, int length)
{
    message[length] = 0;
    if (strncmp(message, str_pauthr_020c5ab8, 8) == 0)
        ProcessPlayerAuth(message, length);
    else if (strncmp(message, str_getpidr_020c5ac4, 9) == 0)
        ProcessGetPid(message, length);
    else if (strncmp(message, str_getpidr_020c5ac4, 9) == 0)
        ProcessGetPid(message, length);
    else if (strncmp(message, str_getpdr_020c5ad0, 8) == 0)
        ProcessGetData(message, length);
    else if (strncmp(message, str_setpdr_020c5adc, 8) == 0)
        ProcessSetData(message, length);
}

int gti2AllocateBuffer(GTI2Buffer *buffer, int size)
{
    buffer->buffer = gsimalloc(size);
    if (buffer->buffer == 0)
        return 0;
    buffer->size = size;
    return 1;
}
