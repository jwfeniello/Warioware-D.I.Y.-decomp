/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetFadeMotion main_02011fec_usa_finish_event
#define LinearInterpolate target_0200c4b8
#define ClampInt_0201217c target_0201217c
#define AdvanceComponentTimeIfActive target_0200df2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;struct Receiver {};typedef void (Receiver::*Callback)(void*);
extern "C" u8 target_020c94f4[];extern "C" int LinearInterpolate(int,int,int,int,int);extern "C" void AdvanceComponentTimeIfActive(void*),ClampInt_0201217c(int*,int,int),SetControlVisibility(void*,int);
extern "C" void UpdateWidgetFadeMotion(u8 *self){
 AdvanceComponentTimeIfActive(self);
 if(!*(int *)(self+0xcc))return;
 int level=0;
 switch(*(int *)(self+0xcc)){
 case 1:level=LinearInterpolate(*(int *)(self+0xc),0,*(int *)(self+0xd0)<<12,self[0xd8]?-16:16,0);break;
 case 2:level=LinearInterpolate(*(int *)(self+0xc),0,*(int *)(self+0xd0)<<12,0,self[0xd8]?-16:16);break;
 }
 if(self[0xd8])ClampInt_0201217c(&level,-16,0);else ClampInt_0201217c(&level,0,16);
 switch(*(int *)(self+0xc8)&0x30){
 case 16:*(int *)(target_020c94f4+0xc)=level;break;
 case 32:*(int *)(target_020c94f4+0x134)=level;break;
 case 48:*(int *)(target_020c94f4+0xc)=level;*(int *)(target_020c94f4+0x134)=level;break;
 }
 if(*(int *)(self+0xc)<((*(int *)(self+0xd0)+*(int *)(self+0xd4))<<12))return;
 if(*(int *)(self+0xcc)==1){SetControlVisibility(self,0);}*(int *)(self+0xcc)=0;
 Receiver *receiver=*(Receiver **)(self+0x58);if(receiver && *(Callback *)(self+0xb4)) (receiver->*(*(Callback *)(self+0xb4)))(self);
}
