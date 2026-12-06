typedef unsigned char u8;
typedef unsigned int u32;

struct Node;
typedef int (*CheckFunc)(Node *self);
typedef int (*UpdateFunc)(Node *self, int a, int b);

struct Iter {
    u32 w[2];
};

struct Node;
struct ListIt {
    u32 p;
};

struct FrameA {
    Iter end2;   // 0x00
    Iter tmp2;   // 0x08
};
struct FrameB {
    ListIt last;    // 0x18
    ListIt first;   // 0x1c
    Iter end1;   // 0x20
    Iter tmp1;   // 0x28
    Iter it2;    // 0x30
    Iter it1;    // 0x38
};

extern "C" {
int target_0200df5c(struct Node *obj, int a, int b);
void target_0200ffb8(Iter *out, void *list);
void target_02010028(Iter *out, void *list);
int target_0200ffa0(Iter *a, Iter *b);
struct Node **target_0200fff4(Iter *it);
void target_02010008(Iter *out, Iter *it, int unused);
void target_0200ffe0(struct ListIt *out, void *list);
void target_0201034c(struct ListIt first, struct ListIt last, void *compare);
int target_02010044(void *a, void *b);
}

struct Node {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual int Update(int changed, int redraw);
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual int Check();
    u8 pad4[0x1c];
    u8 b20_0 : 3;
    u8 enabled : 1;
    u8 b20_4 : 1;
    u8 active : 1;
    u8 noCallback : 1;
    u8 hidden : 1;
    u8 dirty : 1;
    u8 b21_1 : 1;
    u8 touched : 1;
    u8 b21_3 : 5;
    u8 pad22[0x40 - 0x22];
    u8 visible : 1;
    u8 stop : 1;
    u8 b40_2 : 6;
    u8 pad41[0x6c - 0x41];
    void (Node::*callback)();
    u8 pad74[0xc8 - 0x74];
    u32 list;
    u8 padcc[0xd4 - 0xcc];
    u8 sort;
};

#pragma always_inline on
static inline bool CanCall(Node *obj, void (Node::*p)()) { return p != 0 && !obj->noCallback; }

#define VCALL_CHECK(p) ((p)->Check())
#define VCALL_UPDATE(p, a, b) ((p)->Update((a), (b)))
#define CUR(it) (*target_0200fff4(it))

extern "C" int main_0201005c_usa_UpdateChildren(Node *obj, int changed, int redraw)
{
    FrameB fb;
    void (Node::*cb)();
    Iter tmp2;
    Iter end2;
    int extra;
    Node *child;

    if (!obj->active)
        return changed;
    changed = (changed | target_0200df5c(obj, changed, redraw)) != 0;
    redraw = (redraw | (VCALL_CHECK(obj) && !obj->hidden && obj->callback && !obj->noCallback)) != 0;

    target_0200ffb8(&fb.it1, &obj->list);
    while (target_02010028(&fb.end1, &obj->list), target_0200ffa0(&fb.it1, &fb.end1)) {
        child = CUR(&fb.it1);
        child->touched = 1;
        target_02010008(&fb.tmp1, &fb.it1, 0);
    }

    if (!obj->enabled || !obj->visible)
        return changed;

    if (obj->sort != 0) {
        fb.first.p = obj->list;
        target_0200ffe0(&fb.last, &obj->list);
        target_0201034c(fb.first, fb.last, (void *)target_02010044);
    }

    target_0200ffb8(&fb.it2, &obj->list);
    while (target_02010028(&end2, &obj->list), target_0200ffa0(&fb.it2, &end2)) {
        if (obj->hidden || obj->stop)
            break;
        if (CUR(&fb.it2)->enabled && CUR(&fb.it2)->visible) {
            int show;
            int dirty = CUR(&fb.it2)->dirty != 0;
            child = CUR(&fb.it2);
            int r = VCALL_UPDATE(child, changed, redraw);
            changed = (changed | (r | dirty)) != 0;
            extra = 0;
            show = 0;
            child = CUR(&fb.it2);
            if (VCALL_CHECK(child) != 0 && !CUR(&fb.it2)->hidden)
                show = 1;
            if (show) {
                show = 0;
                cb = CUR(&fb.it2)->callback;
                if (cb != 0 && !obj->noCallback)
                    show = 1;
                if (show)
                    extra = 1;
            }
            redraw = (redraw | extra) != 0;
        }
        target_02010008(&tmp2, &fb.it2, 0);
    }
    return changed;
}
