typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
typedef void (*Fn)(void *); extern "C" u8 target_020c0544[],target_020c0588[],target_021a0a38[]; extern "C" u8 *target_020b6384(void *,void *,void *,int); extern "C" void target_0200aa2c(void *,short),target_0203c5c4(void*,void*),target_0203c970(void*),target_02005ba4(void*,int);
extern "C" void main_0203c0dc_usa_completion_callback(u8 *self,u8 *p){
 if(p)p=target_020b6384(p,target_020c0544,target_020c0588,-1);
 target_0200aa2c(p+0xc8,21);
 Fn fn=*(Fn *)(self+0xb648);
 if(fn){
  fn(self+0xb4e0);
  target_0203c5c4(self,target_021a0a38);
  target_0203c970(self);
 }
 target_02005ba4(self+0x6d8,7);
 Receiver *obj=*(Receiver **)(self+0x58);
 if(obj && (*(Callback *)(self+0xb640))) (obj->*(*(Callback *)(self+0xb640)))(self);
}
