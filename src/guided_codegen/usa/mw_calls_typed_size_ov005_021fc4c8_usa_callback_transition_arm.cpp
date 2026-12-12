/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferPromptAndSave ov005_021fc4c8_usa_callback_transition
#define gSaveManager target_021a2d24
#define SaveRecordAndUpdateControls target_020400f8
#define StartTransferPromptAction target_021fc26c
#define ShowMenuActionNotice target_02201700
#define SetSaveRecordTableEntry target_0202a404
#define GetGlobalByteB08 target_020400c8
/* NAMES END */
typedef unsigned char u8; struct Receiver {};
typedef void (Receiver::*Callback)(); extern "C" Callback target_02205430; extern "C" u8 gSaveManager[]; extern "C" void SaveRecordAndUpdateControls(void*),StartTransferPromptAction(void*,Callback),ShowMenuActionNotice(void*,Callback),SetSaveRecordTableEntry(void*,int,int,int); extern "C" int GetGlobalByteB08(void*);
extern "C" void FinishTransferPromptAndSave(u8 *self,int index,Callback cb){
 SaveRecordAndUpdateControls(self+0x191f4);
 self[0x25b5]=GetGlobalByteB08(self+0x191f4);
 if(self[0x25b5]){
  *(int *)(self+0x25d8)=index;
  self[0x264c]|=0x80;
  StartTransferPromptAction(self,target_02205430);
  ShowMenuActionNotice(self,cb);
 }else{
  SetSaveRecordTableEntry(gSaveManager,*(int *)(self+0x22b78),90,0);
  (((Receiver *)self)->*cb)();
 }
}
