/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeTransferChannel ov005_021ff3b8_usa_InitializeTransferChannel_v0
#define GetChannelBuffer target_0201eb90
#define IsChannelIdle target_0201dc28
#define AllocateSceneMemory target_02027ae0
#define FreeSceneMemory target_02027b5c
#define DrainChannelAndReset target_0201db08
#define InitDefaultChannelConfig target_0201d7d0
#define SelectChannelTransferSize target_0201d820
#define StoreWordPairAt4 target_0201d94c
#define AllocChannelBuffers target_0201d954
#define RequestChannelTransitionIfIdle target_0201dba4
/* NAMES END */
typedef unsigned char u8;struct ChannelSettings{int code;u8 enabled,mode,pad[2];int value;u8 reserved[9],active;};extern "C"{extern u8* target_021a2b34;extern u8 target_021a2d5f[];int IsChannelIdle(u8*);ChannelSettings* GetChannelBuffer(u8*);void AllocateSceneMemory(),FreeSceneMemory(),DrainChannelAndReset(u8*),InitDefaultChannelConfig(u8*),SelectChannelTransferSize(u8*),StoreWordPairAt4(u8*,void(*)(),void(*)()),AllocChannelBuffers(u8*),RequestChannelTransitionIfIdle(u8*);}
struct ChannelIdentity{int flags;u8 name[19];};

extern "C" void InitializeTransferChannel(u8* s){unsigned i;if(**(u8**)(s+0x28e7c))return;u8* channel=target_021a2b34;if(!IsChannelIdle(channel))return;DrainChannelAndReset(channel);InitDefaultChannelConfig(channel);int mode=*(int*)(s+0x25e4);if(mode==1||mode==2)GetChannelBuffer(channel)->code=0x401056;else if(!mode)GetChannelBuffer(channel)->code=0x401057;GetChannelBuffer(channel)->enabled=1;GetChannelBuffer(channel)->mode=3;GetChannelBuffer(channel)->value=0;SelectChannelTransferSize(channel);GetChannelBuffer(channel)->active=1;StoreWordPairAt4(channel,AllocateSceneMemory,FreeSceneMemory);AllocChannelBuffers(channel);RequestChannelTransitionIfIdle(channel);u8* dst=((ChannelIdentity*)(channel+0x1758))->name;int valid=0;int nz=0;if(dst)nz=1;if(nz)valid=1;if(valid){for(i=0;i<19;i++)dst[i]=target_021a2d5f[i];}**(u8**)(s+0x28e7c)=1;}
