#pragma always_inline on
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" {
void *target_020b6384(void *, void *, void *, int);
void target_020402b8(void *);
void target_021e66e0(void *, int, int, int);
void target_021e69a8(void *, int, int, int);
void target_0200ea20(void *, int);
void target_021e5b10(void *);
void target_021eb1ec(void *, int, int);
void target_021e751c(void *);
void target_021e7d4c(void *, int, int);
void target_021e7f88(void *, int, int);
void target_021ea6d4(void *, void *);
void target_0202d760(void *);
void target_0202c25c(void *);
void target_021e97e8(void *, int, int);
void target_021e907c(void *, int);
void target_021e812c(void *, int, int, int);
void target_021e8fe4(void *, int);
void target_02012198(void *, int, int, int, int);
extern u8 target_020c0544[], target_020c0570[];
extern int target_021a2be0;
extern u8 target_021a5d24[];
extern int target_021a2c60;
extern int target_020c0b64;
extern u8 target_021cad24[];
extern u8 target_021a2d24[];
extern u8 target_021ef7c0[];
}
struct Obj { void Release() { if (this) target_0202d760(this); } };
struct Pos { int x, y; };
#define B(o) ((u8 *)self + (o))
struct Self { u8 pad[0x1062c]; u8 sub[0x2dc44 - 0x1062c]; int state; u8 pad2[8]; u16 h50; };
#define STATE (self->state)

extern "C" void ov002_021e501c_usa_Function(Self *self, void *arg)
{
    u8 *obj = (u8 *)arg;
    if (obj) obj = (u8 *)target_020b6384(obj, target_020c0544, target_020c0570, -1);
    target_020402b8(B(0x18128));
    if (!obj) return;
    u32 flags = *(u32 *)(obj + 0xc8);
    int a = (flags & 0x20) ? 1 : 0;
    int b = (flags & 0x10) ? 1 : 0;
    target_021e66e0(self, STATE, a, b);
    target_021e69a8(self, STATE, a, b);
    if (a) {
        switch (STATE) {
        case 1:
            target_0200ea20(B(0x17cb8), 0);
            break;
        case 2:
        case 3:
            target_021e5b10(self);
            target_021eb1ec(self, 1, 0);
            break;
        }
    }
    if (b) {
        target_021e751c(self);
        switch (STATE) {
        case 1:
            target_0200ea20(B(0x10274), 1);
            break;
        case 2:
            target_021e7d4c(self, target_021a2be0, 1);
            target_0200ea20(self->sub, 1);
            target_021ea6d4(self, B(0x1062c));
            ((Obj *)target_021a5d24)->Release();
            if (target_021a2c60 == 0 && target_020c0b64 == 4 && target_021cad24[0xb08] != 0)
                target_0202c25c(target_021a2d24);
            break;
        case 3:
            target_021e7f88(self, target_021a2be0, 1);
            target_0200ea20(self->sub, 1);
            target_021ea6d4(self, B(0x1062c));
            ((Obj *)target_021a5d24)->Release();
            break;
        case 4:
            target_021e69a8(self, *(volatile int *)&STATE, a == 0, b == 0);
            target_021e97e8(self, 1, 1);
            break;
        case 7:
            target_021e907c(self, 0);
            break;
        case 5:
            target_021e812c(self, 0, 0, 0);
            break;
        case 6:
            target_021e8fe4(self, 0);
            break;
        }
    }
    target_020c0b64 = STATE;
    target_02012198(obj, 1, ((Self *)self)->h50, 1, 1);
    Pos pos = *(Pos *)(target_021ef7c0 + 0xf0);
    pos.y -= 0x70;
    *(Pos *)(obj + 0xb4) = pos;
}
