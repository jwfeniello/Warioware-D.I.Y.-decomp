/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSaveRecordIfEnabled main_0202878c_usa_ast
#define CallIfEnabled target_020075e0_a2
#define MemClear target_020b68d0_a2
#define ConstructStreamBase target_02027398_a2
#define NextMicrogameRandomValue target_01ff8024_a1
#define IsLidOrWorkerIdle target_02007558_a1
#define RetryCardOperation target_020076b4_a1
#define InitPaletteBuffers target_02007de0_a1
#define FreeDynamicBufferArray7 target_02007e24_a1
#define ResetBackgroundLayers target_02009b20_a1
#define DestroyControlArray8 target_02009b64_a1
#define GetLastConnectionState target_0202324c_a1
#define GetNetworkStatusFlags target_020249b4_a1
#define SendPacketAndRecordResult target_02024a88_a3
#define AreEntriesEquivalent target_02024aec_a3
#define IsWorkerEntryFlagSet target_02024ba8_a2
#define SetUniqueEntry target_02024db4_a3
#define StartNetworkRequestIfReadyC target_020258d0_a5
#define StartNetworkTransfer target_02025bb8_a4
#define InitLidCallbacks target_02026910_a1
#define UpdateLidState target_020269c0_a1
#define EnterLidSleep target_02026ae0_a1
#define HandleLidStateChange target_02026b84_a1
#define HandleOpenLid target_02026c6c_a1
#define WakeSubScreenFromLidClose target_02026d78_a1
#define LoadSceneOverlays target_02027794_a2
#define ShutdownGameSystems target_02027ed0_a1
#define IsUnlockRowComplete target_02029620_a3
#define GetSaveGroupEntry target_0202a448_a3
#define GetMenuSlotStatePrimary target_0202a4d8_a3
#define GetMenuSlotStateSecondary target_0202a4fc_a3
#define AddCollectedItem target_0202a6d0_a3
#define OS_SleepThread target_02093424_a1
#define DisableIrq target_02094b6c_a0
#define SetIrqDisableBit target_02094b80_a1
#define FS_LoadOverlay target_020997cc_a2
#define FS_UnloadOverlay target_02099820_a2
#define FsSyncCall_ba88 target_0209bb10_a2
#define PM_GetBackLight target_0209bc84_a2
#define PM_SetLCDPower target_0209c234_a1
#define WaitRtcCommand_c5c0 target_0209c634_a1
#define ConstructMenuListScene_021dee3c target_021dee3c
#define ConstructSoundEditorScene_021e039c target_021e039c
#define IsModeNot3 target_021e09b8
#define IsModeNot2 target_021e09d4
#define CreateTransferScene target_021e09f0
#define UnloadTransferOverlay target_021e0b80
#define ConstructMicrogameSceneDerived target_021e80a8
#define ConstructSongArrangementScene target_021ec4d4
#define ConstructGraphicsEditorScene_021f669c target_021f669c
#define GetCurrentDayNumber target_0202d37c_a0
#define GetTransferContext_020263a8 target_020263a8_a0
#define ResetSceneRuntimeTimers target_020280f4_a0
#define ResetSceneRuntimeGlobals target_02028168_a0
#define ResetSceneRuntimeCounters target_020281ec_a0
#define ResetSceneRuntimeState target_02028250_a0
#define ResetSceneRuntimeStateFlags target_0202828c_a0
#define GetLatestDate target_0202d3c4_a0
#define _s32_div_f target_020b3f68_a2
#define RuntimeU32Div target_020b4174_a2
#define AttachChildToVector_0200189c target_0200189c_a1
#define CreateSceneResourceChild target_020021d4_a3
#define ConstructSceneObject target_020284c0_a1
#define ConstructScriptScene target_0204d474_a1
#define SeedMicrogameRandomState target_01ff813c_a2
#define ConstructResourceHandle target_0200138c_a1
#define Alloc target_02002840_a1
#define ProcessDmaQueue target_020029a0_a1
#define ApplyDisplaySettings target_02003e9c_a0
#define RunPendingDmaFill target_02004d94_a1
#define RunSceneLoopStep target_02004e3c_a1
#define UpdateTouchSamples target_02005070_a1
#define UpdateSoundVolumeFade target_02005ec8_a1
#define ForwardLidCall_02006238 target_02006238_a2
#define InitCartridgeDevice target_02006cb0_a1
#define FreeSceneResourceSlots target_02007e4c_a1
#define UpdateSubScreenBgBuffers target_02009c10_a1
#define ApplyOamAndFlushImageUploads target_0200ad84_a1
#define FlushSpriteImageUploads target_0200aeac_a1
#define InitializeRecordPairs target_0200afa8_a1
#define CallUpdateChannelState target_0201dc48_a0
#define MemClearWrapper target_02020b8c_a0
#define FinishBackgroundOperation target_02020c98_a1
#define FinishPendingOperation target_02020ce8_a1
#define FinishPendingOperationChecked target_02020d3c_a1
#define MarkOperationStarted target_02020d9c_a1
#define UpdateBackgroundConnectionState target_02021090_a1
#define SetConnectionState target_020239dc_a3
#define ResetWorkerEntry target_02024eac_a2
#define SetPendingFlagFC6 target_02025320_a1
#define BeginPendingOperation target_02025620_a1
#define ClearPendingOperationFlag_02025678 target_02025678_a1
#define SetOperationBusyFlag target_020256ac_a1
#define ClearPendingOperationFlag target_020256e0_a1
#define ClearTransferState target_0202570c
#define SetWorkerBusyFlagChecked target_020257b8
#define Transfer_Call02020fe4_020263c8 target_020263c8_a1
#define InitGameSystems target_02027f3c_a2
#define ResetSceneRuntimeGlobalsA target_02028114_a0
#define ResetSceneRuntimeGlobalsB target_02028198_a0
#define ResetSceneRuntimeStateA target_0202820c_a0
#define ResetSceneRuntimeStateB target_020282ac_a0
#define ResetSceneRuntimeFieldsA target_020282f0_a0
#define ResetSceneRuntimeFieldsB target_02028350_a0
#define SwapHalfwords_02028b58 target_02028b58_a2
#define CountOccupiedEntries target_02029f0c_a2
#define CountActiveRowEntries target_02029f40_a3
#define CallFreeSaveDataBuffer target_0202b1a4_a0
#define DisableDisplayCaptureMode target_0208fd44_a0
#define GX_DispOn target_0208fd80_a0
#define OS_WaitVBlankIntr target_02094be8_a0
#define OS_GetMacAddress target_02094c8c_a1
#define MI_StopDma target_0209528c_a1
#define MemFill32 target_02095568_a3
#define MemFill32_0209561c target_0209561c_a3
#define MemCopyAsm target_020956d8_a3
#define MemCopyBytes target_020a8c44_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_NextMicrogameRandomValue_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 * field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_SeedMicrogameRandomState_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_ConstructResourceHandle_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u8 field_14;
    u8 field_15;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_RetryCardOperation_arg0 {
    u8 padding_0[4300];
    u32 field_10cc;
};
struct Data_func_02027d34_arg0_field0 {
    u8 padding_0[32];
    u32 field_20;
    u8 padding_24[8];
    u32 field_2c;
};
struct Data_func_02027d34_arg0 {
    struct Data_func_02027d34_arg0_field0 * field_0;
    u32 field_4;
    u32 field_8;
    u8 padding_c[4];
    u32 field_10;
    u8 padding_14[9];
    u8 field_1d;
    u8 field_1e;
};
struct Data_ShutdownGameSystems_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_AttachChildToVector_0200189c_arg0 {
    u8 padding_0[4];
    u32 * field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_CreateSceneResourceChild_arg0_field24_field0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_CreateSceneResourceChild_arg0_field24 {
    struct Data_CreateSceneResourceChild_arg0_field24_field0 * field_0;
    u8 padding_4[16];
    u32 field_14;
};
struct Data_CreateSceneResourceChild_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u8 field_14;
    u8 field_15;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    struct Data_CreateSceneResourceChild_arg0_field24 * field_24;
    u32 ** field_28;
    u8 padding_2c[64];
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u8 padding_7c[32];
    u32 field_9c;
    u8 field_a0;
    u8 field_a1;
    u8 field_a2;
    u8 field_a3;
    u8 field_a4;
    u8 field_a5;
};
struct Data_ProcessDmaQueue_arg0 {
    u8 padding_0[3072];
    u32 field_c00;
};
struct Data_RunPendingDmaFill_arg0 {
    u8 padding_0[600];
    u8 field_258;
    u8 field_259;
    u8 padding_25a[2];
    u32 field_25c;
    u32 field_260;
    u32 field_264;
};
struct Data_RunSceneLoopStep_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u8 padding_10[96];
    u32 field_70;
    u32 field_74;
};
struct Data_UpdateTouchSamples_arg0 {
    s32 field_0;
    u32 field_4;
    u8 padding_8[2048];
    u16 field_808;
    u16 field_80a;
    u16 field_80c;
    u16 field_80e;
    u8 field_810;
    u8 field_811;
    u8 field_812;
    u8 padding_813[1];
    u32 field_814;
    u32 field_818;
    u32 field_81c;
    s32 field_820;
    u32 field_824;
    u32 field_828;
};
struct Data_UpdateSoundVolumeFade_arg0 {
    u8 padding_0[872659];
    u8 field_d50d3;
    s32 field_d50d4;
    s32 field_d50d8;
    u8 padding_d50dc[4];
    u32 field_d50e0;
};
struct Data_InitCartridgeDevice_arg0 {
    u8 padding_0[4300];
    u32 field_10cc;
    u8 field_10d0;
    u8 padding_10d1[3];
    u32 field_10d4;
    u32 field_10d8;
    u32 field_10dc;
    u32 field_10e0;
};
struct Data_IsLidOrWorkerIdle_arg0 {
    u8 padding_0[4304];
    u8 field_10d0;
};
struct Data_CallIfEnabled_arg0 {
    u8 padding_0[4304];
    u8 field_10d0;
};
struct Data_CallIfEnabled_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_UpdateSubScreenBgBuffers_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u8 padding_a[6];
    u8 field_10;
    u8 padding_11[7];
    u32 field_18;
    u16 field_1c;
    u8 padding_1e[6];
    u8 field_24;
    u8 padding_25[7];
    u32 field_2c;
    u16 field_30;
    u8 padding_32[6];
    u8 field_38;
    u8 padding_39[7];
    u32 field_40;
    u16 field_44;
    u8 padding_46[6];
    u8 field_4c;
    u8 padding_4d[7];
    u32 field_54;
    u16 field_58;
    u8 padding_5a[6];
    u8 field_60;
    u8 padding_61[7];
    u32 field_68;
    u16 field_6c;
    u8 padding_6e[6];
    u8 field_74;
    u8 padding_75[7];
    u32 field_7c;
    u16 field_80;
    u8 padding_82[6];
    u8 field_88;
    u8 padding_89[7];
    u32 field_90;
    u16 field_94;
    u8 padding_96[6];
    u8 field_9c;
};
struct Data_ApplyOamAndFlushImageUploads_arg0 {
    u8 padding_0[7136];
    u32 field_1be0;
};
struct Data_FlushSpriteImageUploads_arg0 {
    u8 padding_0[7136];
    u32 field_1be0;
};
struct Data_FinishBackgroundOperation_arg0 {
    u8 padding_0[1];
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 field_4;
};
struct Data_FinishPendingOperation_arg0 {
    u8 padding_0[1];
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 field_4;
};
struct Data_FinishPendingOperationChecked_arg0 {
    u8 padding_0[1];
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 field_4;
};
struct Data_MarkOperationStarted_arg0 {
    u8 padding_0[1];
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 field_4;
};
struct Data_UpdateBackgroundConnectionState_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[96];
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u8 padding_74[4];
    u32 field_78;
    u8 padding_7c[3744];
    u32 field_f1c;
    u32 field_f20;
    u8 padding_f24[56];
    u32 field_f5c;
    u8 field_f60;
    u8 field_f61;
    u8 field_f62;
    u8 field_f63;
    u8 field_f64;
    u8 field_f65;
    u8 field_f66;
    u8 field_f67;
    u8 field_f68;
    u8 field_f69;
    u8 padding_f6a[1];
    u8 field_f6b;
    u8 padding_f6c[8];
    u32 field_f74;
    u32 field_f78;
    s32 field_f7c;
    u8 padding_f80[4];
    u32 field_f84;
    u32 field_f88;
    u8 field_f8c;
    u8 field_f8d;
    u8 field_f8e;
    u8 field_f8f;
    u32 field_f90;
    u32 field_f94;
    u32 field_f98;
    u8 padding_f9c[32];
    u8 field_fbc;
    u8 padding_fbd[4];
    u8 field_fc1;
    u8 field_fc2;
    u8 field_fc3;
    u8 field_fc4;
    u8 field_fc5;
    u8 field_fc6;
    u8 field_fc7;
    u8 padding_fc8[21];
    u8 field_fdd;
    u8 field_fde;
    u8 padding_fdf[1];
    u32 field_fe0;
    u32 field_fe4;
    u8 field_fe8;
    u8 field_fe9;
    u8 field_fea;
    u8 field_feb;
    u8 field_fec;
    u8 field_fed;
    u8 field_fee;
    u8 padding_fef[1];
    u32 field_ff0;
    u8 field_ff4;
    u8 padding_ff5[3];
    u32 field_ff8;
    u8 padding_ffc[12];
    u32 field_1008;
    u32 field_100c;
    u32 field_1010;
    u32 field_1014;
    u32 field_1018;
    u32 field_101c;
    u32 field_1020;
    u8 padding_1024[12];
    u32 field_1030;
    u8 field_1034;
    u8 padding_1035[3];
    u32 field_1038;
    u32 field_103c;
};
struct Data_GetLastConnectionState_arg0 {
    u8 padding_0[3868];
    u32 field_f1c;
};
struct Data_func_02025334_arg0 {
    u8 padding_0[104];
    u32 field_68;
    u32 field_6c;
    u8 padding_70[3756];
    u32 field_f1c;
    u32 field_f20;
    u8 padding_f24[60];
    u8 field_f60;
    u8 padding_f61[10];
    u8 field_f6b;
    u8 padding_f6c[24];
    u32 field_f84;
    u8 padding_f88[57];
    u8 field_fc1;
    u8 field_fc2;
    u8 field_fc3;
    u8 field_fc4;
    u8 field_fc5;
    u8 field_fc6;
    u8 field_fc7;
    u8 padding_fc8[21];
    u8 field_fdd;
    u8 field_fde;
    u8 padding_fdf[1];
    u32 field_fe0;
    u32 field_fe4;
    u8 field_fe8;
    u8 field_fe9;
};
struct Data_func_02025da4_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[4];
    u32 field_78;
    u8 padding_7c[3748];
    u32 field_f20;
    u8 padding_f24[60];
    u8 field_f60;
    u8 padding_f61[8];
    u8 field_f69;
    u8 padding_f6a[10];
    u32 field_f74;
    u8 padding_f78[12];
    u32 field_f84;
    u32 field_f88;
    u8 padding_f8c[94];
    u8 field_fea;
    u8 field_feb;
    u8 field_fec;
    u8 field_fed;
    u8 field_fee;
    u8 padding_fef[1];
    u32 field_ff0;
    u8 field_ff4;
    u8 padding_ff5[3];
    u32 field_ff8;
    u8 padding_ffc[12];
    u32 field_1008;
    u32 field_100c;
    u32 field_1010;
    u32 field_1014;
    u32 field_1018;
    u32 field_101c;
    u32 field_1020;
    u8 padding_1024[12];
    u32 field_1030;
    u8 field_1034;
    u8 padding_1035[3];
    u32 field_1038;
    u32 field_103c;
};
struct Data_func_02026130_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[96];
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u8 padding_74[4];
    u32 field_78;
    u8 padding_7c[3744];
    u32 field_f1c;
    u32 field_f20;
    u8 padding_f24[60];
    u8 field_f60;
    u8 padding_f61[2];
    u8 field_f63;
    u8 field_f64;
    u8 field_f65;
    u8 field_f66;
    u8 field_f67;
    u8 field_f68;
    u8 field_f69;
    u8 padding_f6a[1];
    u8 field_f6b;
    u8 padding_f6c[12];
    u32 field_f78;
    s32 field_f7c;
    u8 padding_f80[4];
    u32 field_f84;
    u32 field_f88;
    u8 field_f8c;
    u8 field_f8d;
    u8 field_f8e;
    u8 field_f8f;
    u32 field_f90;
    u32 field_f94;
    u32 field_f98;
    u8 padding_f9c[32];
    u8 field_fbc;
    u8 padding_fbd[4];
    u8 field_fc1;
    u8 padding_fc2[1];
    u8 field_fc3;
    u8 field_fc4;
    u8 field_fc5;
    u8 field_fc6;
    u8 field_fc7;
    u8 padding_fc8[21];
    u8 field_fdd;
    u8 field_fde;
    u8 padding_fdf[1];
    u32 field_fe0;
    u32 field_fe4;
    u8 field_fe8;
    u8 field_fe9;
    u8 field_fea;
    u8 padding_feb[1];
    u8 field_fec;
    u8 padding_fed[1];
    u8 field_fee;
    u8 padding_fef[1];
    u32 field_ff0;
    u8 field_ff4;
    u8 padding_ff5[19];
    u32 field_1008;
    u32 field_100c;
    u32 field_1010;
    u32 field_1014;
    u32 field_1018;
    u32 field_101c;
    u32 field_1020;
    u8 padding_1024[12];
    u32 field_1030;
    u8 field_1034;
    u8 padding_1035[3];
    u32 field_1038;
    u32 field_103c;
    u8 padding_1040[8400];
    u8 field_3110;
    u8 field_3111;
    u8 field_3112;
};
struct Data_SendPacketAndRecordResult_arg0 {
    u8 field_0;
    u8 padding_1[12735];
    u32 field_31c0;
};
struct Data_func_02024bf8_arg0 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[116];
    u32 field_78;
    u32 field_7c;
    u8 padding_80[12];
    s32 field_8c;
    u32 field_90;
};
struct Data_func_02024d68_arg0 {
    u8 field_0;
    u8 padding_1[1];
    u8 field_2;
    u8 field_3;
    u8 padding_4[116];
    u32 field_78;
    u32 field_7c;
    u8 padding_80[12];
    u32 field_8c;
    u32 field_90;
    u8 padding_94[12588];
    u32 field_31c0;
};
struct Data_SetUniqueEntry_arg0 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[116];
    u32 field_78;
    u32 field_7c;
    u8 padding_80[12];
    u32 field_8c;
    u32 field_90;
};
struct Data_ResetWorkerEntry_arg0 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[120];
    u32 field_7c;
    u8 padding_80[12];
    u32 field_8c;
};
struct Data_func_02024efc_arg0 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[120];
    u32 field_7c;
    u32 * field_80;
    u8 padding_84[8];
    u32 field_8c;
};
struct Data_StartNetworkRequestIfReadyC_arg0 {
    u8 padding_0[3956];
    u32 field_f74;
    u8 padding_f78[116];
    u8 field_fec;
    u8 padding_fed[3];
    u32 field_ff0;
    u8 field_ff4;
    u8 padding_ff5[3];
    u32 field_ff8;
};
struct Data_StartNetworkTransfer_arg0 {
    u8 padding_0[3956];
    u32 field_f74;
    u8 padding_f78[116];
    u8 field_fec;
    u8 padding_fed[3];
    u32 field_ff0;
    u8 field_ff4;
    u8 padding_ff5[3];
    u32 field_ff8;
    u8 padding_ffc[52];
    u32 field_1030;
    u8 padding_1034[4];
    u32 field_1038;
    u32 field_103c;
};
struct Data_SetConnectionState_arg0 {
    u8 padding_0[3976];
    u32 field_f88;
};
struct Data_func_020245a0_arg2 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[24];
    u32 field_1c;
    u8 padding_20[92];
    u32 field_7c;
    u8 padding_80[4];
    u8 * field_84;
    u32 field_88;
    s32 field_8c;
    u8 padding_90[4024];
    u8 field_1048;
    u8 field_1049;
    u8 padding_104a[2];
    u32 field_104c;
};
struct Data_func_02024900_arg0 {
    u8 field_0;
    u8 padding_1[119];
    u32 field_78;
    u8 padding_7c[20];
    u16 * field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u8 field_a4;
};
struct Data_IsWorkerEntryFlagSet_arg0 {
    u8 padding_0[124];
    u32 field_7c;
    u8 padding_80[12];
    u32 field_8c;
};
struct Data_SetPendingFlagFC6_arg0 {
    u8 padding_0[4033];
    u8 field_fc1;
    u8 padding_fc2[4];
    u8 field_fc6;
};
struct Data_func_02025148_arg0 {
    u8 padding_0[4038];
    u8 field_fc6;
    u8 padding_fc7[22];
    u8 field_fdd;
};
struct Data_BeginPendingOperation_arg0 {
    u8 padding_0[4039];
    u8 field_fc7;
    u8 padding_fc8[21];
    u8 field_fdd;
    u8 field_fde;
    u8 padding_fdf[1];
    u32 field_fe0;
    u32 field_fe4;
};
struct Data_ClearPendingOperationFlag_02025678_arg0 {
    u8 padding_0[4039];
    u8 field_fc7;
    u8 padding_fc8[21];
    u8 field_fdd;
};
struct Data_SetOperationBusyFlag_arg0 {
    u8 padding_0[4072];
    u8 field_fe8;
    u8 field_fe9;
};
struct Data_ClearPendingOperationFlag_arg0 {
    u8 padding_0[4072];
    u8 field_fe8;
};
struct Data_OS_SleepThread_arg0_field4 {
    u8 padding_0[128];
    u32 field_80;
};
struct Data_OS_SleepThread_arg0 {
    u32 field_0;
    struct Data_OS_SleepThread_arg0_field4 * field_4;
};
struct Data_func_02027c18_arg0 {
    u8 padding_0[16];
    u32 field_10;
    u32 field_14;
};
struct Data_func_02027c88_arg0_field0 {
    u8 padding_0[28];
    u32 field_1c;
};
struct Data_func_02027c88_arg0_field10 {
    u8 padding_0[32];
    u32 field_20;
};
struct Data_func_02027c88_arg0 {
    struct Data_func_02027c88_arg0_field0 * field_0;
    u8 padding_4[12];
    struct Data_func_02027c88_arg0_field10 * field_10;
    u8 padding_14[4];
    u32 field_18;
    u8 field_1c;
};
struct Data_ConstructSceneObject_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u8 padding_18[32];
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u8 field_44;
    u8 padding_45[3];
    u32 field_48;
    u8 field_4c;
    u8 field_4d;
    u8 padding_4e[2];
    u32 field_50;
    u32 field_54;
    u32 field_58;
};
struct Data_ConstructScriptScene_arg0_field24ec {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ConstructScriptScene_arg0_fieldb714 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ConstructScriptScene_arg0_fieldb884 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ConstructScriptScene_arg0_fieldbc74 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ConstructScriptScene_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[16];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u32 field_154;
    u8 padding_158[8];
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u8 padding_190[4];
    u16 field_194;
    u16 field_196;
    u8 field_198;
    u8 padding_199[8519];
    u32 field_22e0;
    u8 padding_22e4[84];
    u32 field_2338;
    u8 padding_233c[140];
    u32 field_23c8;
    u32 field_23cc;
    u32 field_23d0;
    u32 field_23d4;
    u32 field_23d8;
    u32 field_23dc;
    u32 field_23e0;
    u8 field_23e4;
    u8 field_23e5;
    u8 field_23e6;
    u8 padding_23e7[217];
    u32 field_24c0;
    u8 field_24c4;
    u8 field_24c5;
    u8 padding_24c6[2];
    u32 field_24c8;
    u32 field_24cc;
    u32 field_24d0;
    u32 field_24d4;
    u32 field_24d8;
    u32 field_24dc;
    u16 field_24e0;
    u16 field_24e2;
    u16 field_24e4;
    u16 field_24e6;
    u8 field_24e8;
    u8 padding_24e9[3];
    struct Data_ConstructScriptScene_arg0_field24ec * field_24ec;
    u8 padding_24f0[196];
    u32 field_25b4;
    u32 field_25b8;
    u32 field_25bc;
    u8 field_25c0;
    u8 padding_25c1[36803];
    u32 field_b584;
    u8 padding_b588[184];
    u8 field_b640;
    u8 padding_b641[175];
    u16 field_b6f0;
    u16 field_b6f2;
    u32 field_b6f4;
    u32 field_b6f8;
    u32 field_b6fc;
    u32 field_b700;
    u32 field_b704;
    u32 field_b708;
    u8 field_b70c;
    u8 padding_b70d[3];
    u32 field_b710;
    struct Data_ConstructScriptScene_arg0_fieldb714 * field_b714;
    u8 padding_b718[184];
    u8 field_b7d0;
    u8 padding_b7d1[11];
    u16 field_b7dc;
    u8 padding_b7de[2];
    u32 field_b7e0;
    u32 field_b7e4;
    u32 field_b7e8;
    u32 field_b7ec;
    u16 field_b7f0;
    u8 field_b7f2;
    u8 field_b7f3;
    u32 field_b7f4;
    u32 field_b7f8;
    u8 padding_b7fc[88];
    u16 field_b854;
    u8 padding_b856[34];
    u16 field_b878;
    u16 field_b87a;
    u8 field_b87c;
    u8 padding_b87d[3];
    u16 field_b880;
    u16 field_b882;
    struct Data_ConstructScriptScene_arg0_fieldb884 * field_b884;
    u8 padding_b888[28];
    u8 field_b8a4;
    u8 field_b8a5;
    u8 padding_b8a6[166];
    u8 field_b94c;
    u8 field_b94d;
    u8 field_b94e;
    u8 field_b94f;
    u16 field_b950;
    u16 field_b952;
    u16 field_b954;
    u8 padding_b956[2];
    u32 field_b958;
    u8 padding_b95c[792];
    struct Data_ConstructScriptScene_arg0_fieldbc74 * field_bc74;
    u8 padding_bc78[28];
    u8 field_bc94;
    u8 field_bc95;
    u8 padding_bc96[166];
    u32 field_bd3c;
    u32 field_bd40;
    u32 field_bd44;
    u32 field_bd48;
    u8 field_bd4c;
    u8 padding_bd4d[3];
    u32 field_bd50;
    u8 padding_bd54[16];
    u16 field_bd64;
    u16 field_bd66;
    u8 padding_bd68[2];
    u16 field_bd6a;
    u16 field_bd6c;
    u8 padding_bd6e[182];
    u8 field_be24;
    u8 field_be25;
    u8 field_be26;
    u8 padding_be27[1];
    u16 field_be28;
    u16 field_be2a;
    u8 field_be2c;
    u8 padding_be2d[3];
    u32 field_be30;
    u8 field_be34;
    u8 padding_be35[3];
    u32 field_be38;
    u32 field_be3c;
    u32 field_be40;
    u32 field_be44;
    u32 field_be48;
    u16 field_be4c;
    u8 padding_be4e[2];
    u32 field_be50;
    u32 field_be54;
    u32 field_be58;
    u32 field_be5c;
    u32 field_be60;
    u32 field_be64;
    u32 field_be68;
    u32 field_be6c;
    u32 field_be70;
    u32 field_be74;
    u8 padding_be78[40];
    u32 field_bea0;
    u8 padding_bea4[364];
    u32 field_c010;
    u8 padding_c014[20];
    u8 field_c028;
    u8 padding_c029[3];
    u32 field_c02c;
    u32 field_c030;
    u32 field_c034;
    u32 field_c038;
    u32 field_c03c;
    u32 field_c040;
    u32 field_c044;
    u32 field_c048;
    u32 field_c04c;
    u8 padding_c050[4];
    u8 field_c054;
    u8 padding_c055[3];
    u32 field_c058;
    u32 field_c05c;
    u8 padding_c060[2548];
    u32 field_ca54;
    u32 field_ca58;
    u32 field_ca5c;
    u8 field_ca60;
    u8 padding_ca61[3];
    u32 field_ca64;
    u8 field_ca68;
    u8 field_ca69;
    u8 padding_ca6a[2];
    u32 field_ca6c;
    u32 field_ca70;
    u32 field_ca74;
};
struct Data_func_0202862c_arg0 {
    u32 field_0;
    u8 padding_4[16];
    u32 field_14;
    u8 padding_18[14];
    u16 field_26;
    u8 padding_28[40];
    u32 field_50;
    u16 field_54;
    u8 padding_56[1638];
    u32 field_6bc;
    u32 field_6c0;
    u32 field_6c4;
    u8 padding_6c8[9305];
    u8 field_2b21;
    u8 field_2b22;
    u8 padding_2b23[437];
    u8 field_2cd8;
    u8 padding_2cd9[1];
    u16 field_2cda;
};
struct Data_ClearSaveRecordIfEnabled_arg1 {
    u8 padding_0[165];
    u8 field_a5;
    u8 field_a6;
    u8 padding_a7[57];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
};
struct Data_ClearSaveRecordIfEnabled_arg0 {
    u8 padding_0[80];
    u32 field_50;
    u16 field_54;
};
struct Data_func_02028c98_arg0 {
    u8 padding_0[1724];
    u32 field_6bc;
    u32 field_6c0;
    u32 field_6c4;
    u8 padding_6c8[9168];
    u16 field_2a98;
    u8 padding_2a9a[4];
    u16 field_2a9e;
    u8 padding_2aa0[4];
    u16 field_2aa4;
    u8 padding_2aa6[4];
    u16 field_2aaa;
    u8 padding_2aac[4];
    u16 field_2ab0;
    u8 padding_2ab2[4];
    u16 field_2ab6;
    u8 padding_2ab8[4];
    u16 field_2abc;
    u8 padding_2abe[102];
    u8 field_2b24;
    u8 padding_2b25[274];
    u8 field_2c37;
    u8 field_2c38;
    u8 field_2c39;
    u8 field_2c3a;
    u8 field_2c3b;
    u8 field_2c3c;
    u8 field_2c3d;
    u8 field_2c3e;
    u8 padding_2c3f[5];
    u8 field_2c44;
    u8 field_2c45;
    u8 field_2c46;
    u8 field_2c47;
    u8 padding_2c48[21];
    u8 field_2c5d;
    u8 padding_2c5e[1];
    u8 field_2c5f;
    u8 padding_2c60[4];
    u8 field_2c64;
    u8 padding_2c65[5];
    u8 field_2c6a;
    u8 padding_2c6b[5];
    u8 field_2c70;
    u8 padding_2c71[5];
    u8 field_2c76;
    u8 padding_2c77[6];
    u8 field_2c7d;
    u8 padding_2c7e[4];
    u8 field_2c82;
    u8 padding_2c83[4];
    u8 field_2c87;
    u8 field_2c88;
    u8 field_2c89;
    u8 padding_2c8a[4];
    u8 field_2c8e;
    u8 padding_2c8f[4];
    u8 field_2c93;
    u8 padding_2c94[3];
    u8 field_2c97;
    u8 padding_2c98[7];
    u8 field_2c9f;
    u8 padding_2ca0[2];
    u8 field_2ca2;
    u8 padding_2ca3[3];
    u8 field_2ca6;
    u8 field_2ca7;
    u8 padding_2ca8[8];
    u32 field_2cb0;
    u32 field_2cb4;
    u32 field_2cb8;
    u32 field_2cbc;
    u32 field_2cc0;
    u32 field_2cc4;
    u32 field_2cc8;
    u32 field_2ccc;
    u32 field_2cd0;
    u32 field_2cd4;
    u8 field_2cd8;
};
struct Data_func_020297b0_arg0 {
    u8 padding_0[1718];
    u8 field_6b6;
    u8 field_6b7;
    u8 field_6b8;
    u8 padding_6b9[3];
    u32 field_6bc;
    u8 padding_6c0[4];
    u32 field_6c4;
    u8 padding_6c8[965];
    u8 field_a8d;
    u8 padding_a8e[18];
    u8 field_aa0;
    u8 padding_aa1[6];
    u8 field_aa7;
    u8 padding_aa8[8155];
    u8 field_2a83;
    u8 padding_2a84[159];
    u8 field_2b23;
    u8 padding_2b24[8];
    u32 field_2b2c;
    u8 padding_2b30[424];
    u8 field_2cd8;
};
extern s32 * ConstructStreamBase(s32 *, s32 *);
extern s32 NextMicrogameRandomValue(struct Data_NextMicrogameRandomValue_arg0 *);
extern s32 IsLidOrWorkerIdle(struct Data_IsLidOrWorkerIdle_arg0 *);
extern s32 RetryCardOperation(struct Data_RetryCardOperation_arg0 *);
extern s32 InitPaletteBuffers(s32);
extern s32 FreeDynamicBufferArray7(s32);
extern s32 ResetBackgroundLayers(s32);
extern s32 DestroyControlArray8(s32);
extern s32 GetLastConnectionState(struct Data_GetLastConnectionState_arg0 *);
extern s32 GetNetworkStatusFlags(s32);
extern s32 SendPacketAndRecordResult(struct Data_SendPacketAndRecordResult_arg0 *, s32 *, M2C_UNK *);
extern s32 AreEntriesEquivalent(s32, s32, s32);
extern s32 IsWorkerEntryFlagSet(struct Data_IsWorkerEntryFlagSet_arg0 *, u32);
extern s32 SetUniqueEntry(struct Data_SetUniqueEntry_arg0 *, u16 *, s32);
extern s32 StartNetworkRequestIfReadyC(struct Data_StartNetworkRequestIfReadyC_arg0 *, s32, s32, s32, s32);
extern s32 StartNetworkTransfer(struct Data_StartNetworkTransfer_arg0 *, s32, s32, s32);
extern s32 InitLidCallbacks(s32);
extern s32 UpdateLidState(s32);
extern s32 EnterLidSleep(s32);
extern s32 HandleLidStateChange(s32);
extern s32 HandleOpenLid(s32);
extern s32 WakeSubScreenFromLidClose(s32);
extern s32 LoadSceneOverlays(s32, s32);
extern s32 ShutdownGameSystems(struct Data_ShutdownGameSystems_arg0 *);
extern s32 IsUnlockRowComplete(void *, s32, s32);
extern s32 GetSaveGroupEntry(s32, s32, s32);
extern s32 GetMenuSlotStatePrimary(s32, s32, s32);
extern s32 GetMenuSlotStateSecondary(s32, s32, s32);
extern s32 AddCollectedItem(void *, s32, s32);
extern s32 OS_SleepThread(struct Data_OS_SleepThread_arg0 *);
extern s32 DisableIrq(void);
extern s32 SetIrqDisableBit(s32);
extern s32 FS_LoadOverlay(s32, u32);
extern s32 FS_UnloadOverlay(s32, u32);
extern s32 FsSyncCall_ba88(s32, s32);
extern s32 PM_GetBackLight(s32, s32);
extern s32 PM_SetLCDPower(s32);
extern s32 WaitRtcCommand_c5c0(s32);
extern s32 target_021de4e0();
extern s32 target_021de508();
extern s32 target_021de824();
extern s32 ConstructMenuListScene_021dee3c();
extern s32 target_021df008();
extern s32 ConstructSoundEditorScene_021e039c();
extern s32 IsModeNot3();
extern s32 IsModeNot2();
extern s32 CreateTransferScene();
extern s32 UnloadTransferOverlay();
extern s32 target_021e8080();
extern s32 ConstructMicrogameSceneDerived();
extern s32 ConstructSongArrangementScene();
extern s32 ConstructGraphicsEditorScene_021f669c();
extern s32 target_02216a24();
extern s32 target_02216b3c();
extern s32 target_02218e64();
extern s32 target_02218f98();
extern s32 target_02245140();
extern s32 target_0224560c();
extern s32 target_02245634();
extern s32 target_02245694();
extern s32 target_022456c8();
extern s32 target_02245704();
extern s32 target_022457a4();
extern s32 target_0224a894();
extern s32 target_0224a99c();
extern s32 target_0224a9f4();
extern s32 target_0224aa14();
extern s32 target_0224aa34();
extern u16 GetCurrentDayNumber(void);
extern u32 GetTransferContext_020263a8(void);
extern u32 ResetSceneRuntimeTimers(void);
extern u32 ResetSceneRuntimeGlobals(void);
extern u32 ResetSceneRuntimeCounters(void);
extern u32 ResetSceneRuntimeState(void);
extern u32 ResetSceneRuntimeStateFlags(void);
extern u32 GetLatestDate(void);
extern u64 _s32_div_f(s32, s32);
extern u64 RuntimeU32Div(u32, u32);
extern u8 target_01ffe200[];
extern u8 target_020b7b64[];
extern u8 target_020b7b6c[];
extern u8 target_020b7b78[];
extern u8 target_020b7b88[];
extern u8 target_020b7b98[];
extern u8 target_020b7ba8[];
extern u8 target_020b7bb8[];
extern u8 target_020b7bcc[];
extern u8 target_020b7be0[];
extern u8 target_020b7bf4[];
extern u8 target_020b7c08[];
extern u8 target_020b7c1c[];
extern u8 target_020b7c34[];
extern u8 target_020b7c4c[];
extern u8 target_020b7c64[];
extern u8 target_020b7c80[];
extern u8 target_020b7c88[];
extern u8 target_020c0b54[];
extern u8 target_020c0c20[];
extern u8 target_020c0df0[];
extern u8 target_020c88a4[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_0219f920[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b70[];
extern u8 target_021a2b34[];
extern u8 target_021a2b3c[];
extern u8 target_021a2b5c[];
extern u8 target_0220644c[];
extern u8 target_02206b34[];
extern u8 target_02206b90[];
extern u8 target_027fffa8[];
extern u8 target_04001000[];
extern void * AttachChildToVector_0200189c(struct Data_AttachChildToVector_0200189c_arg0 *);
extern void * CreateSceneResourceChild(struct Data_CreateSceneResourceChild_arg0 *, s32, s32);
extern void * ConstructSceneObject(struct Data_ConstructSceneObject_arg0 *);
extern void * ConstructScriptScene(struct Data_ConstructScriptScene_arg0 *);
extern void SeedMicrogameRandomState(struct Data_SeedMicrogameRandomState_arg0 *, s32);
extern void ConstructResourceHandle(struct Data_ConstructResourceHandle_arg0 *);
extern void Alloc(u32);
extern void ProcessDmaQueue(struct Data_ProcessDmaQueue_arg0 *);
extern void ApplyDisplaySettings(void);
extern void RunPendingDmaFill(struct Data_RunPendingDmaFill_arg0 *);
extern void RunSceneLoopStep(struct Data_RunSceneLoopStep_arg0 *);
extern void UpdateTouchSamples(struct Data_UpdateTouchSamples_arg0 *);
extern void UpdateSoundVolumeFade(struct Data_UpdateSoundVolumeFade_arg0 *);
extern void ForwardLidCall_02006238(s32, s32);
extern void InitCartridgeDevice(struct Data_InitCartridgeDevice_arg0 *);
extern void CallIfEnabled(struct Data_CallIfEnabled_arg0 *, struct Data_CallIfEnabled_arg1 *);
extern void FreeSceneResourceSlots(s32);
extern void UpdateSubScreenBgBuffers(struct Data_UpdateSubScreenBgBuffers_arg0 *);
extern void ApplyOamAndFlushImageUploads(struct Data_ApplyOamAndFlushImageUploads_arg0 *);
extern void FlushSpriteImageUploads(struct Data_FlushSpriteImageUploads_arg0 *);
extern void InitializeRecordPairs(s32);
extern void CallUpdateChannelState(void);
extern void MemClearWrapper(void);
extern void FinishBackgroundOperation(struct Data_FinishBackgroundOperation_arg0 *);
extern void FinishPendingOperation(struct Data_FinishPendingOperation_arg0 *);
extern void FinishPendingOperationChecked(struct Data_FinishPendingOperationChecked_arg0 *);
extern void MarkOperationStarted(struct Data_MarkOperationStarted_arg0 *);
extern void UpdateBackgroundConnectionState(struct Data_UpdateBackgroundConnectionState_arg0 *);
extern void SetConnectionState(struct Data_SetConnectionState_arg0 *, s32, s32);
extern void ResetWorkerEntry(struct Data_ResetWorkerEntry_arg0 *, u32);
extern void SetPendingFlagFC6(struct Data_SetPendingFlagFC6_arg0 *);
extern void BeginPendingOperation(struct Data_BeginPendingOperation_arg0 *);
extern void ClearPendingOperationFlag_02025678(struct Data_ClearPendingOperationFlag_02025678_arg0 *);
extern void SetOperationBusyFlag(struct Data_SetOperationBusyFlag_arg0 *);
extern void ClearPendingOperationFlag(struct Data_ClearPendingOperationFlag_arg0 *);
extern void ClearTransferState();
extern void SetWorkerBusyFlagChecked();
extern void Transfer_Call02020fe4_020263c8(s32 *);
extern void InitGameSystems(u32, u32);
extern void ResetSceneRuntimeGlobalsA(void);
extern void ResetSceneRuntimeGlobalsB(void);
extern void ResetSceneRuntimeStateA(void);
extern void ResetSceneRuntimeStateB(void);
extern void ResetSceneRuntimeFieldsA(void);
extern void ResetSceneRuntimeFieldsB(void);
extern void SwapHalfwords_02028b58(u32, u32);
extern void CountOccupiedEntries(void *, s32);
extern void CountActiveRowEntries(void *, s32, s32);
extern void CallFreeSaveDataBuffer(void);
extern void DisableDisplayCaptureMode(void);
extern void GX_DispOn(void);
extern void OS_WaitVBlankIntr(void);
extern void OS_GetMacAddress(void *);
extern void MI_StopDma(u32);
extern void MemFill32(s32, void *, u32);
extern void MemFill32_0209561c(u32, s32, u32);
extern void MemCopyAsm(void *, u32, u32);
extern void MemCopyBytes(s8 *, s8 *, s32);
extern void MemClear(s8 *, s32);


int ClearSaveRecordIfEnabled(struct Data_ClearSaveRecordIfEnabled_arg0 *arg0, struct Data_ClearSaveRecordIfEnabled_arg1 *arg1, int arg2)
{
  struct Data_ClearSaveRecordIfEnabled_arg0 *pDVar1;
  int iVar2;
  struct Data_CallIfEnabled_arg1 DStack_20;
  pDVar1 = arg0;
  if (arg2 != 0)
  {
    ;
  }
  if ((arg2 != 0) && (((struct Data_ClearSaveRecordIfEnabled_arg0 *) ((uint) arg1->field_a5)) != ((struct Data_ClearSaveRecordIfEnabled_arg0 *) 0x0)))
  {
    iVar2 = 0;
  }
  else
    if (!(arg0->field_54 == arg1->field_e0))
  {
    iVar2 = 0;
  }
  else
    if (!(arg0->field_50 == arg1->field_e4))
  {
    iVar2 = 0;
  }
  else
    if (arg1->field_a6 == '\b')
  {
    iVar2 = 0;
  }
  else
  {
    MemClear((schar *) (&DStack_20), 0x10);
    CallIfEnabled((struct Data_CallIfEnabled_arg0 *) ((u32) target_0219f920), &DStack_20);
    for (iVar2 = 0; iVar2 < 4; iVar2 = iVar2 + 1)
    {
      if ((&DStack_20.field_0)[iVar2] != (*((uint *) ((arg1[1].padding_0 + (iVar2 * 4)) + 8))))
      {
        return 0;
      }
    }

    for (iVar2 = 0; iVar2 < 6; iVar2 = iVar2 + 1)
    {
      if (arg0->padding_0[iVar2 + 0x56] != arg1->padding_a7[iVar2 + 0x33])
      {
        return 0;
      }
    }

    iVar2 = 1;
  }
  return iVar2;
}



