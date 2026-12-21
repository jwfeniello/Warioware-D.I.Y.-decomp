/* GameSpy ghttp: end of a post. */
#include "wwdiy/gamespy.h"

#define NULL 0

int ArrayLength(GSArray *array);
GHIPostState *ArrayNth(GSArray *array, int index);
void ArrayFree(GSArray *array);
void ghiFreePost(GHIPost *post);
void ghiPostStateCleanup(GHIPostState *state);

/* Frees the state of sending a post, and the post itself if it is to be. */
void ghiPostCleanupState(GHIConnection *connection)
{
    GSArray *states = connection->postStates;

    if (states != NULL) {
        int i;
        int count = ArrayLength(states);

        for (i = 0; i < count; i++)
            ghiPostStateCleanup(ArrayNth(connection->postStates, i));
        ArrayFree(connection->postStates);
        connection->postStates = NULL;
    }
    if (connection->post != NULL && connection->post->autoFree != 0) {
        ghiFreePost(connection->post);
        connection->post = NULL;
    }
}
