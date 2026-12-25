/* A saved microgame as the C++ routines that edit its objects use it (main
 * 0x0202ea98-0x02030404): the game with its art blocks and object records as
 * members, and the small inline functions those routines are built from.
 *
 * Which of the accessors a routine uses shows in the retail code: the
 * compiler computes a record's address once for all uses of the same form,
 * but again for another form. GetObject (or game->objects[object]),
 * GetRecord and GAME_OBJECT are therefore not interchangeable.
 *
 * C++ only. It turns always_inline on; keep that setting in the source, as
 * the functions are only inlined where it is in force. */
#ifndef WWDIY_SAVED_MICROGAME_H
#define WWDIY_SAVED_MICROGAME_H
#include "wwdiy/microgame_engine.h"

typedef struct SavedMicrogame {
    u8 pad0[GAME_ART_BLOCKS];
    u8 artBlocks[GAME_ART_BLOCK_COUNT][GAME_ART_BLOCK_SIZE]; /* 0x3104 */
    SavedObject objects[MICROGAME_OBJECTS];                  /* 0xb104 */
} SavedMicrogame;

WWDIY_CHECK(CheckSavedMicrogameBlocks,
            OFFSET_OF(SavedMicrogame, artBlocks) == GAME_ART_BLOCKS);
WWDIY_CHECK(CheckSavedMicrogameObjects,
            OFFSET_OF(SavedMicrogame, objects) == GAME_OBJECT_RECORDS);

#define GAME_OBJECT(game, object) \
    (((SavedObject *)((u8 *)(game) + GAME_OBJECT_RECORDS))[object])

extern "C" int strlen(const char *);

#pragma always_inline on
static inline SavedObject *GetObject(SavedMicrogame *game, int object) {
    return &game->objects[object];
}

/* The records behind an array class. An unsigned index gives the same place,
 * but the compiler does not reuse the product of the signed one. */
struct SavedObjectList {
    SavedObject records[MICROGAME_OBJECTS];
    SavedObject &operator[](int i) { return records[i]; }
    SavedObject &operator[](unsigned i) { return records[i]; }
};
static inline SavedObjectList &GetObjectList(SavedMicrogame *game) {
    return *(SavedObjectList *)game->objects;
}
static inline SavedObject *GetRecord(SavedMicrogame *game, int object) {
    return &GetObjectList(game)[object];
}
static inline SavedObject *GetRecord(SavedMicrogame *game, unsigned object) {
    return &GetObjectList(game)[object];
}

/* The art of a game, its blocks and the object records, as a part of its own:
 * some routines address the records from the first block. */
struct SavedArtData {
    u8 blocks[GAME_ART_BLOCK_COUNT][GAME_ART_BLOCK_SIZE];
    SavedObject objects[MICROGAME_OBJECTS];
    u8 (*Blocks())[GAME_ART_BLOCK_SIZE] { return blocks; }
};
struct SavedMicrogameParts {
    u8 pad0[GAME_ART_BLOCKS];
    SavedArtData art; /* 0x3104 */
    SavedArtData *Art() { return &art; }
    const SavedArtData *Art() const { return &art; }
};
#define GAME_ART(game) (((SavedMicrogameParts *)(game))->Art())
/* The same for reading only. The compiler computes an address again when one
 * place reads through this and another writes through GAME_ART. */
#define GAME_ART_READ(game) (((const SavedMicrogameParts *)(game))->Art())

/* Default names end with a letter ("OBJECTA", "ARTA"): these step it. */
static inline void NextObjectNameLetter(SavedObject *record) {
    record->name[strlen((char *)record->name) - 1]++;
}
static inline void NextArtNameLetter(SavedObject *record, int art) {
    record->arts[art].name[strlen((char *)record->arts[art].name) - 1]++;
}

#endif
