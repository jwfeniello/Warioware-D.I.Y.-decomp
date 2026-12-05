typedef unsigned char u8; typedef unsigned int u32;
struct Table7 { int v[7]; };
struct Table8 { int v[4][2]; };
extern "C" const Table7 target_020b79d0;
extern "C" const Table8 target_020b79ec;
extern "C" void target_02020b8c(int);
extern "C" void target_02022510(u8 *, u32);
extern "C" void *target_020261ac(u8 *, u32);
extern "C" void target_0202621c(u8 *, void *);
extern "C" void target_02244cb0(void *);
extern "C" void target_02215d88(int);
extern "C" void target_0222d96c(void *, int, int);

extern "C" void main_020211f4_usa_Function(u8 *s, u32 arg, int a, int b, int c)
{
    if (s[0] != 0) target_02020b8c(0x412);
    target_02022510(s + 8, arg);
    void *p = target_020261ac(s, 0x700);
    target_02244cb0(p);
    if (p != 0) target_0202621c(s, p);
    void *q = target_020261ac(s, 0x40000);
    target_02215d88(2);
    Table7 t1 = target_020b79d0;
    if (a < 0 || a >= 7) target_02020b8c(0x435);
    Table8 t2 = target_020b79ec;
    int v = t1.v[a];
    if (c < 0 || c >= 2) target_02020b8c(0x450);
    if (b < 0 || b >= 4) target_02020b8c(0x451);
    target_0222d96c(q, v, t2.v[b][c]);
    if (q != 0) target_0202621c(s, q);
}
