typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

struct Pairs {
    struct { s16 x, y; } p[4];
};

extern "C" {
extern Pairs target_020b7544;
void target_0200d814(void *obj);
void target_0200d7bc(void *obj, int a, int b, int x, int y, int c, int d, int e);
}

extern "C" void main_0200da28_usa_Function(void *obj, int scale, u32 count)
{
    Pairs tbl = target_020b7544;
    int idx = 0;
    u16 pos;

    target_0200d814(obj);
    target_0200d7bc(obj, 0, -1, 0, 0, 0, 1, -1);
    for (pos = 2; pos < count; pos += 2) {
        target_0200d7bc(obj, pos, -1, (s16)(scale * tbl.p[idx].x), (s16)(scale * tbl.p[idx].y), 0, 1, -1);
        idx = (idx + 1) % 4;
    }
    target_0200d7bc(obj, count, -1, 0, 0, 0, 1, -1);
}
