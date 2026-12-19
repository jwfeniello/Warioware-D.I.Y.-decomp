/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_ReadMessage target_02093b50
#define DisableIrq target_02094b6c
#define OS_DisableScheduler target_020937b0
#define OS_ReceiveMessage target_02093a10
#define OS_SendMessage target_0209397c
#define SOCLi_FreeCommandPacket target_02078590
#define OS_EnableScheduler target_020937e4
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

extern "C" void OS_ReadMessage(void *, Message **, int);
extern "C" u32 DisableIrq(void);
extern "C" void OS_DisableScheduler(void);
extern "C" void OS_ReceiveMessage(void *, int, int);
extern "C" void OS_SendMessage(void *, s32, int);
extern "C" void SOCLi_FreeCommandPacket(Message *);
extern "C" void OS_EnableScheduler(void);
extern "C" void SetIrqDisableBit(u32);

extern "C" void main_020786d0_usa_Function(void *queue)
{
    Message *msg;
    for (;;) {
        s32 r;
        u32 irq;
        Message *m;
        OS_ReadMessage(queue, &msg, 1);
        m = msg;
        if (m == 0)
            return;
        r = m->func(m);
        irq = DisableIrq();
        OS_DisableScheduler();
        OS_ReceiveMessage(queue, 0, 0);
        if (m->owner)
            *(s32 *)(m->owner + 0x6c) = r;
        if (m->thread)
            OS_SendMessage(m->thread, r, 0);
        SOCLi_FreeCommandPacket(m);
        OS_EnableScheduler();
        SetIrqDisableBit(irq);
    }
}
