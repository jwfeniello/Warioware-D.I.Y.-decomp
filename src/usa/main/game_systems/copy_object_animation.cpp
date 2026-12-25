#include "wwdiy/saved_microgame.h"

extern "C" {
int GetObjectArtFrameCount(SavedMicrogame *, int object, int art);
int CreateObjectAnimation(SavedMicrogame *, int object, int art);
void CopyNameWithAlternateSuffix(SavedMicrogame *, const u8 *from, u8 *to, int addSuffix);
int IsObjectAnimationNameTaken(SavedMicrogame *, const u8 *name, int object, int art);
int GetObjectSize(SavedMicrogame *, int object);
u8 GetSavedArtRate(const SavedObject *, int art);
void SetSavedArtRate(SavedObject *, int art, u8 rate);
void MIi_CpuCopyFast(const void *from, void *to, unsigned bytes);
int AppendAnimationFrame(SavedMicrogame *, int object, int art);
u8 *Get4bppTiledPixelAddress(u8 *pixels, int x, int y, int widthTiles);
}

#define TILE_PIXELS 8
#define BLOCK_PIXELS 16
#define FRAME_PIXELS(record, frame) game->artBlocks[(record).frameTiles[frame]]

/* Copies an art of an object, with its name, rate and all frames, to a free art
 * slot of the same or another object. When both objects have the same size the
 * frames are copied whole. Otherwise pixel by pixel: the pixel (x, y) of the copy
 * is the pixel (x + dx, y + dy) of the original, and what falls outside stays
 * empty. Within one object the copy gets a new suffix letter if addSuffix is set,
 * and the letter is stepped until no other art of the object has that name.
 * Returns 0 when a slot is wrong or the art blocks do not suffice. */
extern "C" int CopyObjectAnimation(SavedMicrogame *game, int from, int to, int fromArt, int toArt,
                                   bool addSuffix, int dx, int dy) {
    if (from < 0 || from >= MICROGAME_OBJECTS)
        return 0;
    if (to < 0 || to >= MICROGAME_OBJECTS)
        return 0;
    if (fromArt < 0 || fromArt >= MICROGAME_ARTS)
        return 0;
    if (toArt < 0 || toArt >= MICROGAME_ARTS)
        return 0;
    if (!GetObjectArtFrameCount(game, from, fromArt))
        return 0;
    if (!CreateObjectAnimation(game, to, toArt))
        return 0;

    if (from == to)
        CopyNameWithAlternateSuffix(game, GAME_ART_READ(game)->objects[from].arts[fromArt].name,
                                    game->objects[to].arts[toArt].name, addSuffix);
    else
        CopyNameWithAlternateSuffix(game, GAME_ART_READ(game)->objects[from].arts[fromArt].name,
                                    game->objects[to].arts[toArt].name, 0);
    if (addSuffix) {
        for (int tries = 0; tries < MICROGAME_ARTS; tries++) {
            if (IsObjectAnimationNameTaken(game, GAME_ART(game)->objects[to].arts[toArt].name, to,
                                           toArt))
                CopyNameWithAlternateSuffix(game, GAME_ART(game)->objects[to].arts[toArt].name,
                                            game->objects[to].arts[toArt].name, 1);
        }
    }

    int fromSize = GetObjectSize(game, from);
    int toSize = GetObjectSize(game, to);
    SetSavedArtRate(GetRecord(game, to), toArt, GetSavedArtRate(GetRecord(game, from), fromArt));

    if (fromSize == toSize) {
        int side = game->objects[from].size;
        side++;
        u16 blocks = side * side;
        MIi_CpuCopyFast(FRAME_PIXELS(GAME_ART(game)->objects[from].arts[fromArt], 0),
                        FRAME_PIXELS(GAME_ART(game)->objects[to].arts[toArt], 0),
                        blocks * GAME_ART_BLOCK_SIZE);
        for (int i = 1; i < GAME_ART(game)->objects[from].arts[fromArt].frameCount; i++) {
            if (!AppendAnimationFrame(game, to, toArt))
                return 0;
            int side = game->objects[from].size;
            side++;
            u16 blocks = side * side;
            MIi_CpuCopyFast(FRAME_PIXELS(GAME_ART(game)->objects[from].arts[fromArt], i),
                            FRAME_PIXELS(GAME_ART(game)->objects[to].arts[toArt], i),
                            blocks * GAME_ART_BLOCK_SIZE);
        }
    } else {
        for (int i = 0; i < game->objects[from].arts[fromArt].frameCount; i++) {
            /* CreateObjectAnimation made the first frame */
            if (i) {
                if (!AppendAnimationFrame(game, to, toArt))
                    return 0;
            }
            int fromSide = game->objects[from].size;
            fromSide++;
            int toSide = game->objects[to].size;
            toSide++;
            u8 *fromPixels = FRAME_PIXELS(game->objects[from].arts[fromArt], i);
            u8 *toPixels = FRAME_PIXELS(game->objects[to].arts[toArt], i);
            int fromWidth = fromSide * BLOCK_PIXELS;
            int toWidth = toSide * BLOCK_PIXELS;
            int fromTiles = fromWidth / TILE_PIXELS;
            int toTiles = toWidth / TILE_PIXELS;
            for (int y = 0; y < toWidth; y++) {
                if (y + dy < 0)
                    continue;
                if (y + dy >= fromWidth)
                    break;
                for (int x = 0; x < toWidth; x++) {
                    int fromX = x + dx;
                    if (fromX < 0)
                        continue;
                    if (fromX >= fromWidth)
                        break;
                    u8 color;
                    if (fromX & 1)
                        color =
                            *Get4bppTiledPixelAddress(fromPixels, fromX, y + dy, fromTiles) >> 4;
                    else
                        color =
                            *Get4bppTiledPixelAddress(fromPixels, fromX, y + dy, fromTiles) & 0xF;
                    u8 *pixel = Get4bppTiledPixelAddress(toPixels, x, y, toTiles);
                    if (x & 1)
                        *pixel = (*pixel & 0xF) | (color << 4);
                    else
                        *pixel = (*pixel & 0xF0) | color;
                }
            }
        }
    }
    return 1;
}
