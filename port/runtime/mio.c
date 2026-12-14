// .mio files: creations (games, records, comics) as single files, the way
// players share them. A .mio file is a creation block of the save exactly:
// the 0x100-byte header ("DSMIO_S" at +8, the kind at +0xA4) and the body,
// 0x10000 bytes for a game, 0x2000 for a record, 0x3800 for a comic
// (include/wwdiy/save.h, docs/microgame_engine.md "Save data").
//
// Import (drop a .mio on the window) does what the game does when it saves
// a new creation: it writes the block at an unused id
// (WriteCreationToFreeBlock, FindUnusedGroupId), puts the id in the first
// empty shelf slot of its kind and writes the save record to the other of
// its two copies, newer, with its checksum (SwitchSaveCopy,
// FlushAndWriteSaveChecksum). The shelf reads the headers again when it is
// opened, so a shelf already on screen shows the new item next time.
//
// Export (F7) writes every creation on the shelves to mio_export\ next to
// the ROM.
#include "ds.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

u8 *card_save_area(u32 *size);
int card_save_store(u32 offset, u32 len);
extern const char *port_rom_path;

// The save manager (gSaveManager) and its record.
#define SAVE_MANAGER 0x021a2d24
#define MANAGER_COPY_INDEX 0x28b04         // the copy written last
#define MANAGER_LOAD_STATE 0x28b18         // 0 when no load is under way
#define RECORD_SIZE 0x3000
#define RECORD_VERSION 14
#define RECORD_CHECKSUM 0x10               // ByteChecksum of the record with this word 0
#define RECORD_SEQUENCE 0x14               // the newer copy wins at load
#define RECORD_GROUP_SLOTS 0x6e0           // u16 [3][91]: id + 1, high nibble flags
#define GROUP_SLOTS 91
#define SHELF_SLOTS 90                     // the last slot is scratch: cleared on every save
#define SLOT_FLAGS 0xf000                  // built-in and placeholder entries

// Game functions (all pure: they only read and write the record).
#define FIND_UNUSED_GROUP_ID 0x020288c4    // (record, kind) -> id or -1
#define CLEAR_GAME_SLOT_TABLES 0x02028b90  // (record, kind, slot)

// The creation header.
#define HEADER_SIZE 0x100
#define HEADER_PACKED_SIZE 0x04            // nonzero: LZ-packed body (the game unpacks it)
#define HEADER_MAGIC 0x08
#define HEADER_CHECKSUM 0x10
#define BODY_CHECKSUM 0x14
#define HEADER_TITLE 0x1c
#define TITLE_BYTES 25
#define HEADER_KIND 0xa4

static const u32 block_size[3] = {0x10000, 0x2000, 0x3800};
static const u32 block_base[3] = {0x120000, 0x920000, 0xa20000};
static const char *const kind_name[3] = {"game", "record", "comic"};
static const char *const shelf_name[3] = {"Games", "Music", "Comics"};
static const char *const export_dir[3] = {"games", "records", "comics"};
#define MAX_IDS 128

static u32 byte_sum(const u8 *p, u32 n) {
    u32 s = 0;
    for (u32 i = 0; i < n; ++i) s += p[i];
    return s;
}
static u32 rd32(const u8 *p) { u32 v; memcpy(&v, p, 4); return v; }
static void wr32(u8 *p, u32 v) { memcpy(p, &v, 4); }

// ComputeRecordChecksum and ComputeSaveRecordChecksum: the header sum with
// packedSize and both checksums zeroed, then the body sum.
static void fix_checksums(u8 *block, u32 size) {
    u32 packed = rd32(block + HEADER_PACKED_SIZE), body = rd32(block + BODY_CHECKSUM);
    wr32(block + HEADER_PACKED_SIZE, 0);
    wr32(block + HEADER_CHECKSUM, 0);
    wr32(block + BODY_CHECKSUM, 0);
    u32 header = byte_sum(block, HEADER_SIZE);
    wr32(block + BODY_CHECKSUM, body);
    wr32(block + HEADER_PACKED_SIZE, packed);
    wr32(block + HEADER_CHECKSUM, header);
    wr32(block + BODY_CHECKSUM, byte_sum(block + HEADER_SIZE, size - HEADER_SIZE));
}

// A title for messages and file names: printable ASCII kept, anything else
// (the game's own glyphs, accents) becomes '_'.
static void plain_title(const u8 *header, char *out, size_t n) {
    size_t k = 0;
    for (int i = 0; i < TITLE_BYTES && header[HEADER_TITLE + i] && k + 1 < n; ++i) {
        u8 c = header[HEADER_TITLE + i];
        if (c >= 0x80) {  // one UTF-8 sequence -> one '_'
            while (i + 1 < TITLE_BYTES && (header[HEADER_TITLE + i + 1] & 0xc0) == 0x80) ++i;
            c = '_';
        }
        out[k++] = (char)(c < 0x20 || c == 0x7f ? '_' : c);
    }
    while (k && out[k - 1] == ' ') --k;
    out[k] = 0;
    if (!k) snprintf(out, n, "untitled");
}

static u16 *group_slots(u8 *record, int kind) { return (u16 *)(record + RECORD_GROUP_SLOTS) + kind * GROUP_SLOTS; }

// Writes the record to the other copy, one newer, as SwitchSaveCopy and
// FlushAndWriteSaveChecksum do (without the console's MAC address, which
// the next save of the game adds).
static int write_record(u8 *area) {
    u8 *record = DSPTR(SAVE_MANAGER);
    static u8 copy[RECORD_SIZE];
    memcpy(copy, record, RECORD_SIZE);
    for (int kind = 0; kind < 3; ++kind) group_slots(copy, kind)[SHELF_SLOTS] = 0;
    u32 sequence = rd32(record + RECORD_SEQUENCE) + 1;
    wr32(record + RECORD_SEQUENCE, sequence);
    wr32(copy + RECORD_SEQUENCE, sequence);
    wr32(copy, RECORD_VERSION);
    wr32(copy + RECORD_CHECKSUM, 0);
    wr32(copy + RECORD_CHECKSUM, byte_sum(copy, RECORD_SIZE));
    int index = 1 - (DS32(SAVE_MANAGER + MANAGER_COPY_INDEX) & 1);
    memcpy(area + index * RECORD_SIZE, copy, RECORD_SIZE);
    DS32(SAVE_MANAGER + MANAGER_COPY_INDEX) = (u32)index;
    return card_save_store((u32)index * RECORD_SIZE, RECORD_SIZE);
}

int mio_import(const char *path, char *msg, size_t msgn) {
    FILE *f = fopen(path, "rb");
    if (!f) { snprintf(msg, msgn, "Cannot open %s", path); return 0; }
    static u8 data[0x10000 + 1];
    size_t len = fread(data, 1, sizeof data, f);
    fclose(f);
    int kind = len >= HEADER_SIZE ? data[HEADER_KIND] : -1;
    if (len < HEADER_SIZE || memcmp(data + HEADER_MAGIC, "DSMIO_S", 7) || kind < 0 || kind > 2 || len > block_size[kind]) {
        snprintf(msg, msgn, "%s is not a WarioWare D.I.Y. .mio file", path);
        return 0;
    }
    u32 size = block_size[kind];
    char title[64];
    plain_title(data, title, sizeof title);
    u32 area_size;
    u8 *area = card_save_area(&area_size);
    if (!area || area_size < block_base[2] + MAX_IDS * block_size[2]) {
        snprintf(msg, msgn, "No save to import into");
        return 0;
    }
    if (DS32(SAVE_MANAGER + MANAGER_LOAD_STATE)) {
        snprintf(msg, msgn, "The game is loading; drop the file again in a moment");
        return 0;
    }
    // The block as it will be stored. An unpacked body gets its checksums
    // recomputed (the game would reset a creation whose sums are off); a
    // packed one is stored as it is and unpacked by the game when loaded.
    static u8 block[0x10000];
    memset(block, 0, size);
    memcpy(block, data, len);
    if (!rd32(block + HEADER_PACKED_SIZE)) fix_checksums(block, size);

    u8 *record = DSPTR(SAVE_MANAGER);
    u16 *slots = group_slots(record, kind);
    int empty = -1;
    for (int s = 0; s < SHELF_SLOTS; ++s) {
        u16 entry = slots[s];
        if (!entry) { if (empty < 0) empty = s; continue; }
        if (entry & SLOT_FLAGS) continue;
        const u8 *have = area + block_base[kind] + ((entry & 255) - 1) * size;
        if (!memcmp(have + HEADER_CHECKSUM, block + HEADER_CHECKSUM, 8) && !memcmp(have + HEADER_TITLE, block + HEADER_TITLE, TITLE_BYTES)) {
            snprintf(msg, msgn, "\"%s\" is already on the %s shelf", title, shelf_name[kind]);
            return 0;
        }
    }
    if (empty < 0) {
        snprintf(msg, msgn, "The %s shelf is full; make room for \"%s\" first", shelf_name[kind], title);
        return 0;
    }
    int id = ((int (*)(u32, int))port_native(FIND_UNUSED_GROUP_ID))(SAVE_MANAGER, kind);
    if (id < 0 || id >= MAX_IDS) {
        snprintf(msg, msgn, "No free %s block in the save", kind_name[kind]);
        return 0;
    }
    u32 offset = block_base[kind] + (u32)id * size;
    memcpy(area + offset, block, size);
    if (!card_save_store(offset, size)) {
        snprintf(msg, msgn, "Could not write the save file");
        return 0;
    }
    ((void (*)(u32, int, int))port_native(CLEAR_GAME_SLOT_TABLES))(SAVE_MANAGER, kind, empty);
    slots[empty] = (u16)(id + 1);
    if (!write_record(area)) {
        snprintf(msg, msgn, "Could not write the save file");
        return 0;
    }
    snprintf(msg, msgn, "Imported %s \"%s\" to the %s shelf (re-open the shelf to see it)", kind_name[kind], title, shelf_name[kind]);
    return 1;
}

// Writes every creation on the shelves to mio_export\<games|records|comics>
// next to the ROM, named by shelf slot and title.
int mio_export(char *msg, size_t msgn) {
    u32 area_size;
    u8 *area = card_save_area(&area_size);
    if (!area || area_size < block_base[2] + MAX_IDS * block_size[2]) {
        snprintf(msg, msgn, "No save to export from");
        return 0;
    }
    char dir[MAX_PATH];
    snprintf(dir, sizeof dir, "%s", port_rom_path);
    char *cut = strrchr(dir, '\\'), *cut2 = strrchr(dir, '/');
    if (cut2 > cut) cut = cut2;
    if (cut) cut[1] = 0; else dir[0] = 0;
    strncat(dir, "mio_export", sizeof dir - strlen(dir) - 1);
    CreateDirectoryA(dir, 0);
    // The shelves as the game has them now; a slot gets its id only once
    // the creation's block is written (WriteCreationToFreeBlock).
    const u8 *record = DSPTR(SAVE_MANAGER);
    int counts[3] = {0, 0, 0}, failed = 0;
    for (int kind = 0; kind < 3; ++kind) {
        const u16 *slots = (const u16 *)(record + RECORD_GROUP_SLOTS) + kind * GROUP_SLOTS;
        char sub[MAX_PATH];
        snprintf(sub, sizeof sub, "%s\\%s", dir, export_dir[kind]);
        for (int s = 0; s < SHELF_SLOTS; ++s) {
            u16 entry = slots[s];
            if (!entry || (entry & SLOT_FLAGS) || (entry & 255) > MAX_IDS) continue;
            const u8 *block = area + block_base[kind] + ((entry & 255) - 1) * block_size[kind];
            if (memcmp(block + HEADER_MAGIC, "DSMIO_S", 7)) continue;
            if (!counts[kind]) CreateDirectoryA(sub, 0);
            char title[64], name[MAX_PATH];
            plain_title(block, title, sizeof title);
            for (char *p = title; *p; ++p)
                if (strchr("\\/:*?\"<>|", *p)) *p = '_';
            snprintf(name, sizeof name, "%s\\%02d %s.mio", sub, s + 1, title);
            FILE *f = fopen(name, "wb");
            if (f && fwrite(block, 1, block_size[kind], f) == block_size[kind]) ++counts[kind];
            else ++failed;
            if (f) fclose(f);
        }
    }
    snprintf(msg, msgn, "Exported %d games, %d records, %d comics to %s%s", counts[0], counts[1], counts[2], dir,
             failed ? " (some files could not be written)" : "");
    return !failed;
}
