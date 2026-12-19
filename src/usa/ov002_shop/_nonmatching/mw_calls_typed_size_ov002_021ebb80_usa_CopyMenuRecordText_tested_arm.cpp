/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRankingEntryNames ov002_021ebb80_usa_CopyMenuRecordText
#define LoadCreationHeader target_0202bddc
#define gSaveWorkBuffer target_021a5d24
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveWorkBuffer[], gSaveManager[];
int LoadCreationHeader(u8 *manager, u8 *buffer, int kind, int source, int index);
}

/* The last bytes of CreationHeader.title and .author, cleared before the
 * texts are used. */
#define TITLE_OFFSET OFFSET_OF(CreationHeader, title)
#define TITLE_END (TITLE_OFFSET + SAVE_GAME_NAME_BYTES - 1)
#define AUTHOR_OFFSET OFFSET_OF(CreationHeader, author)
#define AUTHOR_END (AUTHOR_OFFSET + SAVE_NAME_BYTES - 1)

/* Copies the title and the maker's name of a ranked creation into its rank
 * entry, from the creation's header (`kind` and `source` as
 * LoadCreationHeader takes them; source 0 the player's shelves, 1 the
 * built-in games). Returns 1 when the header could not be loaded, which
 * makes the caller rank the games again; else 0, also for an empty entry.
 * The names are stored through (entry + i)[offset], as the retail code
 * does. */
extern "C" int LoadRankingEntryNames(ShopScene *, ShopRankEntry *entry, int kind, int source) {
    if (!entry)
        return 0;
    int index = entry->index;
    if (index != -1) {
        u8 *header = gSaveWorkBuffer;
        if (LoadCreationHeader(gSaveManager, header, kind, source, index)) {
            {
                header[TITLE_END] = 0;
                u8 *title = header + TITLE_OFFSET;
                if ((int)title) {
                    for (int i = 0; i < SAVE_GAME_NAME_BYTES; i++)
                        ((u8 *)entry + i)[OFFSET_OF(ShopRankEntry, name)] = *title++;
                }
            }
            {
                header[AUTHOR_END] = 0;
                u8 *author = header + AUTHOR_OFFSET;
                if ((int)author) {
                    for (int i = 0; i < SAVE_NAME_BYTES; i++)
                        ((u8 *)entry + i)[OFFSET_OF(ShopRankEntry, info)] = *author++;
                }
            }
        } else
            return 1;
    }
    return 0;
}
