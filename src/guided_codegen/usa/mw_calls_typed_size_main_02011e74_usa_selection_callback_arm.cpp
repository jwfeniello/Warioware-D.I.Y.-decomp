typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
extern "C" u8 target_020c0544[],target_020c0594[];extern "C" void *target_020b6384(void*,void*,void*,int),*target_0201168c(void*,unsigned);extern "C" void target_02011cc8(void*,short);
extern "C" void main_02011e74_usa_selection_callback(u8 *self,void *item){
 if(item)item=target_020b6384(item,target_020c0544,target_020c0594,-1);
 if(self[0xda] && !self[0xdb])return;
 short index=0;
 for(unsigned i=0;i<*(unsigned *)(self+0xcc);++i){
 void *p=target_0201168c(self,i);
 if(p)p=target_020b6384(p,target_020c0544,target_020c0594,-1);
 if(p==item){index=(short)i;break;}
 }
 if(*(short *)(self+0xd6)==index)return;
 target_02011cc8(self,index);
 if(*(short *)(self+0xd6)!=*(short *)(self+0xd8) && *(Callback *)(self+0xe0) && *(Receiver **)(self+0xdc))
 ((*(Receiver **)(self+0xdc))->*(*(Callback *)(self+0xe0)))(self);
}
