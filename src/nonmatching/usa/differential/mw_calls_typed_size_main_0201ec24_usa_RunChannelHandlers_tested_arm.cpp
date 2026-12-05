typedef unsigned char u8;struct Receiver {};typedef int (Receiver::*Action)();struct Record {int state;Action handler;};
extern "C" Record target_020b76a8[];extern "C" void target_0201d52c(Action*,int,int);extern "C" void target_0201856c(int),target_0201ef1c(void*,int),target_0201eef0(void*,int),target_0201ee1c(void*),target_0201ebe0(void*);extern "C" int target_0201e46c(void*);


extern "C" void main_0201ec24_usa_RunChannelHandlers(u8 *self){
 while(!self[0x23bc]){
 int waiting=0,done=0;
 while(!waiting && *(int *)(self+0x237c)!=11){
 Action fn;Action temp;target_0201d52c(&temp,*(int *)(self+0x2378),*(volatile int *)(self+0x237c));
 fn=temp;if(!fn)target_0201856c(0x1ae2);
 if(fn){self[0x23bc]=1;int result=(((Receiver *)self)->*fn)();
 waiting=(result==1);done=(result==2);
 if(!waiting){if(done)target_0201ef1c(self,11);else target_0201eef0(self,11);target_0201ee1c(self);}
 }if(done)break;}
 if(done || waiting || target_0201e46c(self))break;
 for(unsigned i=0;i<3;i++){
 if(*(int *)(self+0x2378)==target_020b76a8[i].state){(((Receiver *)self)->*((Record*)((char*)target_020b76a8+12*i))->handler)();break;}
 }
 if(!target_0201e46c(self))break;
 }target_0201ebe0(self);
}