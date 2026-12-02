typedef unsigned char u8;struct Receiver {};typedef void (Receiver::*Action)();
extern "C" void target_02215f40(),target_0221735c(),target_02023ab0(void*),target_02025334(void*),target_02025da4(void*),target_020262cc(void*),target_02020b8c(int),target_02023970(void*),target_02023130(void*,int),target_02023280(void*);extern "C" int target_022163ac(),target_02022f04(void*),target_0202324c(void*);
extern "C" void main_02021090_usa_scene_event(u8 *self){
 if(self[0xf66])target_02215f40();
 if(self[0xf68])target_0221735c();
 target_02023ab0(self);
 *(int *)(self+4)=0;
 if(self[0xf67]){switch(target_022163ac()){
 case 1:*(int *)(self+4)=1;break;case 2:*(int *)(self+4)=2;break;case 3:*(int *)(self+4)=3;break;default:*(int *)(self+4)=0;}}
 if(*(int *)(self+0xf84)==3 || *(int *)(self+0xf84)==5)return;
 target_02025334(self);target_02025da4(self);
 if(*(Action *)(self+0xf78)) (((Receiver *)self)->*(*(Action *)(self+0xf78)))();
 target_020262cc(self);
 if(self[0xf64]){
 if(target_02022f04(self))target_02020b8c(0x3c8);
 if(self[0xf8e] && *(int *)(self+0xf84))target_02023970(self);
 else if(target_0202324c(self))target_02023130(self,0);
 }
 if(!self[0xf8e] || !*(int *)(self+0xf84))target_02023280(self);
}
