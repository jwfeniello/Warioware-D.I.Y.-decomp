#include "wwdiy/save.h"
#include "wwdiy/decls/main_lib_nitro.h"

void WriteRuleBits();
void ValidateLoadedCreation();
extern int gSaveManagerHigh;

/* SaveManager.loadKind, reached through gSaveManagerHigh. */
#define LOAD_KIND (*(int *)((u8 *)&gSaveManagerHigh + (0x28B0C - SAVE_MANAGER_HIGH)))

/* Checks (and unpacks) a creation of the kind that was loaded last. */
void ValidateLastLoadedCreation(void *creation) {
    ValidateLoadedCreation(creation, LOAD_KIND, 0);
}

/* Clears the header of a creation. */
void ClearCreationHeader(void *header) {
    MIi_CpuClearFast(0, header, SAVE_HEADER_SIZE);
}

/* WriteRuleBits under a second name; the arguments pass through in their
 * registers. */
void WriteRuleBitsB(void) {
    WriteRuleBits();
}
