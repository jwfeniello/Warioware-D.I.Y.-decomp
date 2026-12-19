/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveObjectAnimationFrame main_02030404_usa_RemoveObjectAnimationFrame
#define GetObjectArtFrameCount target_02031458
#define CompactObjectArtBlocks target_02031728
#define IsObjectSlotUsed target_02030964
#define FindEndOfObjectTiles target_020312bc
#define GetFreeObjectTileCount target_0203135c
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned char u8;

struct Animation {
    u8 count, tiles[4], name[23];
};

struct Object {
    u8 size, header[21];
    Animation animations[4];
    u8 end[2];
};

struct Game {
    u8 header[0x3104];
    u8 art[256][128];
    Object objects[15];
};

extern "C" {
int IsObjectSlotUsed(Game *, int), GetObjectArtFrameCount(Game *, int, int),
    FindEndOfObjectTiles(Game *);
unsigned GetFreeObjectTileCount(Game *);
void MemFill32(int, void *, int);
}
extern "C" void CompactObjectArtBlocks(Game *);

extern "C" int RemoveObjectAnimationFrame(Game *game, int obj, int anim, int frame) {
    if (frame < 0 || frame >= 4)
        return 0;
    if (GetObjectArtFrameCount(game, obj, anim) <= 1)
        return 0;
    if (GetObjectArtFrameCount(game, obj, anim) <= frame)
        return 0;
    Animation *entry = &game->objects[obj].animations[anim];
    while (frame < *(u8 *)((u8 *)game + 0xb11a + obj * 136 + anim * 28) - 1) {
        game->objects[obj].animations[anim].tiles[frame] =
            game->objects[obj].animations[anim].tiles[frame + 1];
        ++frame;
    }
    game->objects[obj].animations[anim].tiles[entry->count - 1] = 0;
    --entry->count;
    CompactObjectArtBlocks(game);
    return 1;
}