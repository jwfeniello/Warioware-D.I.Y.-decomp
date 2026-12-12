/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateBackgroundConnectionState main_02021090_usa_scene_event
#define ProcessFriendsMatch target_0221735c
#define StartPendingConnectionOp target_02023ab0
#define UpdatePendingOperation target_02025334
#define UpdateBackgroundOperation target_02025da4
#define UpdateStateBusyFlag target_020262cc
#define MemClearWrapper target_02020b8c
#define CancelPendingConnectionOp target_02023970
#define QueueStateTransition target_02023130
#define RunQueuedStateTransitions target_02023280
#define IsTransferIdleState target_02022f04
#define GetLastConnectionState target_0202324c
/* NAMES END */
typedef unsigned char u8;struct Receiver {};typedef void (Receiver::*Action)();
extern "C" void target_02215f40(),ProcessFriendsMatch(),StartPendingConnectionOp(void*),UpdatePendingOperation(void*),UpdateBackgroundOperation(void*),UpdateStateBusyFlag(void*),MemClearWrapper(int),CancelPendingConnectionOp(void*),QueueStateTransition(void*,int),RunQueuedStateTransitions(void*);extern "C" int target_022163ac(),IsTransferIdleState(void*),GetLastConnectionState(void*);
extern "C" void UpdateBackgroundConnectionState(u8 *self){
 if(self[0xf66])target_02215f40();
 if(self[0xf68])ProcessFriendsMatch();
 StartPendingConnectionOp(self);
 *(int *)(self+4)=0;
 if(self[0xf67]){switch(target_022163ac()){
 case 1:*(int *)(self+4)=1;break;case 2:*(int *)(self+4)=2;break;case 3:*(int *)(self+4)=3;break;default:*(int *)(self+4)=0;}}
 if(*(int *)(self+0xf84)==3 || *(int *)(self+0xf84)==5)return;
 UpdatePendingOperation(self);UpdateBackgroundOperation(self);
 if(*(Action *)(self+0xf78)) (((Receiver *)self)->*(*(Action *)(self+0xf78)))();
 UpdateStateBusyFlag(self);
 if(self[0xf64]){
 if(IsTransferIdleState(self))MemClearWrapper(0x3c8);
 if(self[0xf8e] && *(int *)(self+0xf84))CancelPendingConnectionOp(self);
 else if(GetLastConnectionState(self))QueueStateTransition(self,0);
 }
 if(!self[0xf8e] || !*(int *)(self+0xf84))RunQueuedStateTransitions(self);
}
