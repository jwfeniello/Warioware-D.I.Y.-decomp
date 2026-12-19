/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChildReverseIteratorPostIncrement main_02010008_usa_call
#define SwapWords_02010af4 main_02010af4_usa_call
#define IteratorAdd main_02010c90_usa
#define IteratorSubtract main_02010ca0_usa_body
#define ConstructSprite main_02011718_usa_call
#define ConstructSpriteB main_02011758_usa_call
#define ConstructDisplayButton main_02011b58_usa_call
#define OnRadioGroupPressed main_02011f78_usa
#define OnRadioGroupReleased main_02011f84_usa
#define StartDisplayFade main_02012198_usa_call
#define DeleteDisplayObject main_02012378_usa_call
#define DestructDisplayObject main_02012948_usa_call
#define DestructRadioButtonContainer main_02012a18_usa_call
#define DeleteRadioButtonContainer main_02012a2c_usa_call
#define DestructWidgetParts_02012a48 main_02012a48_usa_call
#define DestroyWidget_02012a68 main_02012a68_usa_call
#define ConstructBitmapData main_02012a90_usa_call
#define DestructBitmapData main_02012b0c_usa_call
#define DeleteBitmapData main_02012b90_usa_call
#define InitCanvasBrushOutline main_020138d0_usa_call
#define InitCanvasPatternRectangle main_02013ae8_usa_call
#define InitCanvasFilledRectangle main_02013ba0_usa_call
#define FreeHeapLocked target_0200274c
#define Abs_020a7c54 target_020a7c54
#define OperatorDelete_02002878 target_02002878
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBufferB target_02008094
#define InitSpriteImage target_02009e34
#define ConstructDisplayObject target_0200dc94
#define DestructDisplayContainerBase target_02011b80
#define ConstructImageBuffer_01ff818c target_01ff818c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ConstructImageBuffer_01ff818c();
extern int FreeHeapLocked();
extern int OperatorDelete_02002878();
extern int DestroySoundHandle();
extern int DestructImageBufferB();
extern int InitSpriteImage();
extern int DestroyMemberAt20();
extern int ConstructDisplayObject();
extern int SetControlVisibility();
extern int target_02011718();
extern int DestructDisplayContainerBase();
extern int Abs_020a7c54();

u32 ChildReverseIteratorPostIncrement(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
    u32 v4 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg1 + 4u) = (v4 - 4u);
    return (v4 - 4u);
}

int * SwapWords_02010af4(int *result, int *a2)
{
  int v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

void IteratorAdd(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = (v0 + (arg2 << 2));
}

void IteratorSubtract(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = (v0 + ((0u - arg2) << 2));
}

int  ConstructSprite(int a1)
{
  ConstructDisplayObject(a1);
  *(u32 *)a1 = 0x20c0694u;
  InitSpriteImage(a1 + 200);
  *(u16 *)(a1 + 364) = 24;
  *(u8 *)(a1 + 188) = 0;
  *(u16 *)(a1 + 366) = 0;
  return a1;
}

int  ConstructSpriteB(int a1)
{
  ConstructDisplayObject(a1);
  *(u32 *)a1 = 0x20c0694u;
  InitSpriteImage(a1 + 200);
  *(u16 *)(a1 + 364) = 24;
  *(u8 *)(a1 + 188) = 0;
  *(u16 *)(a1 + 366) = 0;
  return a1;
}

u32 * ConstructDisplayButton(u32 *a1)
{
  target_02011718((int)a1);
  *a1 = 0x20c0724u;
  a1[92] = 0;
  return a1;
}

void OnRadioGroupPressed(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xdbu) = 1u;
}

void OnRadioGroupReleased(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xdbu) = 0u;
}

int  StartDisplayFade(int a1, int a2, int a3, int a4, char a5)
{
  *(u32 *)(a1 + 204) = a2;
  *(u32 *)(a1 + 208) = a3;
  *(u32 *)(a1 + 212) = a4;
  *(u8 *)(a1 + 216) = a5;
  SetControlVisibility(a1, 1);
  *(u32 *)(a1 + 12) = 0;
  return 0;
}

int  DeleteDisplayObject(int a1)
{
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  OperatorDelete_02002878(a1);
  return a1;
}

int  DestructDisplayObject(int a1)
{
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  return a1;
}

u32 * DestructRadioButtonContainer(u32 *a1)
{
  DestructDisplayContainerBase(a1);
  return a1;
}

u32 * DeleteRadioButtonContainer(u32 *a1)
{
  DestructDisplayContainerBase(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  DestructWidgetParts_02012a48(int a1)
{
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  return a1;
}

int  DestroyWidget_02012a68(int a1)
{
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  OperatorDelete_02002878(a1);
  return a1;
}

int  ConstructBitmapData(int a1)
{
  ConstructImageBuffer_01ff818c(a1);
  *(u32 *)a1 = 0x20c08e0u;
  *(u32 *)(a1 + 40) = 0;
  *(u32 *)(a1 + 96) = 0;
  *(u32 *)(a1 + 44) = 0;
  *(u32 *)(a1 + 48) = 0;
  *(u32 *)(a1 + 52) = 0;
  *(u32 *)(a1 + 56) = 0;
  *(u32 *)(a1 + 60) = 0;
  *(u32 *)(a1 + 64) = 0;
  *(u32 *)(a1 + 68) = 0;
  *(u32 *)(a1 + 72) = 0;
  *(u32 *)(a1 + 76) = 0;
  *(u32 *)(a1 + 80) = 0;
  *(u32 *)(a1 + 84) = 0;
  *(u32 *)(a1 + 88) = 0;
  *(u32 *)(a1 + 92) = 0;
  *(u32 *)(a1 + 100) = 0;
  *(u32 *)(a1 + 104) = 0;
  *(u32 *)(a1 + 108) = 0;
  *(u32 *)(a1 + 112) = 0;
  *(u32 *)(a1 + 116) = 0;
  *(u32 *)(a1 + 120) = 0;
  *(u8 *)(a1 + 124) = 0;
  return a1;
}

u32 * DestructBitmapData(u32 *a1)
{
  int v2;
  int v3;
  int v4;
  int v5;

  *a1 = 0x20c08e0u;
  v2 = a1[27];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[27] = 0;
  }
  v3 = a1[28];
  if ( v3 != 0 )
  {
    FreeHeapLocked(v3);
    a1[28] = 0;
  }
  v4 = a1[25];
  if ( v4 != 0 )
  {
    FreeHeapLocked(v4);
    a1[25] = 0;
  }
  v5 = a1[26];
  if ( v5 != 0 )
  {
    FreeHeapLocked(v5);
    a1[26] = 0;
  }
  DestructImageBufferB(a1);
  return a1;
}

u32 * DeleteBitmapData(u32 *a1)
{
  int v2;
  int v3;
  int v4;
  int v5;

  *a1 = 0x20c08e0u;
  v2 = a1[27];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[27] = 0;
  }
  v3 = a1[28];
  if ( v3 != 0 )
  {
    FreeHeapLocked(v3);
    a1[28] = 0;
  }
  v4 = a1[25];
  if ( v4 != 0 )
  {
    FreeHeapLocked(v4);
    a1[25] = 0;
  }
  v5 = a1[26];
  if ( v5 != 0 )
  {
    FreeHeapLocked(v5);
    a1[26] = 0;
  }
  DestructImageBufferB(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  InitCanvasBrushOutline(u32 *a1, int a2, int a3, int a4, int a5)
{
  a1[11] = a2;
  a1[12] = a3;
  a1[13] = a4;
  a1[14] = a5;
  a1[16] = Abs_020a7c54(a4 - a2);
  a1[17] = Abs_020a7c54(a5 - a3);
  a1[15] = 0;
  return 0;
}

int  InitCanvasPatternRectangle(u32 *a1, int a2, int a3, int a4, int a5)
{
  a1[11] = a2;
  a1[12] = a3;
  a1[13] = a4;
  a1[14] = a5;
  a1[16] = Abs_020a7c54(a4 - a2);
  a1[17] = Abs_020a7c54(a5 - a3);
  a1[15] = 0;
  return 0;
}

int  InitCanvasFilledRectangle(u32 *a1, int a2, int a3, int a4, int a5, int a6)
{
  a1[11] = a2;
  a1[12] = a3;
  a1[13] = a4;
  a1[14] = a5;
  a1[16] = Abs_020a7c54(a4 - a2);
  a1[17] = Abs_020a7c54(a5 - a3);
  a1[15] = 0;
  a1[24] = a6;
  return a6;
}
