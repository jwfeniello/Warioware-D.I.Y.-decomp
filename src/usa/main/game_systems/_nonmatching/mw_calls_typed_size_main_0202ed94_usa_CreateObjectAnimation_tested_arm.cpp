/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateObjectAnimation main_0202ed94_usa_CreateObjectAnimation
#define IsObjectSlotUsed target_02030964
#define GetFreeObjectTileCount target_0203135c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define CopyNameWithAlternateSuffix target_02031a70
#define IsObjectAnimationNameTaken target_020318e8
#define Strlen_020ab40c target_020ab40c
#define SetSavedArtRate target_0202e5d4
#define AppendAnimationFrame target_0202eed8
#define GetObjectArtFrameCount target_02031458
#define FindEndOfObjectTiles target_020312bc
#define MemFill32 target_02095568
#define CompactObjectArtBlocks target_02031728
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
int AppendAnimationFrame(GameArt *, int, int);
}

extern "C" int CreateObjectAnimation(GameArt *art, int volatile object, int volatile animation) {
    if (object < 0 || object >= 15)
        return 0;
    if (animation < 0 || animation >= 4)
        return 0;
    if (!IsObjectSlotUsed(art, object))
        return 0;
    ArtObject *obj = &art->objects[object];
    unsigned side = obj->size + 1;
    if (GetFreeObjectTileCount(art) < (u16)(side * side))
        return 0;
    Animation *anim = &obj->animation[animation];
    CopyNameWithAlternateSuffix(art, GetMessageString(gMessageBank, 16), anim->name, 1);
    {
        int i = 0;
        for (;;) {
            if (!(i < 4))
                break;
            if (!IsObjectAnimationNameTaken(art, anim->name, object, animation))
                break;
            anim->name[Strlen_020ab40c(anim->name) - 1]++;
            ++i;
        }
    }
    SetSavedArtRate(obj, animation, 2);
    return AppendAnimationFrame(art, object, animation);
}