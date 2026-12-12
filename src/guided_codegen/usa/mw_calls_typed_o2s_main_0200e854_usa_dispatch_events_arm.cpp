/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetAndPlaySound main_0200e854_usa_dispatch_events
#define PlaySoundEffect target_02005ba4
#define SeekKeyframeToEnd target_0200d3d8
/* NAMES END */
typedef unsigned char u8; struct Receiver {};typedef void (Receiver::*Callback)(void*);struct Flags {unsigned char reserved:3, first:1,second:1;};extern "C" void SeekKeyframeToEnd(void*),PlaySoundEffect(void*,short);
extern "C" void UpdateWidgetAndPlaySound(u8 *self){
if(!*(void **)(self+0x58)||!*(void **)(self+0x48))return;
if((*(Callback *)(self+0xa4))) for(int i=0;i<*(short *)(self+0x3c);++i) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0xa4)))(self);
if((*(Callback *)(self+0xac)) && ((Flags *)(self+0x40))->first) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0xac)))(self);
if((*(Callback *)(self+0xb4)) && ((Flags *)(self+0x40))->second) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0xb4)))(self);
short event=*(short *)(self+0x3e);if(event!=-1)PlaySoundEffect(self+0xc0,event);
}
