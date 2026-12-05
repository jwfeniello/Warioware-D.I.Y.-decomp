typedef unsigned char u8; struct Receiver {}; struct Pair {int x,y;}; extern "C" Pair target_020bfc00;
extern "C" void target_02040d04(void *,void *);
typedef void (Receiver::*Callback)(void *);
extern "C" void main_02040c88_usa_callback_event(u8 *self, u8 *other){target_02040d04(self,other); if(other){{int x=target_020bfc00.x,y=target_020bfc00.y; *(int *)(other+0x5c)=x; *(int *)((other+0x5c)+4)=y;}{int x=target_020bfc00.x,y=target_020bfc00.y; *(int *)(other+0xb4)=x; *(int *)((other+0xb4)+4)=y;}}Receiver *obj=*(Receiver **)(self+0x2b0); if((*(Callback *)(self+0x2b4)) && obj){(obj->*(*(Callback *)(self+0x2b4)))(self);}}
