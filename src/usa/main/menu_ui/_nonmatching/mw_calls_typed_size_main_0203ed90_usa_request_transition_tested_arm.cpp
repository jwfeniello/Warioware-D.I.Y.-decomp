/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestShelfLoad main_0203ed90_usa_request_transition
#define gSaveManager target_021a2d24
#define StartCreationLoadFrom target_0202bef8
#define gSaveWorkBuffer target_021a5d24
#define gNoCallback target_020bfc00
#define CancelPendingSaveOperation target_0202c010
#define gShelfHandlers target_020c1bf4
/* NAMES END */
typedef unsigned char u8;struct Receiver {};typedef void (Receiver::*Callback)(void*);
 extern "C" u8 gSaveManager[],gSaveWorkBuffer[];
 extern "C" Callback gNoCallback;
 extern "C" void CancelPendingSaveOperation(void*);
 extern "C" int StartCreationLoadFrom(void*,void*,int,int,int,int);
/* The step of the shelf's button list (Shelf.buttonList.step), which runs
 * the loading. */
 static inline Callback action(u8 *self){return *(Callback *)(self+0x8938);}
struct Table {char pad[0x38];Callback ready,stop;char gap[0x40];Callback request,pad2,cancel;};extern "C" Table gShelfHandlers;
/* Starts loading the creation in the shelf's selected slot
 * (StartCreationLoadFrom) and then waits for it with the LOAD_WAIT step,
 * after telling the scene (onLoadStart). While another load is running it
 * cancels that one first and the step tries again later. Nothing without a
 * selection. */
extern "C" void RequestShelfLoad(u8 *self){
 Table *table=&gShelfHandlers; if(*(int *)(self+0x9990)==-1)return;
 if(table->cancel==action(self)){
 CancelPendingSaveOperation(gSaveManager);
 *(Callback *)(self+0x8938)=table->stop;
 }else if(table->request==action(self) || !action(self)){
 *(Callback *)(self+0x8938)=gNoCallback;
 if(StartCreationLoadFrom(gSaveManager,gSaveWorkBuffer,*(int *)(self+0x9984),*(int *)(self+0x9988),*(int *)(self+0x9990),*(int *)(self+0x99e0))){
 *(Callback *)(self+0x8938)=table->ready;
 if(*(Callback *)(self+0x99c0) && *(Receiver **)(self+0x58)) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0x99c0)))(self);
 }}
}
