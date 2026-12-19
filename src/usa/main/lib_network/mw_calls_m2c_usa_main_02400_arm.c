/* GameSpy ghttp: end of sending one part of a post. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiPostStateCleanup main_0205ac24_usa_m2c
#define fclose target_020a84b0
/* NAMES END */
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
