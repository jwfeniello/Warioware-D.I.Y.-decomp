/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartChannelSession main_0201dce8_usa_StartChannelSession
#define GetLastChannelState target_0201e430
#define HasChannelEntries target_0201e46c
#define QueueChannelTransition target_0201e300
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
extern "C" int GetLastChannelState(u8 *);
extern "C" int HasChannelEntries(u8 *);
extern "C" void QueueChannelTransition(u8 *, int);
extern "C" u32 DisableIrq(void);
extern "C" void SetIrqDisableBit(u32);
extern "C" void MemCopyAsm(const void *, void *, u32);

extern "C" int StartChannelSession(u8 *s, u32 value, u8 flag)
{
    if (GetLastChannelState(s) == 3 && HasChannelEntries(s) == 0) {
        QueueChannelTransition(s, 0xa);
        if (GetLastChannelState(s) == 0xa) {
            volatile u32 irq = DisableIrq();
            s[0x23c3] = 1;
            *(u32 *)(s + 0x1754) = value;
            s[0x1a60] = flag;
            s[0x1a61] = flag;
            *(u32 *)(s + 0x1758) = value;
            s[0x1b44] = 1;
            MemCopyAsm(s + 0x1758, s + 0x1ad4, 0x70);
            SetIrqDisableBit(irq);
            return 1;
        }
    }
    return 0;
}
