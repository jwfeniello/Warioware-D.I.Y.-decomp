/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortAndRefreshTransferRecordColumn ov005_021f5310_usa_SetTransferRecordOrder_v0
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferRecordColumnPtr target_021f096c
#define GetTransferColumn0AC8 target_021f0ac8
#define SortTransferRecordsByKey target_021f543c
#define RefreshTransferRecordList target_021f43c0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;typedef unsigned char u8;
struct List{int state;u8 pad4[0x24];int selected;int order;u8 pad30[8];int count;u8 slots[100];};
struct Store{u8 pad[0xf64];List list;};
extern "C"{extern Store*target_021a2b90;void SetSpriteAnimationIndex(void*,short);}
extern "C"{void*GetTransferRecordColumnPtr(u8*,int),*GetTransferColumn0AC8(u8*,int);void SortTransferRecordsByKey(u8*,void*),RefreshTransferRecordList(u8*,int);}

extern "C" void SortAndRefreshTransferRecordColumn(u8*s,int order){
  Store*g=target_021a2b90;List*p=&g->list;
  p->selected=p->order=order;
  int selected=target_021a2b90->list.selected;
  short anim=selected+84;
  if(target_021a2b90->list.state==1&&selected==2)anim=87;
  {void* argument0=s+0x12984;SetSpriteAnimationIndex(argument0,anim);}
  if(*(volatile int*)&target_021a2b90->list.state==2)order=1;
  switch(order){
  case 0:for(u8 i=0;i<target_021a2b90->list.count;++i)target_021a2b90->list.slots[i]=target_021a2b90->list.count-1-i;break;
  case 1:for(u8 i=0;i<100;++i)target_021a2b90->list.slots[i]=i;break;
  case 2:SortTransferRecordsByKey(s,target_021a2b90->list.state==0?GetTransferRecordColumnPtr(s,0):GetTransferColumn0AC8(s,0));break;
  }
  RefreshTransferRecordList(s,-1);
  s[0x25dc]=1;
}
