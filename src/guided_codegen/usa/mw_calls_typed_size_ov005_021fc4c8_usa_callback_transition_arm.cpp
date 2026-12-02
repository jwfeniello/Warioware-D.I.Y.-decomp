typedef unsigned char u8; struct Receiver {};
typedef void (Receiver::*Callback)(); extern "C" Callback target_02205430; extern "C" u8 target_021a2d24[]; extern "C" void target_020400f8(void*),target_021fc26c(void*,Callback),target_02201700(void*,Callback),target_0202a404(void*,int,int,int); extern "C" int target_020400c8(void*);
extern "C" void ov005_021fc4c8_usa_callback_transition(u8 *self,int index,Callback cb){
 target_020400f8(self+0x191f4);
 self[0x25b5]=target_020400c8(self+0x191f4);
 if(self[0x25b5]){
  *(int *)(self+0x25d8)=index;
  self[0x264c]|=0x80;
  target_021fc26c(self,target_02205430);
  target_02201700(self,cb);
 }else{
  target_0202a404(target_021a2d24,*(int *)(self+0x22b78),90,0);
  (((Receiver *)self)->*cb)();
 }
}
