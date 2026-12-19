/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DuplicateMicrogameObject main_0202f00c_usa_DuplicateMicrogameObject
#define IsObjectSlotUsed target_02030964
#define CopyNameWithCyclingSuffix target_02031964
#define GetObjectArtFrameCount target_02031458
#define IsMicrogameObjectNameTaken target_0203187c
#define CountObjectArtBlocks target_02031188
#define GetFreeObjectTileCount target_0203135c
#define CreateMicrogameObject target_0202ea98
#define MI_CpuFill8 target_0209561c
#define CopyObjectAnimation target_0202f5e8
/* NAMES END */
typedef unsigned char u8;

struct Object {
    u8 size, active;
    char name[20];
    u8 rest[114];
};

struct Game {
    u8 header[0xb104];
    Object objects[15];
};

extern "C" {
int IsObjectSlotUsed(Game *, int), GetObjectArtFrameCount(Game *, int, int),
    IsMicrogameObjectNameTaken(Game *, char *, int);
unsigned CountObjectArtBlocks(Game *, int), GetFreeObjectTileCount(Game *);
void CreateMicrogameObject(Game *, int, int),
    CopyNameWithCyclingSuffix(Game *, char *, char *, int), MI_CpuFill8(void *, int, int),
    CopyObjectAnimation(Game *, int, int, int, int, int, int, int);
}

extern "C" int DuplicateMicrogameObject(Game *game, int src, int dst) {
    if (src < 0 || src >= 15)
        return 0;
    if (dst < 0 || dst >= 15)
        return 0;
    if (!IsObjectSlotUsed(game, src))
        return 0;
    if (IsObjectSlotUsed(game, dst))
        return 0;
    unsigned need = CountObjectArtBlocks(game, src);
    if (need > GetFreeObjectTileCount(game))
        return 0;
    CreateMicrogameObject(game, dst, (*((Object *)game->objects + src)).size);
    Object *dest = game->objects + dst;
    CopyNameWithCyclingSuffix(game, (*((Object *)game->objects + src)).name, dest->name, 1);
    for (int i = 0; i < 15; i++) {
        if (!IsMicrogameObjectNameTaken(game, dest->name, dst))
            break;
        CopyNameWithCyclingSuffix(game, ((Object *)((u8 *)game + 0xb104 + dst * 136))->name,
                                  ((Object *)((u8 *)game + 0xb104 + dst * 136))->name, 1);
    }
    MI_CpuFill8((u8 *)game + 0xbb89 + dst * 720, 0, 720);
    {
        int i = 0;
        if (i < 4) {
            do {
                if (GetObjectArtFrameCount(game, src, i))
                    CopyObjectAnimation(game, src, dst, i, i, 0, 0, 0);
                i++;
            } while (i < 4);
        }
    }
    return 1;
}