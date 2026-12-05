typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 *target_020c0b70;
extern u8 target_020c94f4[];
extern u8 target_021a0a6c[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021a0ae4[];
extern u8 target_021a0b34[];
extern u8 target_021f098c[];
extern u8 target_021f0e10[];
int target_02007eb0(int id);
void target_02007b0c(u8 *slot, u8 *data, int flag);
void target_02008fac(u8 *a, int b, u8 *c);
void target_02008a28(int id, u8 *data, int a, int b);
void target_0200906c(u8 *a, int b, int c, int d, int e, u8 *f, int g, int h);
void target_0200d814(u8 *p);
void target_0200d75c(u8 *p, int a, int b, int c, int d, int e);
void target_0200d7bc(u8 *p, int a, int b, int c, int d, int e, int f, int g);
int target_020b3f68(int id, u8 *table);
void target_0200ea20(u8 *sprite, int visible);
void target_0200aa2c(u8 *anim, int id);
void target_0200a90c(u8 *anim);
void target_02005b84(u8 *p, int v);
void target_02005ba4(u8 *p, int v);
int target_0200c558(int t, int t0, int t1, int v0, int v1);
}

#define I32(p, off) (*(int *)((p) + (off)))
#define S16(p, off) (*(short *)((p) + (off)))
#define SLOT(id) (target_021a0a6c + target_02007eb0(id) * 12)
#define TEXT(id) ((u16)target_020b3f68((id), target_020c0b70))

extern "C" int ov025_021e9838_usa_UpdateIntroSequence(u8 *self, int time)
{
    int frame = time >> 12;
    int i;

    if (I32(self, 0x44fe4) == 0 && frame > 0x3d) {
        u8 *line;
        I32(self, 0x44fe4) = 1;
        target_02007b0c(SLOT(0x14), target_021f098c, 0);
        target_02007b0c(SLOT(0x24), target_021f098c, 0);
        target_02008fac(target_021a0af8, 0, self + 0x427cc);
        target_02008fac(target_021a0b48, 0, self + 0x427e0);
        target_02008a28(0x36, target_021f0e10, 0, 1);

        line = self + 0x42ef0;
        S16(self, 0x42ee0) = 0;
        S16(self, 0x42ee2) = 0;
        target_0200d814(line);
        target_0200d75c(line, TEXT(0x3840), -1, -32, -32, 0);
        target_0200d75c(line, TEXT(0x4dd0), 1, -22, 0x7f, 1);
        target_0200d75c(line, TEXT(0x6018), 1, 0x70, 0x7f, 1);
        target_0200d7bc(line, TEXT(0x6090), 2, 0x6e, 0x7d, 4, 1, 0x117);
        target_0200d75c(line, TEXT(0x6720), 2, 0x73, 0x45, 4);
        target_0200d75c(line, TEXT(0x6978), 2, 0x73, 0x45, 2);
        target_0200d75c(line, TEXT(0x6e28), 2, 0x78, 0x7d, 2);
        target_0200d75c(line, TEXT(0x6ea0), 4, 0x78, 0x7d, 2);
        target_0200d75c(line, TEXT(0x7788), 4, 0x78, 0x7d, 2);
        target_0200d75c(line, TEXT(0x7800), 5, 0x78, 0x7d, 2);
        self[0x42ef8] &= ~2;
        target_0200ea20(self + 0x42ecc, 1);

        line = self + 0x434b0;
        S16(self, 0x434a0) = 0;
        S16(self, 0x434a2) = 0;
        target_0200d814(line);
        target_0200d75c(line, TEXT(0x3840), 0, -22, 0x7d, 4);
        target_0200d75c(line, TEXT(0x4650), 0, 0x78, 0x7d, 0);
        target_0200d75c(line, TEXT(0x6ea0), -1, -32, -32, 0);
        self[0x434b8] &= ~2;
        target_0200ea20(self + 0x4348c, 1);

        target_0200d814(self + 0x43900);
        target_0200aa2c(self + 0x439a4, 0x11);
        target_0200a90c(self + 0x439a4);
        S16(self, 0x438f0) = 0x80;
        S16(self, 0x438f2) = 0x3c;
        target_0200ea20(self + 0x438dc, 0);

        target_0200d814(self + 0x43d50);
        target_0200aa2c(self + 0x43df4, 0x15);
        S16(self, 0x43d40) = 0x200;
        S16(self, 0x43d42) = 0x63;
        target_0200ea20(self + 0x43d2c, 1);

        for (i = 0; i < 3; i++)
            target_0200ea20(self + 0x43e9c + i * 0x170, 1);
        target_0200ea20(self + 0x42d5c, 1);
        target_0200ea20(self + 0x43a4c, 1);
        target_0200ea20(self + 0x43bbc, 1);
        self[0x44fe3] = 0;
        self[0x44ff8] = 0;
    }

    switch (I32(self, 0x44fe4)) {
    case 0:
        if (frame > 0x3c) {
            I32(target_020c94f4, 0x10) |= 2;
            I32(target_020c94f4, 0x138) |= 2;
            target_0200906c(target_021a0ae4, 0, 0, 0x40, 0x18, self + 0x42380, 0, 0);
            target_0200906c(target_021a0b34, 0, 0, 0x40, 0x18, self + 0x423e4, 0, 0);
            target_02008fac(target_021a0af8, 0, self + 0x42394);
            target_02008fac(target_021a0b48, 0, self + 0x423f8);
        } else if (frame > 9) {
            target_02008fac(target_021a0af8, 0, self + 0x42358);
            target_02008fac(target_021a0b48, 0, self + 0x423bc);
        }
        break;
    case 1: {
        int pos;
        if (frame > 0xb4) {
            target_0200ea20(self + 0x438dc, 1);
            if (self[0x44fe3] == 0) {
                target_02005b84(self + 0x411c8, 0x1ee);
                self[0x44fe3] = 1;
            }
        }
        if (frame >= 0x14b && frame <= 0x1a4) {
            I32(self, 0x44fdc) = target_0200c558(frame, 0x14b, 0x1a4, 0, 0x180000);
            if (self[0x44ff8] == 0) {
                target_02005ba4(self + 0x44ff0, 0x118);
                self[0x44ff8] = 1;
            }
        }
        pos = I32(self, 0x44fdc) >> 12;
        if (pos <= 0x100) {
            I32(target_020c94f4, 0xbc) = pos;
            I32(target_020c94f4, 0x1e4) = pos;
        } else {
            I32(target_020c94f4, 0xbc) = pos - 0x100;
            I32(target_020c94f4, 0x1e4) = pos - 0x100;
            target_0200906c(target_021a0ae4, 0, 0, 0x30, 0x18, self + 0x42380, 0x20, 0);
            target_0200906c(target_021a0b34, 0, 0, 0x30, 0x18, self + 0x423e4, 0x20, 0);
        }
        pos = I32(self, 0x44fdc) >> 12;
        S16(self, 0x438f0) = 0x80 - pos;
        S16(self, 0x43d40) = 0x200 - pos;
        for (i = 0; i < 3; i++)
            S16(self + i * 0x170, 0x43eb0) = i * 8 + 0x8e - pos;
        break;
    }
    }

    return frame >= 0x1a4;
}
