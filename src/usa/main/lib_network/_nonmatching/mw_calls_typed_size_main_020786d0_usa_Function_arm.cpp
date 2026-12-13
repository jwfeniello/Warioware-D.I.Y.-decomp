/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Message;
struct Message {
    s32 (*func)(Message *);
    u8 *owner;
    void *thread;
};

extern "C" void target_02093b50(void *, Message **, int);
extern "C" u32 DisableIrq(void);
extern "C" void target_020937b0(void);
extern "C" void target_02093a10(void *, int, int);
extern "C" void target_0209397c(void *, s32, int);
extern "C" void target_02078590(Message *);
extern "C" void target_020937e4(void);
extern "C" void SetIrqDisableBit(u32);

extern "C" void main_020786d0_usa_Function(void *queue)
{
    Message *msg;
    for (;;) {
        s32 r;
        u32 irq;
        Message *m;
        target_02093b50(queue, &msg, 1);
        m = msg;
        if (m == 0)
            return;
        r = m->func(m);
        irq = DisableIrq();
        target_020937b0();
        target_02093a10(queue, 0, 0);
        if (m->owner)
            *(s32 *)(m->owner + 0x6c) = r;
        if (m->thread)
            target_0209397c(m->thread, r, 0);
        target_02078590(m);
        target_020937e4();
        SetIrqDisableBit(irq);
    }
}
