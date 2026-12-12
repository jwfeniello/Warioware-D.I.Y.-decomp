/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelStates main_0201f048_usa_UpdateChannelStates
#define SetChannelActive target_0201a75c
#define GetChannelCurrentIndex target_0201e18c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define SetChannelModeAndConfigure target_02019fe8
#define MarkChannelPeerActive target_0201de24
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
#define REC(s, i) ((s) + 0x17ca + (i) * 0x23)
#define LINK(s) (*(u8 **)((s) + 0x1750))
extern "C" u32 DisableIrq(void);
extern "C" void SetIrqDisableBit(u32);
extern "C" u32 GetChannelCurrentIndex(u8 *);
extern "C" void SetChannelModeAndConfigure(u8 *, u32);
extern "C" void SetChannelActive(u8 *, u32, int);
extern "C" void MarkChannelPeerActive(u8 *, u32);

extern "C" void UpdateChannelStates(u8 *s)
{
    u8 prev[16], a[16], b[16];
    u32 i;
    u32 irq = DisableIrq();
    for (i = 0; i < 16; i++) {
        u8 *r = REC(s, i);
        prev[i] = r[0];
        a[i] = r[0x21];
        b[i] = r[0x22];
        r[0] = r[0x20];
        r[0x21] = 0;
        r[0x22] = 0;
    }
    SetIrqDisableBit(irq);
    if (GetChannelCurrentIndex(s) != 0xff && a[GetChannelCurrentIndex(s)] != 0)
        SetChannelModeAndConfigure(LINK(s), GetChannelCurrentIndex(s));
    for (i = 0; i < 16; i++) {
        if (a[i] == 0 && b[i] == 0) continue;
        u8 *r = REC(s, i);
        int on = prev[i];
        if (on != 0 && b[i] != 0) {
            on = 0;
            SetChannelActive(LINK(s), i, on);
        } else if (on == 0 && a[i] != 0) {
            on = 1;
            SetChannelActive(LINK(s), i, on);
        }
        if (on == 0 && r[0] != 0) SetChannelActive(LINK(s), i, 1);
        else if (on != 0 && r[0] == 0) SetChannelActive(LINK(s), i, 1);
        if (s[0x23c3] != 0 && s[0x1a61] == 0 && r[0] != 0) MarkChannelPeerActive(s, i);
    }
}
