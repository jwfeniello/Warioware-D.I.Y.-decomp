/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateMelodyPhraseNotes ov018_021f9d40_usa_Function
#define BuildGeneratorMelodicPhrase target_021fa5a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))

struct Bytes7 {
    u8 b[7];
};

struct Bytes8 {
    u8 b[8];
};

struct Entry4 {
    u8 count;
    u8 b1;
    u8 b2;
    u8 mask;
};

struct Entry10 {
    u8 b0;
    u8 b1;
    s8 vals[8];
};

extern "C" void BuildGeneratorMelodicPhrase(void *, Bytes7, s32, s32, s32);

extern "C" void GenerateMelodyPhraseNotes(u8 *a, s8 *out, s32 k)
{
    Entry4 ent[4];
    Entry10 tmp[4];
    s32 last = -1;
    s32 i, n, j, o, idx, mode;
    u8 *e;

    for (i = 0; i < 4; i++) {
        idx = i + k * 4;
        mode = 2;
        if (i == 0)
            mode = 1;
        else if (i == 3)
            mode = 4;
        e = FP(a, 0x3564) + FS8(a + idx, 0x3511) * 4;
        ent[i].count = e[0];
        ent[i].b1 = e[1];
        ent[i].b2 = e[2];
        ent[i].mask = e[3];
        BuildGeneratorMelodicPhrase(a, *(Bytes7 *)(a + idx * 7 + 0x351c), ent[i].count, last, mode);
        tmp[i].b0 = F8(a, 0x3554);
        tmp[i].b1 = F8(a, 0x3555);
        *(Bytes8 *)tmp[i].vals = *(Bytes8 *)(a + 0x3556);
        n = 0;
        for (j = 0; j < 8; j++) {
            o = j + i * 8;
            if (((ent[i].mask >> (7 - j)) & 1) && n < ent[i].count) {
                last = tmp[i].vals[n];
                n = n + 1;
                out[o] = last;
                if (last < FS8(a, 0x351a))
                    a[0x351a] = last;
                if (last > FS8(a, 0x351b))
                    a[0x351b] = last;
            } else {
                out[o] = -1;
            }
        }
    }
}
