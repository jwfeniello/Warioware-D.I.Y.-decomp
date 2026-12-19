/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateMicrogameObject main_0202ea98_usa_CreateMicrogameObject
#define WriteRuleBits target_0202d610
#define gMessageBank target_021a2760
#define IsObjectSlotUsed target_02030964
#define IsMicrogameObjectNameTaken target_0203187c
#define GetFreeObjectTileCount target_0203135c
#define Strlen_020ab40c target_020ab40c
#define GetMessageString target_0200c3cc
#define CopyNameWithCyclingSuffix target_02031964
/* NAMES END */
typedef unsigned char u8;

struct Animation {
    u8 active, pad[27];
};

struct Object {
    u8 size, active;
    char name[20];
    Animation animation[4];
    u8 reserved[2];
};

struct Game {
    u8 pad[0xb104];
    Object objects[15];
};

extern "C" {
extern char gMessageBank[];
int IsObjectSlotUsed(Game *, signed char), IsMicrogameObjectNameTaken(Game *, char *, int);
unsigned GetFreeObjectTileCount(Game *), Strlen_020ab40c(const char *);
char *GetMessageString(void *, int);
void CopyNameWithCyclingSuffix(Game *, char *, char *, int),
    WriteRuleBits(u8 *, unsigned, unsigned, unsigned);
}

extern "C" int CreateMicrogameObject(Game *game, int index, int size) {
    if (index < 0 || index >= 15)
        return 0;
    unsigned char valid = size >= 0 && size < 4 ? 1 : 0;
    if (!(valid == 1))
        return 0;
    if (IsObjectSlotUsed(game, index))
        return 0;
    int side = size + 1;
    if (GetFreeObjectTileCount(game) < (unsigned short)(side * side))
        return 0;
    Object &object = game->objects[index];
    object.active = 1;
    object.size = size;
    CopyNameWithCyclingSuffix(game, GetMessageString(gMessageBank, 37), object.name, 1);
    for (int i = 0; i < 15; ++i) {
        if (!IsMicrogameObjectNameTaken(game, object.name, index))
            break;
        Object *entry = game->objects + index;
        ((u8 *)entry)[Strlen_020ab40c(entry->name) + 1]++;
    }
    for (int n = 0; n < 6; ++n) {
        for (int i = 0; i < 6; ++i) {
            WriteRuleBits(((u8 *)((u8 *)(u8 *)game + 0xbb89 + index * 720 + n * 120) + i * 8), 0, 4,
                          0);
            WriteRuleBits(((u8 *)((u8 *)(u8 *)game + 0xbb89 + index * 720 + n * 120) + i * 8), 52,
                          2, 0);
        }
        for (int i = 0; i < 6; ++i) {
            u8 *entry = (u8 *)game + 0xbbb9 + index * 720 + n * 120 + i * 12;
            WriteRuleBits(entry, 0, 4, 0);
            WriteRuleBits(entry, 68, 2, 0);
        }
    }
    for (int i = 0; i < 4; ++i)
        object.animation[i].active = 0;
    return 1;
}