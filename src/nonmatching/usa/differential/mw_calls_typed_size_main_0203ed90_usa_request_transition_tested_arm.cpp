typedef unsigned char u8;struct Receiver {};typedef void (Receiver::*Callback)(void*);
 extern "C" u8 target_021a2d24[],target_021a5d24[];
 extern "C" Callback target_020bfc00;
 extern "C" void target_0202c010(void*);
 extern "C" int target_0202bef8(void*,void*,int,int,int,int);
 static inline Callback action(u8 *self){return *(Callback *)(self+0x8938);}
struct Table {char pad[0x38];Callback ready,stop;char gap[0x40];Callback request,pad2,cancel;};extern "C" Table target_020c1bf4;
extern "C" void main_0203ed90_usa_request_transition(u8 *self){
 Table *table=&target_020c1bf4; if(*(int *)(self+0x9990)==-1)return;
 if(table->cancel==action(self)){
 target_0202c010(target_021a2d24);
 *(Callback *)(self+0x8938)=table->stop;
 }else if(table->request==action(self) || !action(self)){
 *(Callback *)(self+0x8938)=target_020bfc00;
 if(target_0202bef8(target_021a2d24,target_021a5d24,*(int *)(self+0x9984),*(int *)(self+0x9988),*(int *)(self+0x9990),*(int *)(self+0x99e0))){
 *(Callback *)(self+0x8938)=table->ready;
 if(*(Callback *)(self+0x99c0) && *(Receiver **)(self+0x58)) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0x99c0)))(self);
 }}
}
