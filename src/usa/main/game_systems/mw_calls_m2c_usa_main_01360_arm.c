/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateLastLoadedCreation main_0202d360_usa_m2c
#define ClearCreationHeader main_0202d760_usa_m2c
#define WriteRuleBitsB main_0202d684_usa_m2c
#define WriteRuleBits target_0202d610
#define gSaveManagerHigh target_021cad24
#define ValidateLoadedCreation target_0202d79c
#define MemFill32 target_02095568
/* NAMES END */
#include "wwdiy/save.h"

void WriteRuleBits();
void ValidateLoadedCreation();
void MemFill32();
extern int gSaveManagerHigh;

/* SaveManager.loadKind, reached through gSaveManagerHigh. */
#define LOAD_KIND (*(int *)((u8 *)&gSaveManagerHigh + (0x28B0C - SAVE_MANAGER_HIGH)))

/* Checks (and unpacks) a creation of the kind that was loaded last. */
void ValidateLastLoadedCreation(void *creation) {
    ValidateLoadedCreation(creation, LOAD_KIND, 0);
}

/* Clears the header of a creation. */
void ClearCreationHeader(void *header) {
    MemFill32(0, header, SAVE_HEADER_SIZE);
}

/* WriteRuleBits under a second name; the arguments pass through in their
 * registers. */
void WriteRuleBitsB(void) {
    WriteRuleBits();
}
