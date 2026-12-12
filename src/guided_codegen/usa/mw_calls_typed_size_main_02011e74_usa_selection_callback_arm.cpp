/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectNodeEntryByCast main_02011e74_usa_selection_callback
#define DynamicCast target_020b6384
#define GetEntryAt target_0201168c
#define SelectNodeEntry target_02011cc8
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
extern "C" u8 target_020c0544[],target_020c0594[];extern "C" void *DynamicCast(void*,void*,void*,int),*GetEntryAt(void*,unsigned);extern "C" void SelectNodeEntry(void*,short);
extern "C" void SelectNodeEntryByCast(u8 *self,void *item){
 if(item)item=DynamicCast(item,target_020c0544,target_020c0594,-1);
 if(self[0xda] && !self[0xdb])return;
 short index=0;
 for(unsigned i=0;i<*(unsigned *)(self+0xcc);++i){
 void *p=GetEntryAt(self,i);
 if(p)p=DynamicCast(p,target_020c0544,target_020c0594,-1);
 if(p==item){index=(short)i;break;}
 }
 if(*(short *)(self+0xd6)==index)return;
 SelectNodeEntry(self,index);
 if(*(short *)(self+0xd6)!=*(short *)(self+0xd8) && *(Callback *)(self+0xe0) && *(Receiver **)(self+0xdc))
 ((*(Receiver **)(self+0xdc))->*(*(Callback *)(self+0xe0)))(self);
}
