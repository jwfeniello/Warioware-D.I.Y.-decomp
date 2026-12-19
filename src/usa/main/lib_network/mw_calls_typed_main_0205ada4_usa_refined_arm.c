/* GameSpy ghttp: end of a post. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiPostCleanupState main_0205ada4_usa_refined
#define ArrayLength target_0204f800
#define ArrayNth target_0204f808
#define ArrayFree target_0204f7b8
#define ghiFreePost target_0205a620
#define ghiPostStateCleanup target_0205ac24
/* NAMES END */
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
