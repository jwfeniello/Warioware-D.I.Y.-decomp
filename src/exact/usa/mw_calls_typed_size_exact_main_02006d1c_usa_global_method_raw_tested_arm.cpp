/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadDeviceDataWithRetry main_02006d1c_usa_global_method_raw
#define OS_UnlockMutex target_02093c68
#define RetryDeviceTransfer target_02007600
#define OS_LockMutex target_02093be4
#define DC_InvalidateRange target_02093df0
#define Copy32 target_02095540
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" s32 RetryDeviceTransfer(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void DC_InvalidateRange(...);
extern "C" void Copy32(...);

struct Object_0219f120 {
    void method_02093df0(s32);
    void method_02095540(s32, s32);
};
extern "C" Object_0219f120 target_0219f120;
extern "C" int ReadDeviceDataWithRetry(u8 *arg0, u32 arg1, u8 *arg2, u32 arg3)
{
  u32 off;
  if (arg0[0x10d0] == 0) {
    return 0;
  }
  OS_LockMutex(arg0 + 0x10d4);
  off = arg1 << 23;
  off >>= 23;
  if (off != 0) {
    u32 base = (arg1 >> 9);
    base = (u32)(s32)base * 512;
    target_0219f120.method_02093df0(0x200);
    if (RetryDeviceTransfer(arg0, &target_0219f120, base, 0x200) == 0) {
      OS_UnlockMutex(arg0 + 0x10d4);
      return 0;
    }
    u32 n = 0x200 - off;
    if (arg3 < n) {
      n = arg3;
    }
    Copy32((u8 *)&target_0219f120 + off, arg2, n);
    arg3 -= n;
    arg1 += n;
    arg2 += n;
  }
  u32 rem = arg3 << 23;
  rem = (u32)(s32)(rem >> 23);
  if (rem != 0) {
    while (arg3 != 0) {
      target_0219f120.method_02093df0(0x200);
      if (RetryDeviceTransfer(arg0, &target_0219f120, arg1, 0x200) == 0) {
        OS_UnlockMutex(arg0 + 0x10d4);
        return 0;
      }
      if (arg3 < 0x200) {
        target_0219f120.method_02095540((s32)arg2, (s32)arg3);
        break;
      }
      target_0219f120.method_02095540((s32)arg2, 0x200);
      arg3 -= 0x200;
      arg1 += 0x200;
      arg2 += 0x200;
    }
  } else if (arg3 != 0) {
    DC_InvalidateRange(arg2, arg3);
    if (RetryDeviceTransfer(arg0, arg2, arg1, arg3) == 0) {
      OS_UnlockMutex(arg0 + 0x10d4);
      return 0;
    }
  }
  OS_UnlockMutex(arg0 + 0x10d4);
  return 1;
}
