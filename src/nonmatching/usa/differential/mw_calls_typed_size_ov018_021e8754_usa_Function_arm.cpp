typedef unsigned char u8;
typedef signed char s8;

extern "C" {
extern u8 target_020c97d8[];
extern int target_021a2c48;
extern u8 *target_021a2c50;
extern int target_021a2bac;
unsigned short *target_02005950(void *, int);
int target_021e6d90(u8 *, int);
int target_020b3f68(int, int);
void target_021de4e0(int *, int, int);
void target_0200d814(u8 *);
void target_0200d75c(u8 *, int, int, int, int, int);
void target_021eb994(u8 *, int, int, int, int, int);
void target_021ebb68(u8 *, int, int, int, int);
void target_021ea7ec(u8 *);
void target_021eb22c(u8 *, int);
int target_021ec028(u8 *, int);
void target_021e81bc(u8 *, u8 *);
void target_021ea6a8(u8 *, int);
void target_021eac94(u8 *);
void target_021ea40c(u8 *);
void target_02039d3c(u8 *);
void target_021eaf3c(u8 *);
void target_02005bbc(u8 *, int);
void target_021ea1b8(u8 *);
// 021e9dac reaches a copy helper (020956d8) that the comparison counts as reading r3;
// retail leaves the 0x2bf04 bound there, so it is passed explicitly.
void target_021e9dac(u8 *, int, int, int);
}

#define G(o) (*(int *)(s + (o)))
#define CUR G(0x2b754)
#define PTR (*(u8 **)(s + 0x2b758))
#define MODE (target_021a2c48)
#define TABLE (target_021a2c50 + target_021a2bac * 0x114)

extern "C" void ov018_021e8754_usa_Function(u8 *s, u8 *w) {
    int loc[3];
    if ((s[0x4b8d] >> 6) & 1)
        return;
    int idx = w[0x1e];
    short wx = *(short *)(w + 0x10);
    unsigned short *p = target_02005950(target_020c97d8, idx);
    short x = (short)(*p - wx);
    int y = target_021e6d90(w, idx);
    short state = *(short *)(s + 0x26c2);
    if (state == 0) {
        int old = CUR;
        if (old == -1)
            return;
        loc[2] = target_020b3f68(x + 0x60, 12);
        target_021de4e0(&loc[2], 0, 15);
        CUR = G(0x2b74c) + loc[2];
        int mode = MODE;
        int blocked;
        if (mode != 4) {
            blocked = (s8)(TABLE + mode * 32)[CUR + 7] != -1;
        } else {
            u8 *b = TABLE + 7 + CUR;
            blocked = (s8)b[0xe0] != -1 && (s8)b[0x80] != -1;
        }
        if (blocked)
            CUR = old;
        if (old != CUR)
            G(0x2b764) = 0;
        u8 *prev = PTR;
        PTR = s + 0xb08c + CUR * 0x170;
        if (MODE != 4) {
            loc[1] = target_020b3f68(0x4a - y, 6);
            target_021de4e0(&loc[1], 0, 0x18);
            int r = loc[1];
            u8 *row = TABLE + 7 + MODE * 32;
            int was = (s8)row[old];
            if (!(CUR == old && r == was)) {
                row[old] = 0xff;
                (TABLE + MODE * 32)[CUR + 7] = (u8)r;
                short dy = (short)((r - was) * 6);
                short dx = (short)((old - CUR) * 12);
                if (prev) {
                    dx = (short)(dx + *(short *)(prev + 0x38));
                    dy = (short)(dy + *(short *)(prev + 0x3a));
                }
                target_0200d814(PTR + 0x24);
                target_0200d75c(PTR + 0x24, 0, -1, dx, dy, 4);
                target_0200d75c(PTR + 0x24, 8, -1, 0, 0, 0);
                *(short *)(PTR + 0x16) = (short)(-r * 6 + 0x48);
                target_021eb994(s, 0xb, MODE, r, 0, 0);
            }
            target_021ea7ec(s);
            target_021eb22c(s, r);
        } else {
            loc[0] = target_020b3f68(0x4e - y, 11);
            target_021de4e0(&loc[0], 0, 0xd);
            int r = loc[0];
            u8 *row = TABLE + 7 + 0x80;
            int was = (s8)row[old];
            if (!(CUR == old && r == was)) {
                if (CUR != old) {
                    row[old] = 0xff;
                    int k = target_021ec028(s, CUR);
                    u8 *b = TABLE + 7 + 0x80;
                    target_021e81bc(b + k * 32 + CUR, b + CUR);
                }
                (TABLE + CUR)[0x87] = (u8)r;
                short dx = (short)((old - CUR) * 12);
                short dy = (short)((r - was) * 6);
                if (prev) {
                    dx = (short)(dx + *(short *)(prev + 0x38));
                    dy = (short)(dy + *(short *)(prev + 0x3a));
                    target_0200d814(prev + 0x24);
                    *(short *)(prev + 0x38) = 0;
                    *(short *)(prev + 0x3a) = 0;
                }
                target_0200d814(PTR + 0x24);
                target_0200d75c(PTR + 0x24, 0, -1, dx, dy, 4);
                target_0200d75c(PTR + 0x24, 8, -1, 0, 0, 0);
                *(short *)(PTR + 0x16) = (short)(-r * 11 + 0x48);
                target_021ebb68(s, 0xf, r, 0, 0);
            }
            target_021ea6a8(s, old);
            target_021ea6a8(s, CUR);
        }
        target_021eac94(s);
        target_021ea40c(s);
        target_02039d3c(s);
    } else if (state == 2) {
        int m = G(0x2b744);
        if (m == 1) {
            int a = G(0x2bef8);
            int o0 = G(0x2bf00);
            int o8 = G(0x2bf08);
            if (x >= a) {
                G(0x2bf00) = target_020b3f68(a + 0x60, 12) * 12;
                G(0x2bf08) = (target_020b3f68(x + 0x60, 12) + 1) * 12;
            } else {
                G(0x2bf08) = (target_020b3f68(a + 0x60, 12) + 1) * 12;
                G(0x2bf00) = target_020b3f68(x + 0x60, 12) * 12;
            }
            target_021de4e0((int *)(s + 0x2bf00), 0, 0xc0);
            target_021de4e0((int *)(s + 0x2bf08), 0, 0xc0);
            target_021ea40c(s);
            if (!(G(0x2bf00) == o0 && G(0x2bf08) == o8))
                target_021eaf3c(s);
            target_02005bbc(s + 0x23484, 0x2f);
            target_02039d3c(s);
        } else if (m == 3) {
            int o10 = G(0x2bf10);
            int o14 = G(0x2bf14);
            G(0x2bf10) = target_020b3f68(x - G(0x2bef8), 12) * 12;
            if (MODE != 4)
                G(0x2bf14) = target_020b3f68(y - G(0x2befc), 6) * 6;
            else
                G(0x2bf14) = target_020b3f68(y - G(0x2befc), 11) * 11;
            int lim = 0xb4 - G(0x2bf00);
            if (G(0x2bf10) > lim)
                G(0x2bf10) = lim;
            lim = 0xc - G(0x2bf08);
            if (G(0x2bf10) < lim)
                G(0x2bf10) = lim;
            int lo;
            if (MODE != 4) {
                lim = 0x90 - G(0x2bf04);
                if (G(0x2bf14) > lim)
                    G(0x2bf14) = lim;
                lo = -0x90 - G(0x2bf04);
            } else {
                lim = 0x8f - G(0x2bf04);
                if (G(0x2bf14) > lim)
                    G(0x2bf14) = lim;
                lo = -0x8f - G(0x2bf04);
            }
            if (G(0x2bf14) < lo)
                G(0x2bf14) = lo;
            if (!(G(0x2bf10) == o10 && G(0x2bf14) == o14))
                target_021ea1b8(s);
            target_021e9dac(s, 0, 0, G(0x2bf04));
            target_021ea7ec(s);
            target_021eac94(s);
            target_021ea40c(s);
            target_02039d3c(s);
            target_02005bbc(s + 0x23484, 0x32);
        }
    }
}
