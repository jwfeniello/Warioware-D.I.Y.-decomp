/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendAnimationFrame main_0202eed8_usa_AppendAnimationFrame
#define GetObjectArtFrameCount target_02031458
#define IsObjectSlotUsed target_02030964
#define FindEndOfObjectTiles target_020312bc
#define GetFreeObjectTileCount target_0203135c
#define MemFill32 target_02095568
#define CompactObjectArtBlocks target_02031728
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define CopyNameWithAlternateSuffix target_02031a70
#define IsObjectAnimationNameTaken target_020318e8
#define Strlen_020ab40c target_020ab40c
#define SetSavedArtRate target_0202e5d4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Animation {
    u8 frameCount;
    u8 frames[4];
    char name[23];
};

struct ArtObject {
    u8 size;
    u8 header[21];
    Animation animation[4];
    u8 tail[2];
};

struct GameArt {
    u8 prefix[0xb104];
    ArtObject objects[15];
};

extern "C" {
int IsObjectSlotUsed(GameArt *, int), GetObjectArtFrameCount(GameArt *, int, int),
    FindEndOfObjectTiles(GameArt *);
unsigned GetFreeObjectTileCount(GameArt *);
void MemFill32(unsigned, void *, unsigned), CompactObjectArtBlocks(GameArt *);
extern u8 gMessageBank[];
const char *GetMessageString(void *, int);
void CopyNameWithAlternateSuffix(GameArt *, const char *, char *, int);
int IsObjectAnimationNameTaken(GameArt *, char *, int, int), Strlen_020ab40c(const char *);
void SetSavedArtRate(ArtObject *, int, int);
int target_0202eed8(GameArt *, int, int);
}

extern "C" int AppendAnimationFrame(GameArt *art, int object, int animation) {
    if (object < 0 || object >= 15)
        return 0;
    if (animation < 0 || animation >= 4)
        return 0;
    if (!IsObjectSlotUsed(art, object))
        return 0;
    u16 tiles =
        (u16)(((&art->objects[object])->size + 1) * ((unsigned)(&art->objects[object])->size + 1));
    if (GetFreeObjectTileCount(art) < tiles)
        return 0;
    if (GetObjectArtFrameCount(art, object, animation) >= 4)
        return 0;
    int start = FindEndOfObjectTiles(art);
    ((Animation *)&(&art->objects[object])->animation[animation])
        ->frames[GetObjectArtFrameCount(art, object, animation)] = start;
    MemFill32(0, (u8 *)art + 0x3104 + start * 128, tiles * 128);
    ++((Animation *)&(&art->objects[object])->animation[animation])->frameCount;
    return 1;
}