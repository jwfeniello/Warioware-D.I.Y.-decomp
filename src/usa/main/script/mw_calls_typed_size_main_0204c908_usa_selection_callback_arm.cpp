/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdChangeScene main_0204c908_usa_selection_callback
#define ReadScriptU8 target_0204c6d4
#define gScriptCommand target_021cc998
#define PrepareSceneForScript target_0204c030
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
struct Command {int operation;char fields[4][8];}; extern "C" Command gScriptCommand;extern "C" void ReadScriptU8(void*,u8*,void*),PrepareSceneForScript(void*,int,int,int,int);
extern "C" int ScriptCmdChangeScene(u8 *self){
 u8 *command=(u8 *)&gScriptCommand;
 u8 a=0,b=0,c=0,d=0;
 ReadScriptU8(self,&a,command+4);
 ReadScriptU8(self,&b,command+12);
 ReadScriptU8(self,&c,command+20);
 ReadScriptU8(self,&d,command+28);
 if(a<33){
 self[0xbc]=a;
 Receiver *obj=*(Receiver **)(self+0x58);
 if(obj){switch(*(int *)command){
 case 34:if(*(Callback *)(self+0x2e8)) (obj->*(*(Callback *)(self+0x2e8)))(self);break;
 case 35:if(*(Callback *)(self+0x2f0)) (obj->*(*(Callback *)(self+0x2f0)))(self);break;
 }}
 PrepareSceneForScript(self,a,b,c,d);
 }return 0;
}
