struct Owner{char pad[33];unsigned char closed;};struct Request{Owner* owner;unsigned other,key;unsigned char done,result,pad[2];};struct Manager{char pad[0x15e0];Owner* slots[16];char gap[16];unsigned count;Request requests[10];};extern "C"{unsigned target_02094b6c();void target_02094b80(unsigned),target_0201856c(int),target_0201b298(Manager*,Owner*,int),target_0201c3ac(Manager*,Request*),target_02018774(Owner*,int);}
struct ScopeTag{int state;ScopeTag(){}~ScopeTag(){}};
struct InterruptGuard{unsigned previous;InterruptGuard():previous(target_02094b6c()){}~InterruptGuard(){target_02094b80(previous);}};



extern "C" void main_0201c6ac_usa_ReleaseChannelSlot(Manager* const s,unsigned slot,int keep){if(slot>=16)target_0201856c(3928);if(s->slots[slot]){if(!keep&&!s->slots[slot]->closed)target_0201b298(s,s->slots[slot],1);if(!keep){ScopeTag scope;int i;unsigned irq=target_02094b6c();for(i=0;i<10;++i)if(((Request*)((char*)s+i*16+0x1634))->owner==s->slots[slot])target_0201c3ac(s,(Request*)((char*)s+i*16+0x1634));target_02094b80(irq);}target_02018774(s->slots[slot],0);s->slots[slot]=0;}}