/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define WakeThreadIfNotDone target_020933e0
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int WakeThreadIfNotDone();
extern int target_0220f58c();
extern u8 target_02252738[];
extern u8 target_02252744[];
extern void * target_02215bc8();
extern void OS_LockMutex();
extern void OS_UnlockMutex();
extern void MemFill32_0209561c();
extern void MemCopyAsm();

int  ov030_0220f8b0_usa_typed_bounded(int a1, int a2)
{
  unsigned int v4; 

  v4 = target_0220f58c();
  (*(u32 *)(target_02252738 + 0x4)) = (int)target_02215bc8(1, v4);
  (*(u32 *)target_02252738) = (int)target_02215bc8(1, 0x794u);
  MemFill32_0209561c((*(u32 *)target_02252738), 0, 0x794u);
  *(u32 *)(*(u32 *)target_02252738) = a1;
  *(u32 *)((*(u32 *)target_02252738) + 1936) = a2;
  (*(u32 *)(target_02252738 + 0x8)) = 0;
  return 1;
}

int  ov030_022100c0_usa_typed_bounded(int *a1)
{
  int v2; 
  int result; 

  if ( (*(u32 *)(target_02252744 + 0x8)) == 0 )
    MemFill32_0209561c((unsigned int)a1, 0, 0x1C4u);
  MemCopyAsm((void *)((*(u32 *)(target_02252744 + 0x8)) + 4104), (unsigned int)a1, 0x1C4u);
  if ( *a1 < 20000 || *a1 >= 30000 )
    *a1 = 20998;
  v2 = *a1;
  result = 20100;
  if ( *a1 >= 20100 )
  {
    *a1 = -v2;
    return -v2;
  }
  return result;
}

int  ov030_02210074_usa_typed_bounded()
{
  int v1; 

  if ( (*(u32 *)(target_02252744 + 0x8)) == 0 )
    return 22;
  OS_LockMutex((void *)((*(u32 *)(target_02252744 + 0x8)) + 5080));
  v1 = *(u32 *)((*(u32 *)(target_02252744 + 0x8)) + 4100);
  OS_UnlockMutex((void *)((*(u32 *)(target_02252744 + 0x8)) + 5080));
  return v1;
}

int  ov030_02210044_usa_typed_bounded()
{
  int result; 

  result = *(u32 *)((*(u32 *)(target_02252744 + 0x8)) + 4996);
  if ( result != 0 )
    return WakeThreadIfNotDone((void *)((*(u32 *)(target_02252744 + 0x8)) + 4888));
  return result;
}

