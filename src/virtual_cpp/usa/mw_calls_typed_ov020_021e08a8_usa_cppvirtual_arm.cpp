/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownSceneThread ov020_021e08a8_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int undefined4;
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" s32 FreeHeapLocked(...);
extern "C" s32 WakeThreadIfNotDone(...);
extern "C" s32 OS_IsThreadTerminated(...);
extern "C" s32 WakeThreadLocked(...);

extern "C" void ShutdownSceneThread(int param_1)

{
  int iVar1;
  
  iVar1 = OS_IsThreadTerminated((void *)(param_1 + 0x4122c));
  if (iVar1 == 0) {
    WakeThreadLocked(param_1 + 0x4122c);
    WakeThreadIfNotDone(param_1 + 0x4122c);
  }
  ((DispatchSlot9 *)((param_1 + 0x38)))->method_9();
  if (*(int *)(param_1 + 0x24c8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24c8));
    *(undefined4 *)(param_1 + 0x24c8) = 0;
  }
  if (*(int *)(param_1 + 0x24cc) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24cc));
    *(undefined4 *)(param_1 + 0x24cc) = 0;
  }
  if (*(int *)(param_1 + 0x24d8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24d8));
    *(undefined4 *)(param_1 + 0x24d8) = 0;
  }
  if (*(int *)(param_1 + 0x24dc) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24dc));
    *(undefined4 *)(param_1 + 0x24dc) = 0;
  }
  if (*(int *)(param_1 + 0x24e8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24e8));
    *(undefined4 *)(param_1 + 0x24e8) = 0;
  }
  if (*(int *)(param_1 + 0x24ec) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24ec));
    *(undefined4 *)(param_1 + 0x24ec) = 0;
  }
  if (*(int *)(param_1 + 0x24f8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24f8));
    *(undefined4 *)(param_1 + 0x24f8) = 0;
  }
  if (*(int *)(param_1 + 0x24fc) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24fc));
    *(undefined4 *)(param_1 + 0x24fc) = 0;
  }
  if (*(int *)(param_1 + 0x41220) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x41220));
    *(undefined4 *)(param_1 + 0x41220) = 0;
  }
  if (*(int *)(param_1 + 0x41214) == 0) {
    return;
  }
  FreeHeapLocked(*(int *)(param_1 + 0x41214));
  *(undefined4 *)(param_1 + 0x41214) = 0;
  return;
}

