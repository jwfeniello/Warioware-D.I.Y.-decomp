/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseChannelSlot main_0201c6ac_usa_ReleaseChannelSlot
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemCopyWrapper target_0201856c
#define RemoveOwnedChannelEntries target_0201b298
#define ClearChannelEntry target_0201c3ac
#define SetChannelSlotMode target_02018774
/* NAMES END */
struct Owner{char pad[33];unsigned char closed;};struct Request{Owner* owner;unsigned other,key;unsigned char done,result,pad[2];};struct Manager{char pad[0x15e0];Owner* slots[16];char gap[16];unsigned count;Request requests[10];};extern "C"{unsigned DisableIrq();void SetIrqDisableBit(unsigned),MemCopyWrapper(int),RemoveOwnedChannelEntries(Manager*,Owner*,int),ClearChannelEntry(Manager*,Request*),SetChannelSlotMode(Owner*,int);}
struct ScopeTag{int state;ScopeTag(){}~ScopeTag(){}};
struct InterruptGuard{unsigned previous;InterruptGuard():previous(DisableIrq()){}~InterruptGuard(){SetIrqDisableBit(previous);}};



extern "C" void ReleaseChannelSlot(Manager* const s,unsigned slot,int keep){if(slot>=16)MemCopyWrapper(3928);if(s->slots[slot]){if(!keep&&!s->slots[slot]->closed)RemoveOwnedChannelEntries(s,s->slots[slot],1);if(!keep){ScopeTag scope;int i;unsigned irq=DisableIrq();for(i=0;i<10;++i)if(((Request*)((char*)s+i*16+0x1634))->owner==s->slots[slot])ClearChannelEntry(s,(Request*)((char*)s+i*16+0x1634));SetIrqDisableBit(irq);}SetChannelSlotMode(s->slots[slot],0);s->slots[slot]=0;}}