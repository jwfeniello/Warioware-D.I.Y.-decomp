#include "wwdiy/save.h"
#include "wwdiy/shop.h"

extern "C" {
extern CreationHeader gSaveWorkBuffer;
extern u8 gSaveManager[];
int LoadCreationHeader(u8 *manager, CreationHeader *header, int kind, int source, int index);
}

/* Copies the title and the maker's name of a ranked creation into its rank
 * entry, from the creation's header (`kind` and `source` as
 * LoadCreationHeader takes them; source 0 the player's shelves, 1 the
 * built-in games). The last byte of both texts is cleared first. Returns 1
 * when the header could not be loaded, which makes the caller rank the
 * games again; else 0, also for an empty entry. */
extern "C" int LoadRankingEntryNames(ShopScene *, ShopRankEntry *entry, int kind, int source) {
    if (!entry)
        return 0;
    int i, j;
    const u8 *title, *author;
    CreationHeader *header;
    int index = entry->index;
    if (index != -1) {
        header = &gSaveWorkBuffer;
        if (LoadCreationHeader(gSaveManager, header, kind, source, index)) {
            header->title[SAVE_GAME_NAME_BYTES - 1] = 0;
            title = header->title;
            if (title) {
                for (i = 0; i < SAVE_GAME_NAME_BYTES; i++) {
                    u8 letter = *title;
                    title++;
                    entry->name[i] = letter;
                }
            }
            header->author[SAVE_NAME_BYTES - 1] = 0;
            author = header->author;
            if (author) {
                for (j = 0; j < SAVE_NAME_BYTES; j++) {
                    u8 letter = *author;
                    author++;
                    entry->info[j] = letter;
                }
            }
        } else
            return 1;
    }
    return 0;
}
