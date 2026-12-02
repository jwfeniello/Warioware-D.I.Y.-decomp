typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void*); typedef void (Receiver::*Action)();
extern "C" u8 target_01ffe200[],target_020c0544[],target_020c165c[],target_0220c3dc[];extern "C" unsigned target_01ff8024(void*);extern "C" unsigned long long target_020b4174(unsigned,unsigned);extern "C" u8 *target_020b6384(void*,void*,void*,int);extern "C" void target_02005ba4(void*,int),target_020387d4(void*);
extern "C" void ov018_021f9814_usa_state_callback(u8 *self){
 target_02005ba4(self+0xc0,7);
 Receiver *obj=*(Receiver **)(self+8);
 if(obj && *(Callback *)(self+0x34ec)) (obj->*(*(Callback *)(self+0x34ec)))(self);
 if(!self[0x650]){
 self[0x350e]=target_020b4174(target_01ff8024(target_01ffe200),6)>>32;
 self[0x350c]=target_020b4174(target_01ff8024(target_01ffe200),3)>>32;
 }
 u8 *p=*(u8 **)(self+8);
 if(p)p=target_020b6384(p,target_020c0544,target_020c165c,-1);
 if(p){target_020387d4(p);*(Callback *)(p+0x158)=*(Callback *)(target_0220c3dc+0x20);}
}
