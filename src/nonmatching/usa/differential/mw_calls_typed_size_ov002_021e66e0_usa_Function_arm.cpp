typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" {
void target_02003e9c(void *);
void target_021eb2c8(void *, int, u32, int);
extern u8 target_020c94f4[];
}
#define G(o) (*(u32 *)(target_020c94f4 + (o)))

extern "C" void ov002_021e66e0_usa_Function(void *self, int state, int a, int b)
{
    if (a) {
        switch (state) {
        case 0:
            G(0x14c) = 2; G(0x174) = 2; G(0x138) |= 1; G(0x158) = 1; G(0x190) = 2; G(0x198) = 1;
            G(0x1e4) = 0; G(0x1e8) = 0; G(0x1f4) = 0; G(0x1f8) = 0; G(0x23c) = 0;
            break;
        case 1:
            G(0x14c) = 1; G(0x138) = (G(0x138) & ~0xa) | 1; G(0x158) = 5; G(0x190) = 1; G(0x198) = 2;
            G(0x1e4) = 0; G(0x1e8) = 0; G(0x23c) = 0;
            break;
        case 2: case 3:
            G(0x14c) = 1; G(0x20c) = 0; G(0x214) = 0xff; G(0x1e4) = 0; G(0x1e8) = 0; G(0x23c) = 0;
            *(u16 *)((u8 *)self + 0x18098) = 0xff;
            break;
        case 4: case 5: case 7:
            G(0x14c) = 1; G(0x23c) = 0;
            break;
        case 6:
            G(0x14c) = 0; G(0x20c) = 0; G(0x214) = 0xff; G(0x1e4) = 0; G(0x1e8) = 0; G(0x23c) = 0;
            break;
        }
    }
    if (b) {
        switch (state) {
        case 0: case 1:
            G(4) = 2; G(0x10) = (G(0x10) & ~4) | 1;
            break;
        case 2: case 3: {
            G(4) = 2; G(0x10) = (G(0x10) & ~1) | 0xc; G(0x6c) = 2; G(0x70) = 1; G(0x48) = 5; G(0x60) = 3;
            G(0x8c) = 0; G(0x90) = 0; G(0xac) = 0; G(0xb0) = 0; G(0xc4) = 0; G(0xc8) = 0; G(0xcc) = 0; G(0xd0) = 0;
            u32 v = *(u32 *)((u8 *)self + 0x2dc7c);
            if (v != 0x1000) target_021eb2c8(self, 0x1000, v, state);
            break;
        }
        case 4:
            G(4) = 0; G(0x10) |= 0xd; G(0x34) = 1; G(0x48) = 3; G(0xcc) = 0; G(0xd0) = 0;
            break;
        case 5:
            G(4) = 0; G(0x70) = 0; G(0x10) |= 0xd; G(0x4c) = 1; G(0x48) = 1; G(0x60) = 3;
            G(4) = 0;
            break;
        case 6:
            G(4) = 0;
            break;
        case 7:
            G(4) = 0; G(0x10) |= 0xd; G(0x6c) = 1; G(0x70) = 2; G(0x34) = 2; G(0x4c) = 1; G(0x48) = 1; G(0x60) = 4;
            G(0xc4) = 0; G(0xc8) = 0xc0; G(0xcc) = 0; G(0xd0) = 0x18;
            break;
        }
    }
    target_02003e9c(target_020c94f4);
}
