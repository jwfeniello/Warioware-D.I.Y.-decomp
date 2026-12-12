/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushScenePanelKeyframes main_0200da28_usa_Function
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

struct Pairs {
    struct { s16 x, y; } p[4];
};

extern "C" {
extern Pairs target_020b7544;
void UpdateAnimationTimer(void *obj);
void PushAnimationKeyframe(void *obj, int a, int b, int x, int y, int c, int d, int e);
}

extern "C" void PushScenePanelKeyframes(void *obj, int scale, u32 count)
{
    Pairs tbl = target_020b7544;
    int idx = 0;
    u16 pos;

    UpdateAnimationTimer(obj);
    PushAnimationKeyframe(obj, 0, -1, 0, 0, 0, 1, -1);
    for (pos = 2; pos < count; pos += 2) {
        PushAnimationKeyframe(obj, pos, -1, (s16)(scale * tbl.p[idx].x), (s16)(scale * tbl.p[idx].y), 0, 1, -1);
        idx = (idx + 1) % 4;
    }
    PushAnimationKeyframe(obj, count, -1, 0, 0, 0, 1, -1);
}
