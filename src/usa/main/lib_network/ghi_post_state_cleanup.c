/* GameSpy ghttp: end of sending one part of a post. */
#include "wwdiy/gamespy.h"

int fclose(void *file);

/* Closes the file if the part comes from disk. */
void ghiPostStateCleanup(GHIPostState *state)
{
    switch (state->data->type) {
    case GHIString:
        return;
    case GHIFileDisk:
        if (state->file != 0)
            fclose(state->file);
        state->file = 0;
        return;
    }
}
