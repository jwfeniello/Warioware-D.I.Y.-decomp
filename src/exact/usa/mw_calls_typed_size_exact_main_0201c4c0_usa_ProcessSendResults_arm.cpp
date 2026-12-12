/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessSendResults main_0201c4c0_usa_ProcessSendResults
#define RemoveOwnedChannelEntries target_0201b298
#define ReleaseChannelSlotByPointer target_02019b7c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemCopyWrapper target_0201856c
#define IsSendSlotComplete target_020188dc
#define GetChannelEntryForType target_0201b4fc
#define MarkChannelEntryAckBits target_0201c868
#define ClearChannelEntry target_0201c3ac
#define ClearAllChannelEntries target_0201c3c8
#define ComputeChannelMask target_0201c684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u32 DisableIrq(void);
extern "C" void SetIrqDisableBit(u32 state);
extern "C" void MemCopyWrapper(int line);
extern "C" int IsSendSlotComplete(u8 *item, u32 a, u32 b);
extern "C" u8 *GetChannelEntryForType(u8 *self, u32 kind);
extern "C" void MarkChannelEntryAckBits(u8 *self, u8 *item, int a, u32 b);
extern "C" void ClearChannelEntry(u8 *self, u8 *entry);
extern "C" void ClearAllChannelEntries(u8 *self);
extern "C" void RemoveOwnedChannelEntries(u8 *self, u8 *obj, int a);
extern "C" void ReleaseChannelSlotByPointer(u8 *self, u8 *obj);
extern "C" u32 ComputeChannelMask(u8 *self, u32 a, u32 b);

struct ScopeTag { int state; ScopeTag() {} ~ScopeTag() {} };
struct Item { char pad[0x18]; u32 f18; char pad2[0x28-0x1c]; u32 kind; };
struct Request { Item *owner; u32 other, key; u8 done, result, pad[2]; };
struct Manager { char pad[0x15e0]; u8 *slots[16]; char gap[16]; u32 count; Request requests[10]; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };

extern "C" void ProcessSendResults(u8 *self) {
    u8 done[10];
    {
        ScopeTag scope;
        u32 s = DisableIrq();
        u32 i;
        for (i = 0; i < 10; i++)
            done[i] = self[0x1640 + i * 16];
        SetIrqDisableBit(s);
    }
    u32 k;
    for (k = 0; k < 10; k++) {
        if (done[k] == 0)
            continue;
        Request *entry = &((Manager *)self)->requests[k];
        Item *item = entry->owner;
        if (item == 0)
            MemCopyWrapper(0xeeb);
        if (item != 0 && IsSendSlotComplete((u8 *)item, entry->other, entry->result) != 0) {
            u32 kind = item->kind;
            if (!(kind != 0xd && kind != 0xe)) {
                u8 *msg = *(u8 **)(GetChannelEntryForType(self, kind) + 0x48);
                if (msg != 0) {
                    u8 t = msg[0];
                    int ok; switch (t) { case 8: case 9: case 10: ok = 1; break; default: ok = 0; break; } if (ok) MarkChannelEntryAckBits(self, (u8 *)item, 0xff, item->f18);
                }
            }
        }
        ClearChannelEntry(self, (u8 *)entry);
    }
    ClearAllChannelEntries(self);
    for (int j = 0; j < 16; j++) {
        u8 *o = *(u8 **)(self + 0x15e0 + j * 4);
        if (o == 0)
            continue;
        ((Obj *)o)->v3();
        if (o[0x20] != 0) {
            o[0x21] = 1;
            RemoveOwnedChannelEntries(self, o, 0);
            ReleaseChannelSlotByPointer(self, o);
        } else if (ComputeChannelMask(self, *(u32 *)(o + 0x34), *(u32 *)(o + 0x24)) == 0) {
            RemoveOwnedChannelEntries(self, o, 0);
            ReleaseChannelSlotByPointer(self, o);
        }
    }
}
