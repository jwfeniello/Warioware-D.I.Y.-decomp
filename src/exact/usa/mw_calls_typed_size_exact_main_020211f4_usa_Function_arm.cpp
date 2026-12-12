/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSaveWorkerSession main_020211f4_usa_Function
#define MemClearWrapper target_02020b8c
#define AllocWorkerBufferAligned target_020261ac
#define CallWorkerFreeCallback target_0202621c
#define CopySessionRecord target_02022510
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
struct Table7 { int v[7]; };
struct Table8 { int v[4][2]; };
extern "C" const Table7 target_020b79d0;
extern "C" const Table8 target_020b79ec;
extern "C" void MemClearWrapper(int);
extern "C" void CopySessionRecord(u8 *, u32);
extern "C" void *AllocWorkerBufferAligned(u8 *, u32);
extern "C" void CallWorkerFreeCallback(u8 *, void *);
extern "C" void target_02244cb0(void *);
extern "C" void target_02215d88(int);
extern "C" void target_0222d96c(void *, int, int);

extern "C" void InitSaveWorkerSession(u8 *s, u32 arg, int a, int b, int c)
{
    if (s[0] != 0) MemClearWrapper(0x412);
    CopySessionRecord(s + 8, arg);
    void *p = AllocWorkerBufferAligned(s, 0x700);
    target_02244cb0(p);
    if (p != 0) CallWorkerFreeCallback(s, p);
    p = AllocWorkerBufferAligned(s, 0x40000);
    target_02215d88(2);
    Table7 t1 = target_020b79d0;
    if (a < 0 || a >= 7) MemClearWrapper(0x435);
    int v = t1.v[a];
    Table8 t2 = target_020b79ec;
    if (c < 0 || c >= 2) MemClearWrapper(0x450);
    if (b < 0 || b >= 4) MemClearWrapper(0x451);
    target_0222d96c(p, v, t2.v[b][c]);
    if (p != 0) CallWorkerFreeCallback(s, p);
}
