/* GameSpy gstats: statistics of a team ("name_t1") or a player ("name_1") are
 * statistics of the game under a name with the number. */
#include "wwdiy/gamespy.h"

typedef void *(*BucketFunction)(void *buckets, const char *name, void *value);

void OS_SPrintf(char *destination, const char *format, ...);
extern char str_s_t_d[];
extern char str_s_d_020c5af0[];
extern int GetTeamIndex(void *game, int team);
extern int GetPlayerIndex(void *game, int player);
extern int ServerOpInt(void *game, const char *name, BucketFunction function, int value,
                       int index);
extern char *ServerOpString(void *game, const char *name, BucketFunction function,
                            char *value, int index);

int TeamOpInt(void *game, const char *name, BucketFunction function, int value, int team)
{
    char fullName[64];

    OS_SPrintf(fullName, str_s_t_d, name, GetTeamIndex(game, team));
    return ServerOpInt(game, fullName, function, value, team);
}

char *TeamOpString(void *game, const char *name, BucketFunction function, char *value,
                   int team)
{
    char fullName[64];

    OS_SPrintf(fullName, str_s_t_d, name, GetTeamIndex(game, team));
    return ServerOpString(game, fullName, function, value, team);
}

int PlayerOpInt(void *game, const char *name, BucketFunction function, int value,
                int player)
{
    char fullName[64];

    OS_SPrintf(fullName, str_s_d_020c5af0, name, GetPlayerIndex(game, player));
    return ServerOpInt(game, fullName, function, value, player);
}

char *PlayerOpString(void *game, const char *name, BucketFunction function, char *value,
                     int player)
{
    char fullName[64];

    OS_SPrintf(fullName, str_s_d_020c5af0, name, GetPlayerIndex(game, player));
    return ServerOpString(game, fullName, function, value, player);
}
