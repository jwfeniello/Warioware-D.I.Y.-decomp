typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
extern "C" Callback target_020bfc00; struct Flags {unsigned char visible:1;}; extern "C" void target_021fbe44(void*); extern "C" int target_021fbc44(void*);
extern "C" void ov005_021fba84_usa_completion_callback(u8 *self){
 *(Callback *)(self+0x28d44)=target_020bfc00;
 if(*(Callback *)(self+0x28d38)) (((Receiver *)(self+0x38))->*(*(Callback *)(self+0x28d38)))(*(void **)(self+0x28d40));
 *(int *)(self+0x2558)=0;
 target_021fbe44(self);
 ((Flags *)(self+0x6cf0))->visible=1;
 ((Flags *)(self+0x6dc8))->visible=1;
 if(!target_021fbc44(self)) ((Flags *)(self+0x6c18))->visible=1;
}
