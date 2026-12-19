/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessGetPid main_0206acec_usa_context
#define ProcessSetData main_0206ae5c_usa_context
#define gti2BufferShorten main_0206b9cc_usa_context
#define value_for_key_safe target_0206ab2c
#define atoi target_020ad0a4
#define CallReqCallback target_0206b064
#define str_lid_020c5a7c target_020c5a7c
#define FindRequest target_0206abb8
#define memmove target_020a8c64
#define str_getpidr_020c5a88 target_020c5a88
#define str_pid_020c5a98 target_020c5a98
#define str_mod_020c5a9c target_020c5a9c
#define str_setpdr_020c5ab0 target_020c5ab0
#define gStatsState target_021ccda4
#define ArrayNth target_0204f808
/* NAMES END */
/* GameSpy: two answers of the stats server, and removing a part of a gt2
 * buffer. */
#include "wwdiy/gamespy.h"

const char *value_for_key_safe(const char *message, const char *key);
void CallReqCallback(int requestIndex, int isSuccess, int modifiedTime, char *data,
                     int length);
void memmove(void *destination, const void *source, unsigned int size);
extern char str_lid_020c5a7c[];
extern char str_getpidr_020c5a88[];
extern char str_pid_020c5a98[];
extern char str_mod_020c5a9c[];
extern char str_setpdr_020c5ab0[];
extern GSStatsState gStatsState;
extern GSStatsRequest *ArrayNth(GSArray *array, int index);
extern int FindRequest(int type, int localId, int profileId);
extern int atoi(const char *text);

/* Answer to the question which profile belongs to a CD key. */
void ProcessGetPid(const char *message)
{
    int profileId = atoi(value_for_key_safe(message, str_getpidr_020c5a88));
    int localId = atoi(value_for_key_safe(message, str_lid_020c5a7c));
    int requestIndex = FindRequest(rt_profilecb, localId, 0);

    if (requestIndex == -1)
        return;
    ArrayNth(gStatsState.requests, requestIndex)->profileId = profileId;
    CallReqCallback(requestIndex, profileId > 0 ? 1 : 0, 0, 0, 0);
}

/* Answer to saving a player's data. */
void ProcessSetData(const char *message)
{
    int isSuccess = atoi(value_for_key_safe(message, str_setpdr_020c5ab0));
    int profileId = atoi(value_for_key_safe(message, str_pid_020c5a98));
    int localId = atoi(value_for_key_safe(message, str_lid_020c5a7c));
    int modifiedTime = atoi(value_for_key_safe(message, str_mod_020c5a9c));
    int requestIndex = FindRequest(rt_savecb, localId, profileId);

    if (requestIndex == -1)
        return;
    CallReqCallback(requestIndex, isSuccess, modifiedTime, 0, 0);
}

/* Takes length bytes out of a buffer, from start on (-1 = the last ones). */
void gti2BufferShorten(GTI2Buffer *buffer, int start, int length)
{
    char *hole;

    if (start == -1)
        start = buffer->length - length;
    hole = buffer->buffer + start;
    memmove(hole, hole + length, buffer->length - start - length);
    buffer->length -= length;
}
