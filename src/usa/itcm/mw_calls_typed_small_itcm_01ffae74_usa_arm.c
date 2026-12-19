/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallChildVirtual24 itcm_01ffae74_usa_call
#define UpdateAllMicrogameObjects itcm_01ffc2a0_usa_call
#define SetMicrogameObjectPosAndUpdateOthers itcm_01ffd8f4_usa_call
#define MIi_DmaSetParams itcm_01ffe0c0_usa_call
#define UpdateMicrogameObjectMotion target_01ffc2e4
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define UpdateAttachedObjectPositions target_01ffd420
#define DrawMicrogameObjectFrame target_01ffdbdc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int UpdateMicrogameObjectMotion();
extern int ApplyMicrogameObjectVelocity();
extern int UpdateAttachedObjectPositions();
extern int DrawMicrogameObjectFrame();
extern int DisableIrq();
extern int SetIrqDisableBit();

int  CallChildVirtual24(int a1)
{
  return (*(int ( **)(u32))(**(u32 **)(a1 + 4) + 36))(*(u32 *)(a1 + 4));
}

int  UpdateAllMicrogameObjects(int a1)
{
  int i;
  int j;
  int result;

  for ( i = 0; i < 15; ++i )
    UpdateMicrogameObjectMotion(a1, i);
  for ( j = 0; j < 15; ++j )
    result = ApplyMicrogameObjectVelocity(a1, j);
  return result;
}

int  SetMicrogameObjectPosAndUpdateOthers(int a1, int a2, int a3, int a4)
{
  int v6;
  int result;
  int i;

  v6 = a1 + 80 + a2 * 0x2a14u;
  *(u32 *)(v6 + 8) = a3;
  *(u32 *)(v6 + 12) = a4;
  result = UpdateAttachedObjectPositions(a1, a2, 0, a4);
  for ( i = 0; i < 15; ++i )
  {
    if ( i != a2 )
      result = DrawMicrogameObjectFrame(a1, i);
  }
  return result;
}

int  MIi_DmaSetParams(int a1, int a2, int a3, int a4)
{
  int v8;
  int v9;

  v8 = DisableIrq();
  *(u32 *)(12 * a1 + 0x40000B0) = a2;
  v9 = 12 * a1 + 67109040;
  *(u32 *)(v9 + 4) = a3;
  *(u32 *)(v9 + 8) = a4;
  return SetIrqDisableBit(v8);
}
