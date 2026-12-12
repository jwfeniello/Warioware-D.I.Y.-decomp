/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindEndOfObjectTiles main_020312bc_usa_FindEndOfObjectTiles
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Animation { u8 count, tiles[4], name[23]; };
struct Object { u8 size, header[21]; Animation animations[4]; u8 end[2]; };
struct Game { u8 header[0x3104]; u8 art[256][128]; Object objects[15]; };

extern "C" int FindEndOfObjectTiles(Game *game)
{
    int obj, anim, frame;
    u8 *ob, *ab;
    int n;
    unsigned high = 0;
    for (obj = 0; obj < 15; obj++) {
        ob = (u8 *)game + obj * 136;
        for (anim = 0; anim < 4; anim++) {
            ab = ob + anim * 28;
            n = ((Animation *)(ab + 0xb11a))->count;
            for (frame = 0; frame < n; frame++) {
                int side = ((Object *)(ob + 0xb104))->size;
                side++;
                int len = side * side;
                len = (u16)len;
                u16 end = ((Animation *)(ab + 0xb11a))->tiles[frame] + len;
                if (high < end)
                    high = end;
            }
        }
    }
    return high;
}
