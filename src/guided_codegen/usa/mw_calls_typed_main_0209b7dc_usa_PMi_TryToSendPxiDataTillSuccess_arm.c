/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendPxiCommandWithIrqLock main_0209b7dc_usa_PMi_TryToSendPxiDataTillSuccess
#define SetIrqDisableBit target_02094b80
#define SVC_WaitByLoop target_02094bdc
#define DisableIrq target_02094b6c
#define TryAcquireBusyFlag target_0209b568
#define SendPxiCommandRetry target_0209bce4
#define StoreIfNonNullAndReturn target_0209b674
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


struct PowerState {u32 padding[8]; void (*callback)(u32,void *); volatile int *argument;};
extern struct PowerState target_021d66cc;
extern int DisableIrq(void), TryAcquireBusyFlag(void);extern void SetIrqDisableBit(int),SendPxiCommandRetry(u32),SVC_WaitByLoop(u32),StoreIfNonNullAndReturn(u32,void*);

void SendPxiCommandWithIrqLock(const u32 *commands,int count){volatile int result;int i;for(;;){int irq=DisableIrq();if(!TryAcquireBusyFlag()){SetIrqDisableBit(irq);continue;}result=-65536;target_021d66cc.callback=StoreIfNonNullAndReturn;target_021d66cc.argument=&result;for(i=0;i<count;i++)SendPxiCommandRetry(commands[i]);SetIrqDisableBit(irq);while(result==-65536)SVC_WaitByLoop(0xa3a47);if(!result)return;SVC_WaitByLoop(0xa3a47);}}
