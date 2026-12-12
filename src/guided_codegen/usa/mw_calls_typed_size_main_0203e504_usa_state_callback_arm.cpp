/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyboardDragSprite main_0203e504_usa_state_callback
#define gKeyInput target_020c975c
#define ClampInt_0203e654 target_0203e654
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void*); typedef void (Receiver::*Action)();
extern "C" u8 gKeyInput[];extern "C" void ClampInt_0203e654(int*,int,int),PlaySoundEffect(void*,short),MoveSpriteToObjectPos(void*,void*,int,int),MoveWidgetToAbsolutePositionAlt(void*,short,short,int,int);
extern "C" void UpdateKeyboardDragSprite(u8 *self,u8 *item){
 if((gKeyInput[0x78]?*(int *)gKeyInput:0)&0x831)return;
 int index=item[0xbc];int count=*(int *)(self+0x9998);
 if(index>=count)return;
 ClampInt_0203e654(&index,0,count-1);
 int old=*(int *)(self+0x998c);
 if(index==old)return;
 int direction=(index>=old);
 *(int *)(self+0x998c)=index;
 short event=*(short *)(*(u8 **)(item+4)+0x14);
 if(event!=-1)PlaySoundEffect(self+0xc0,(short)(event+direction));
 MoveSpriteToObjectPos(self+0x90e4,item,8,4);
 MoveWidgetToAbsolutePositionAlt(self+0x8804,(short)(-*(int *)(self+0x998c)*216),-2,8,4);
 *(int *)(self+0x99ac)=0;
 if(*(Callback *)(self+0x99c8) && *(Receiver **)(self+0x58)) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0x99c8)))(self);
}
