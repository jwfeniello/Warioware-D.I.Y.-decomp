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
#define B(o) ((u8 *)self + (o))
#define STATE (*(int *)B(0x2dc44))

extern "C" void ov002_021e501c_usa_Function(void *self, void *arg)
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
        int s = STATE;
        if (s == 1) {
            target_0200ea20(B(0x17cb8), 0);
        } else if (s == 2 || s == 3) {
            target_021e5b10(self);
            target_021eb1ec(self, 1, 0);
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
            target_0200ea20(B(0x1062c), 1);
            target_021ea6d4(self, B(0x1062c));
            if (target_021a5d24) target_0202d760(target_021a5d24);
            if (target_021a2c60 == 0 && target_020c0b64 == 4 && target_021cad24[0xb08] != 0)
                target_0202c25c(target_021a2d24);
            break;
        case 3:
            target_021e7f88(self, target_021a2be0, 1);
            target_0200ea20(B(0x1062c), 1);
            target_021ea6d4(self, B(0x1062c));
            if (target_021a5d24) target_0202d760(target_021a5d24);
            break;
        case 4:
            target_021e69a8(self, STATE, a == 0, b == 0);
            target_021e97e8(self, 1, 1);
            break;
        case 5:
            target_021e812c(self, 0, 0, 0);
            break;
        case 6:
            target_021e8fe4(self, 0);
            break;
        case 7:
            target_021e907c(self, 0);
            break;
        }
    }
    target_020c0b64 = STATE;
    target_02012198(obj, 1, *(u16 *)B(0x2dc50), 1, 1);
    *(u32 *)(obj + 0xb4) = *(u32 *)(target_021ef7c0 + 0xf0);
    *(u32 *)(obj + 0xb8) = *(u32 *)(target_021ef7c0 + 0xf4) - 0x70;
}
