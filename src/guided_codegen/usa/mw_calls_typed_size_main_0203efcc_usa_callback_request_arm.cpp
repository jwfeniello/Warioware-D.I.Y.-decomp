/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSaveRecordForPreview main_0203efcc_usa_callback_request
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define UpdateSaveLoad target_0202c054
#define LoadSaveRecordFromArchive target_0202bef8
/* NAMES END */
typedef unsigned char u8;struct Receiver {};typedef void (Receiver::*Callback)(void *); extern "C" u8 target_021a5d24[],gSaveManager[],target_020c1bf4[]; extern "C" Callback gNoCallback; extern "C" int UpdateSaveLoad(void*,void*),LoadSaveRecordFromArchive(void*,void*,int,int,int,int);
extern "C" void LoadSaveRecordForPreview(u8 *self){
 u8 *context=target_021a5d24;if(!UpdateSaveLoad(gSaveManager,context))return;
 *(Callback *)(self+0x8938)=gNoCallback;
 if(!LoadSaveRecordFromArchive(gSaveManager,context,*(int *)(self+0x9984),*(int *)(self+0x9988),*(int *)(self+0x9990),*(int *)(self+0x99e0)))return;
 *(Callback *)(self+0x8938)=*(Callback *)(target_020c1bf4+0x78);
 if((*(Callback *)(self+0x99c0)) && *(Receiver **)(self+0x58)) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0x99c0)))(self);
}
