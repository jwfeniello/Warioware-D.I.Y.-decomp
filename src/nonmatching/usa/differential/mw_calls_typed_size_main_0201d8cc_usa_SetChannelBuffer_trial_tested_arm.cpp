typedef unsigned char u8;extern "C" {unsigned target_02094b6c();void target_02094b80(unsigned);int target_0201e4a8(u8*),target_0201e46c(u8*);}
struct InterruptGuard {unsigned prior;InterruptGuard():prior(target_02094b6c()){}~InterruptGuard(){target_02094b80(prior);}};
extern "C" {void target_0201856c(int),target_0201ef74(u8*,int),target_0201bc50(u8*,u8*),target_02018774(u8*,int),target_0201ce00(u8*,u8*,int);}



template<class Out, class T> inline void assignField(Out& destination,const T& value){destination=value;}

extern "C" void main_0201d8cc_usa_SetChannelBuffer_v0(u8* const s,void* ptr,...){InterruptGuard irq;if(*(int*)(s+12))target_0201856c(0x14a4);if(!ptr)ptr=s+0x38;assignField(*(void**)(s+0x1750), ptr);}
