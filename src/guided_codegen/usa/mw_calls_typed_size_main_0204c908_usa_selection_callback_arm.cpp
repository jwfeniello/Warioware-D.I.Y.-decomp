typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
struct Command {int operation;char fields[4][8];}; extern "C" Command target_021cc998;extern "C" void target_0204c6d4(void*,u8*,void*),target_0204c030(void*,int,int,int,int);
extern "C" int main_0204c908_usa_selection_callback(u8 *self){
 u8 *command=(u8 *)&target_021cc998;
 u8 a=0,b=0,c=0,d=0;
 target_0204c6d4(self,&a,command+4);
 target_0204c6d4(self,&b,command+12);
 target_0204c6d4(self,&c,command+20);
 target_0204c6d4(self,&d,command+28);
 if(a<33){
 self[0xbc]=a;
 Receiver *obj=*(Receiver **)(self+0x58);
 if(obj){switch(*(int *)command){
 case 34:if(*(Callback *)(self+0x2e8)) (obj->*(*(Callback *)(self+0x2e8)))(self);break;
 case 35:if(*(Callback *)(self+0x2f0)) (obj->*(*(Callback *)(self+0x2f0)))(self);break;
 }}
 target_0204c030(self,a,b,c,d);
 }return 0;
}
