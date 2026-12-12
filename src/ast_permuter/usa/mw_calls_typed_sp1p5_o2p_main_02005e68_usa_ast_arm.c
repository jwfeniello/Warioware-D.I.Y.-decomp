/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSoundDataBuffers main_02005e68_usa_ast
#define FreeHeapLocked target_0200274c
#define ReleaseHandle_0208dba4 target_0208dba4
#define TransferCardData target_0200355c
#define RetryCardCommandB5 target_020038a0
#define ReadCardWithRetry target_02003928
#define GetCardStatus target_02003ab4
#define GetCardStatus_02003acc target_02003acc
#define RetryDeviceTransfer target_02007600
#define RetryCardOperation target_020076b4
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define PlaySoundById target_0208e930
#define OS_IsThreadTerminated target_02093410
#define OS_Sleep target_020936b0
#define AcquireDeviceLock target_02007780
#define ProcessSoundUpdateLocked target_0208bf3c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndHeapLoadState target_0208dd2c
#define UnlockCartridge target_02092b9c
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define DC_InvalidateRange target_02093df0
#define DC_StoreRange target_02093e0c
#define Copy32 target_02095540
#define MemFill32 target_02095568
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_0219f010;
extern s32 target_0219f120;
extern s32 target_0219f920;
s32 TransferCardData(s32 *, u32, u32, s32);
s32 RetryCardCommandB5(void);
s32 ReadCardWithRetry(M2C_UNK *, u32, u32, s32);
s32 GetCardStatus(void);
s32 GetCardStatus_02003acc(void);
s32 RetryDeviceTransfer(M2C_UNK *, M2C_UNK *, u32, u32);
s32 RetryCardOperation(M2C_UNK *);
s32 AllocNextFreeSlot(s32 *);
s32 IsIdle(s32, s32);
s32 PlaySoundById(void *, s32);
s32 OS_IsThreadTerminated(void *);
s32 OS_Sleep(s32);
void FreeHeapLocked(void);
void AcquireDeviceLock(void *);
void ProcessSoundUpdateLocked(void);
void NNS_SndPlayerSetVolume(void **, s8);
void ReleaseHandle_0208dba4(s32 *);
void NNS_SndHeapLoadState(s32 *, s32);
void UnlockCartridge(u16);
void OS_LockMutex(void *);
void OS_UnlockMutex(void *);
void DC_InvalidateRange(s32, s32);
void DC_StoreRange(M2C_UNK *, s32);
void Copy32(s32 *, M2C_UNK *, s32);
void MemFill32(s32, void *, u32);


void FreeSoundDataBuffers(void *arg0)
{
  s32 *temp_r0;
  s32 var_r4;
  void *temp_r0_2;
  void *temp_r8;
  var_r4 = 0;
  do
  {
    temp_r8 = (arg0 + (var_r4 * 4)) + 0xD5030;
    temp_r0 = *((s32 **) (((u8 *) temp_r8) + 4));
    if (temp_r0 != 0)
    {
      ReleaseHandle_0208dba4(temp_r0);
    }
    temp_r0_2 = arg0;
    temp_r0_2 = temp_r0_2 + (var_r4 * 4);
    *((s32 **) (((u8 *) temp_r8) + 4)) = 0;
    if ((*((s32 *) (((u8 *) temp_r0_2) + 0xD4000))) != 0)
    {
      FreeHeapLocked();
      *((s32 *) (((u8 *) temp_r0_2) + 0xD4000)) = 0;
    }
    var_r4 += 1;
  }
  while (var_r4 < 2);
}



