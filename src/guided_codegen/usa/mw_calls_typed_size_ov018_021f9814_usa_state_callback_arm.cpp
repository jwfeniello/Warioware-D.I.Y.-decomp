/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmGeneratorOptionsAndRandomize ov018_021f9814_usa_state_callback
#define NextMicrogameRandomValue target_01ff8024
#define RuntimeU32Div target_020b4174
#define DynamicCast target_020b6384
#define PlaySoundEffect target_02005ba4
#define HideTransferPromptControls target_020387d4
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void*); typedef void (Receiver::*Action)();
extern "C" u8 target_01ffe200[],target_020c0544[],target_020c165c[],target_0220c3dc[];extern "C" unsigned NextMicrogameRandomValue(void*);extern "C" unsigned long long RuntimeU32Div(unsigned,unsigned);extern "C" u8 *DynamicCast(void*,void*,void*,int);extern "C" void PlaySoundEffect(void*,int),HideTransferPromptControls(void*);
extern "C" void ConfirmGeneratorOptionsAndRandomize(u8 *self){
 PlaySoundEffect(self+0xc0,7);
 Receiver *obj=*(Receiver **)(self+8);
 if(obj && *(Callback *)(self+0x34ec)) (obj->*(*(Callback *)(self+0x34ec)))(self);
 if(!self[0x650]){
 self[0x350e]=RuntimeU32Div(NextMicrogameRandomValue(target_01ffe200),6)>>32;
 self[0x350c]=RuntimeU32Div(NextMicrogameRandomValue(target_01ffe200),3)>>32;
 }
 u8 *p=*(u8 **)(self+8);
 if(p)p=DynamicCast(p,target_020c0544,target_020c165c,-1);
 if(p){HideTransferPromptControls(p);*(Callback *)(p+0x158)=*(Callback *)(target_0220c3dc+0x20);}
}
