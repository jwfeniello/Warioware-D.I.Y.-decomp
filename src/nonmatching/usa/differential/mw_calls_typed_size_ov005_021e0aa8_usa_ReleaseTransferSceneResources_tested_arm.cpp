/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseTransferSceneResources ov005_021e0aa8_usa_ReleaseTransferSceneResources
#define OperatorDelete_02002878 target_02002878
#define FreeHeapLocked target_0200274c
#define NNS_FndDestroyExpHeap target_02087ebc
#define DestroyWorkerSingleton target_02026358
#define ReleaseGlobalTransferObject target_0201d798
/* NAMES END */
typedef unsigned char u8;extern "C"{extern int target_020c0b78;extern u8 *target_021a2b90,*target_021a2bb8,*target_021a2bb0,*target_021a2b9c,target_021a2cd4[],target_021a2b3c[];void OperatorDelete_02002878(u8*),FreeHeapLocked(u8*),NNS_FndDestroyExpHeap(u8*),DestroyWorkerSingleton(),ReleaseGlobalTransferObject();}
struct Flags{unsigned char low:3, busy:1, middle:3, ready:1;};


extern "C" void ReleaseTransferSceneResources(){target_020c0b78=3;if(target_021a2b90){OperatorDelete_02002878(target_021a2b90);target_021a2b90=0;}if(target_021a2bb8){OperatorDelete_02002878(target_021a2bb8);target_021a2bb8=0;}if(target_021a2bb0){NNS_FndDestroyExpHeap(target_021a2b9c);if(target_021a2bb0){FreeHeapLocked(target_021a2bb0);target_021a2bb0=0;}}DestroyWorkerSingleton();ReleaseGlobalTransferObject();u8*flags=target_021a2b3c+5;target_021a2cd4[30]=1;*flags&=~8;*((u8*)target_021a2b3c+5)|=128;}