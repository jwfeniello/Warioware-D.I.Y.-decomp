/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SVC_WaitByLoop target_02094bdc
#define TerminateAndHalt target_0209bbe4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SVC_WaitByLoop();
extern int TerminateAndHalt();
extern int target_02229494();
extern int target_02229794();
extern int target_022297a8();
extern int target_02229808();
extern int target_02229820();
extern int target_02229f28();
extern int target_0222a3ec();
extern int target_0222de28();
extern int target_0222fcf4();
extern int target_0222fde8();
extern int target_0222fdec();
extern int target_02230114();
extern int target_02230208();
extern int target_0223020c();
extern int target_02230374();
extern int target_02230478();
extern int target_02230498();
extern int target_0223049c();
extern int target_02230584();
extern int target_0223d1e0();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_022434d0();
extern int target_02243cbc();

int ov030_0222fcb8_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x222fce0u);
  }
  return result;
}

int ov030_0222fce0_usa_call()
{
  int v0;
  int v1;

  v0 = target_0222fcf4();
  v1 = target_0222fde8(v0);
  return target_0222fdec(v1);
}

void ov030_0222fde8_usa_call(void)
{
}

int ov030_0222fe90_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x222feb0u);
}

int ov030_022300dc_usa_call()
{
  target_02230114();
  target_02229f28(30);
  target_02229494(0);
  target_0222a3ec(1);
  target_0223d1e0(11);
  return target_0222de28((int)0x2230194u);
}

int ov030_02230194_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x22301c8u);
}

int ov030_022301f8_usa_call()
{
  int v0;

  v0 = target_02230208();
  return target_0223020c(v0);
}

void ov030_02230208_usa_call(void)
{
}

void ov030_0223020c_usa_call(void)
{
}

int ov030_02230210_usa_call()
{
  target_022429e0(3, 0, 21, 8);
  return target_0222de28((int)0x2230238u);
}

int ov030_02230354_usa_call()
{
  target_02230374();
  target_02229f28(31);
  return target_0222de28((int)0x22303dcu);
}

u32 ov030_02230374_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    *(volatile u16 *)0x4001008u = ((v0 & ~3u) | 3u);
    u32 v2 = *(volatile u16 *)(0x4001008u + 2u);
    *(volatile u16 *)(0x4001008u + 2u) = ((v2 & ~3u) | 3u);
    u32 v4 = *(volatile u16 *)(0x4001008u - 0x1000u);
    *(volatile u16 *)(0x4001008u - 0x1000u) = ((v4 & ~3u) | 3u);
    u32 v6 = *(volatile u16 *)0x400000au;
    *(volatile u16 *)0x400000au = ((v6 & ~3u) | 3u);
    u32 v8 = *(volatile u16 *)(0x400000au + 2u);
    *(volatile u16 *)(0x400000au + 2u) = ((v8 & ~3u) | 3u);
    return ((v8 & ~3u) | 3u);
}

int ov030_022303dc_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2230410u);
}

int ov030_0223043c_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x2230464u);
  }
  return result;
}

int ov030_02230464_usa_call()
{
  int v0;
  int v1;

  v0 = target_02230478();
  v1 = target_02230498(v0);
  return target_0223049c(v1);
}

int ov030_02230478_usa_call()
{
  int result;

  result = target_02243cbc(1);
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_02230498_usa_call(void)
{
}

int ov030_0223049c_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d1e0(6);
    return target_0222de28((int)0x22304c4u);
  }
  return result;
}

int ov030_022304c4_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x22304e4u);
}

int ov030_022304e4_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_022429e0(3, 1, 63, 64);
    target_022429e0(3, 0, 63, 64);
    return target_0222de28((int)0x2230530u);
  }
  return result;
}

int ov030_02230530_usa_call()
{
  int result;
  int v1;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      v1 = SVC_WaitByLoop(0x1000000);
      return TerminateAndHalt(v1);
    }
  }
  return result;
}

int ov030_02230564_usa_call()
{
  target_02230584();
  target_02229f28(26);
  return target_0222de28((int)0x22305ecu);
}

u32 ov030_02230584_usa_call(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    *(volatile u16 *)0x4001008u = ((v0 & ~3u) | 3u);
    u32 v2 = *(volatile u16 *)(0x4001008u + 2u);
    *(volatile u16 *)(0x4001008u + 2u) = ((v2 & ~3u) | 3u);
    u32 v4 = *(volatile u16 *)(0x4001008u - 0x1000u);
    *(volatile u16 *)(0x4001008u - 0x1000u) = ((v4 & ~3u) | 3u);
    u32 v6 = *(volatile u16 *)0x400000au;
    *(volatile u16 *)0x400000au = ((v6 & ~3u) | 3u);
    u32 v8 = *(volatile u16 *)(0x400000au + 2u);
    *(volatile u16 *)(0x400000au + 2u) = ((v8 & ~3u) | 3u);
    return ((v8 & ~3u) | 3u);
}

int ov030_022305ec_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2230620u);
}
