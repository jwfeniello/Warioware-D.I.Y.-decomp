typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void*); typedef void (Receiver::*Action)();
extern "C" Action target_020bfc00;extern "C" void target_0200ea20(void*,int),target_02202800(void*,Action),target_021fa5b0(void*,int),target_02005bb0(void*,int);
extern "C" void ov005_021fb6cc_usa_state_callback(u8 *self){
 if(!self[0x2620])return;
 self[0x2620]=0;self[0x2621]=0;
 *(Action *)(self+0x284dc)=target_020bfc00;
 for(int i=0;i<7;i++)target_0200ea20(self+0x27dc+i*0x170,self[0x2622+i]);
 target_0200ea20(self+0x2f0c,0);
 target_0200ea20(self+0x307c,0);
 if(*(Action *)(self+0x2600)){
 target_02202800(self,target_020bfc00);
 (((Receiver *)self)->*(*(Action *)(self+0x2600)))();
 *(Action *)(self+0x2600)=target_020bfc00;
 }
 target_021fa5b0(self,1);target_02005bb0(self+0x4bb88,15);
}
