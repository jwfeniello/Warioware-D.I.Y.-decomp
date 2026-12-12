/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptWithSound ov005_021fb6cc_usa_state_callback
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartTransferPromptAnimation target_02202800
#define ConfigureTransferSceneLayers target_021fa5b0
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void*); typedef void (Receiver::*Action)();
extern "C" Action gNoCallback;extern "C" void SetControlVisibility(void*,int),StartTransferPromptAnimation(void*,Action),ConfigureTransferSceneLayers(void*,int),PlaySoundEffectAlt(void*,int);
extern "C" void StartTransferPromptWithSound(u8 *self){
 if(!self[0x2620])return;
 self[0x2620]=0;self[0x2621]=0;
 *(Action *)(self+0x284dc)=gNoCallback;
 for(int i=0;i<7;i++)SetControlVisibility(self+0x27dc+i*0x170,self[0x2622+i]);
 SetControlVisibility(self+0x2f0c,0);
 SetControlVisibility(self+0x307c,0);
 if(*(Action *)(self+0x2600)){
 StartTransferPromptAnimation(self,gNoCallback);
 (((Receiver *)self)->*(*(Action *)(self+0x2600)))();
 *(Action *)(self+0x2600)=gNoCallback;
 }
 ConfigureTransferSceneLayers(self,1);PlaySoundEffectAlt(self+0x4bb88,15);
}
