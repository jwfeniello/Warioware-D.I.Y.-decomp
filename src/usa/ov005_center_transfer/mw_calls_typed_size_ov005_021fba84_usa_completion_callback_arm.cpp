/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeTransferPanelIfActive ov005_021fba84_usa_completion_callback
#define gNoCallback target_020bfc00
#define ChangeTransferPanel target_021fbe44
#define IsTransferStateActive target_021fbc44
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
extern "C" Callback gNoCallback; struct Flags {unsigned char visible:1;}; extern "C" void ChangeTransferPanel(void*); extern "C" int IsTransferStateActive(void*);
extern "C" void ChangeTransferPanelIfActive(u8 *self){
 *(Callback *)(self+0x28d44)=gNoCallback;
 if(*(Callback *)(self+0x28d38)) (((Receiver *)(self+0x38))->*(*(Callback *)(self+0x28d38)))(*(void **)(self+0x28d40));
 *(int *)(self+0x2558)=0;
 ChangeTransferPanel(self);
 ((Flags *)(self+0x6cf0))->visible=1;
 ((Flags *)(self+0x6dc8))->visible=1;
 if(!IsTransferStateActive(self)) ((Flags *)(self+0x6c18))->visible=1;
}
