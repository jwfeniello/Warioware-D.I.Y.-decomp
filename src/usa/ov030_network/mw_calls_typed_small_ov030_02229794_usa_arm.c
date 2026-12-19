/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataB target_02091b44
#define DC_FlushRange target_02093e28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LoadBgScreenDataB();
extern int DC_FlushRange();
extern int target_0222a058();
extern int target_0222a254();
extern int target_0222a320();
extern int target_0222ac74();
extern int target_0222ae5c();
extern int target_0222b1a4();
extern int target_0222b3fc();
extern int target_0222b8a8();
extern int target_0222e01c();
extern int target_0223c5d8();
extern int target_0223d1e0();
extern int target_02242388();
extern int target_02242ec8();
extern int target_022432e8();
extern int target_02243454();
extern int target_022438b4();
extern int target_022438d8();
extern int target_02244c20();
extern int target_02244c28();

u32 ov030_02229794_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    u32 v1 = *(volatile s8 *)(v0 + 0x16u);
    return v1;
}

void ov030_022297c8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x16u) = arg0;
}

u32 ov030_02229808_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x18u) = 0u;
    return v0;
}

u32 ov030_02229820_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x18u) = 1u;
    return v0;
}

u32 ov030_02229ce0_usa(void)
{
    *(volatile u8 *)0x225566cu = 0u;
    return 0x225566cu;
}

int  ov030_02229f28_usa_call(int a1)
{
  int v2;
  int v3;
  int v4;

  v2 = target_02242ec8(0, 0);
  v3 = target_0222e01c(*(u32 *)0x22556f8u, a1);
  v4 = target_0222a058();
  target_022432e8(v2, 13, 40, 230, 112, 2, v4, v3);
  return target_02243454(v2);
}

int ov030_0222a070_usa_call()
{
  int result;

  result = target_022438b4(16, 4);
  *(u32 *)0x22556b0u = result;
  return result;
}

int ov030_0222a090_usa_call()
{
  target_0222a254();
  return target_022438d8(0x22556b0u);
}

int ov030_0222a37c_usa_call()
{
  int v0;

  v0 = target_0223c5d8();
  return target_0222a320(*(unsigned char *)(v0 + 244) + 5);
}

int ov030_0222a394_usa_call()
{
  int v0;

  v0 = target_0223c5d8();
  return target_0222a320(*(unsigned char *)(v0 + 244) + 2);
}

int  ov030_0222a3ac_usa_call(int a1)
{
  DC_FlushRange(*(u32 *)0x22556b4u, 192);
  LoadBgScreenDataB(*(u32 *)0x22556b4u, 0, 192);
  return target_02244c28(1, a1);
}

int ov030_0222a8f4_usa_call()
{
  target_02242388(*(u32 *)(*(u32 *)0x22556bcu + 276));
  return target_02244c20(*(u32 *)(*(u32 *)0x22556bcu + 280), 0x222bf08u);
}

u32 ov030_0222a928_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    u32 v1 = *(volatile u8 *)(v0 + 0x11cu);
    return v1;
}

void ov030_0222a93c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    *(volatile u8 *)(v0 + 0x123u) = arg0;
}

void ov030_0222a950_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    *(volatile u8 *)(v0 + 0x124u) = arg0;
}

int ov030_0222ac5c_usa_call()
{
  int v0;
  int v1;
  int v2;

  v0 = target_0222ac74();
  v1 = target_0222ae5c(v0);
  v2 = target_0222b1a4(v1);
  return target_0222b3fc(v2);
}

int ov030_0222b144_usa_call()
{
  int v0;

  if ( *(u8 *)(*(u32 *)0x22556bcu + 285) == 2 )
    v0 = 0;
  else
    v0 = 2;
  target_0222b8a8(v0);
  return target_0223d1e0(1);
}

int ov030_0222b174_usa_call()
{
  target_0222b8a8(*(unsigned char *)(*(u32 *)0x22556bcu + 285) != 1);
  return target_0223d1e0(1);
}
