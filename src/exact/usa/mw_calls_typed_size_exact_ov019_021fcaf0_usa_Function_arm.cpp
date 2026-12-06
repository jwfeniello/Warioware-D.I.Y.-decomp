typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define F8(b, o) (*(u8 *)((u8 *)(b) + (o)))
#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define PTR(b, o) (*(u8 **)((u8 *)(b) + (o)))
#define SCENE (self + 0x7bc8)
#define ENTRY(i) (self + 0x5db98 + (i) * 0x118)
#define ITEM_A(i) (self + 0x9468 + (i) * 0x170)
#define ITEM_B(i) (self + 0x7ed8 + (i) * 0x170)

struct Scene {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
};

extern "C" {
extern void *target_021cb850;
void target_01ff9d5c(void *p);
void target_0200ea20(void *p, s32 v);
void target_021e9c3c(void *self);
void target_02010eb0(void *scene, void *node);
s32 target_02030a34(void *p, s32 i, s32 z);
s32 target_020313b4(void *p);
s32 target_02031618(void *p, s32 i);
s32 target_02030fec(void *p, s32 i);
void target_0200aa2c(void *p, s32 v);
void target_02033068(void *p);

void ov019_021fcaf0_usa_Function(u8 *self)
{
    s32 i, n, k;
    u8 *e, *b, *a;
    void **gp;

    PTR(self, 0x2b9a0) = self + 0x5db80;
    target_01ff9d5c(self + 0x2b99c);
    target_0200ea20(self + 0x6d28, 0);
    target_021e9c3c(self);
    ((Scene *)SCENE)->v18();
    target_02010eb0(SCENE, self + 0x7ca0);
    gp = &target_021cb850;
    for (i = 0; i < 0xf; i++) {
        if (target_02030a34(*gp, i, 0) == 0)
            target_02010eb0(SCENE, ENTRY(i));
    }
    for (n = target_020313b4(*gp) - 1; n >= 0; n--) {
        k = target_02031618(*gp, n);
        e = ENTRY(k);
        a = ITEM_A(k);
        b = ITEM_B(k);
        PTR(e, 0x104) = a;
        PTR(e, 0x108) = b;
        target_02010eb0(SCENE, e);
        target_0200aa2c(b + 0xc8, (s16)(target_02030fec(*gp, k) + 0x51));
        target_0200ea20(a, F8(self, 0x2b74c));
        target_02010eb0(SCENE, b);
    }
    target_02010eb0(SCENE, self + 0x7d68);
    for (n = target_020313b4(*gp) - 1; n >= 0; n--)
        target_02010eb0(SCENE, ITEM_A(target_02031618(*gp, n)));
    for (i = 0; i < 0xf; i++)
        target_02033068(ENTRY(i));
}
}
