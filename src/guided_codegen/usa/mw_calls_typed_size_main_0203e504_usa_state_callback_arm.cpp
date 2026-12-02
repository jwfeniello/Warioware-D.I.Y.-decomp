typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void*); typedef void (Receiver::*Action)();
extern "C" u8 target_020c975c[];extern "C" void target_0203e654(int*,int,int),target_02005ba4(void*,short),target_0200f144(void*,void*,int,int),target_0200f084(void*,short,short,int,int);
extern "C" void main_0203e504_usa_state_callback(u8 *self,u8 *item){
 if((target_020c975c[0x78]?*(int *)target_020c975c:0)&0x831)return;
 int index=item[0xbc];int count=*(int *)(self+0x9998);
 if(index>=count)return;
 target_0203e654(&index,0,count-1);
 int old=*(int *)(self+0x998c);
 if(index==old)return;
 int direction=(index>=old);
 *(int *)(self+0x998c)=index;
 short event=*(short *)(*(u8 **)(item+4)+0x14);
 if(event!=-1)target_02005ba4(self+0xc0,(short)(event+direction));
 target_0200f144(self+0x90e4,item,8,4);
 target_0200f084(self+0x8804,(short)(-*(int *)(self+0x998c)*216),-2,8,4);
 *(int *)(self+0x99ac)=0;
 if(*(Callback *)(self+0x99c8) && *(Receiver **)(self+0x58)) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0x99c8)))(self);
}
