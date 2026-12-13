/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartSearch target_0220e124
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
s32 target_0220dae0(s32);
s32 target_0220e710(u8 *);
s32 target_0220e2f8(u8 *);
void RestartSearch(s32);
}

struct Nib { u8 lo : 4; u8 hi : 4; };
#define NAME_OR_6(p) (((Nib *)((p) + 0xd0b))->hi >= 1 ? 6 : target_0220e2f8(p))

extern "C" s32 ov030_0220e588_usa_Function(u8 *p, s32 s)
{
    switch (s) {
    case 3:
        if (p[0xd12] != 0 || *(u16 *)(p + 0xd16) != 0) {
            if (target_0220dae0(1) != 0)
                s = 4;
            else
                s = target_0220e710(p);
        } else
            s = NAME_OR_6(p);
        break;
    case 4:
        s = target_0220e710(p);
        break;
    case 5:
        s = NAME_OR_6(p);
        break;
    }
    RestartSearch(s);
    return s;
}
