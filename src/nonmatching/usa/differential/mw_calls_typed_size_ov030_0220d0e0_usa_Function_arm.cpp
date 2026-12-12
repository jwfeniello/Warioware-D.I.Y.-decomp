/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
#define FillWords_02095524 target_02095524
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void Copy32(const void *, void *, u32);
void FillWords_02095524(u32, void *, u32);
}

struct Tmp {
    u8 a[4];
    u8 b[0xc0];
};

extern "C" void ov030_0220d0e0_usa_Function(s32 idx, u8 *p)
{
    Tmp t;
    u8 *e4 = p + 0x444;
    u8 *rec = p + 0x470;
    s32 j;
    for (j = idx - 1; j >= 0; j--) {
        if (e4[idx * 4 + 2] < e4[j * 4 + 2])
            break;
        Copy32(e4 + j * 4, t.a, 4);
        Copy32(e4 + idx * 4, e4 + j * 4, 4);
        Copy32(t.a, e4 + idx * 4, 4);
        Copy32(rec + j * 0xc0, t.b, 0xc0);
        Copy32(rec + idx * 0xc0, rec + j * 0xc0, 0xc0);
        Copy32(t.b, rec + idx * 0xc0, 0xc0);
        idx = j;
    }
    FillWords_02095524(0, e4 + 0x28, 4);
    FillWords_02095524(0, rec + 0x780, 0xc0);
}
