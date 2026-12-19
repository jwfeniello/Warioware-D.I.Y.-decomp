/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecordErrorCode target_0204ffe8
#define DisableIrqFiq target_02094b98
#define SetIrqFiqDisableBits target_02094bac
#define gsimalloc target_020511fc
#define gsifree target_0205122c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int RecordErrorCode();
extern int target_02050b58();
extern int gsimalloc();
extern int gsifree();
extern int target_0207a5f4();
extern int target_0207a6a8();
extern int target_0207a75c();
extern int target_0207a804();
extern int target_0207a810();
extern int target_0207a81c();
extern int DisableIrqFiq();
extern int SetIrqFiqDisableBits();

int main_02050000_usa_call()
{
  int v0;

  v0 = target_0207a5f4();
  return RecordErrorCode(v0, -1);
}

int main_02050014_usa_call()
{
  int v0;

  v0 = target_0207a810();
  return RecordErrorCode(v0, -1);
}

int main_02050028_usa_call()
{
  int v0;

  v0 = target_0207a804();
  return RecordErrorCode(v0, -1);
}

int main_020500e8_usa_call()
{
  int v0;

  v0 = target_0207a6a8();
  return RecordErrorCode(v0, -1);
}

int main_0205012c_usa_call()
{
  int v0;

  v0 = target_0207a75c();
  return RecordErrorCode(v0, -1);
}

int  main_020504d8_usa_call(int *a1)
{
  int v2;
  int v3;

  v2 = DisableIrqFiq();
  v3 = *a1 + 1;
  *a1 = v3;
  SetIrqFiqDisableBits(v2);
  return v3;
}

int  main_020504fc_usa_call(int *a1)
{
  int v2;
  int v3;

  v2 = DisableIrqFiq();
  v3 = *a1 - 1;
  *a1 = v3;
  SetIrqFiqDisableBits(v2);
  return v3;
}

void main_02050544_usa_call(void)
{
}

int  main_0205057c_usa_call(int a1, int *a2)
{
  int v3;
  int v5;

  v3 = target_0207a81c();
  if ( v3 == 0 )
    return -1;
  v5 = gsimalloc(8);
  if ( v5 == 0 )
    return -1;
  *(u32 *)(v5 + 4) = ***(u32 ***)(v3 + 12);
  *a2 = v5;
  return 0;
}

int  main_020505d0_usa_call(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 4);
  gsifree(a1);
  return v1;
}

void main_0205065c_usa_call(void)
{
}

void main_02050660_usa_call(void)
{
}

unsigned int main_02050ba4_usa_call()
{
  unsigned int result;

  result = target_02050b58(*(u32 *)0x20c415cu);
  *(u32 *)0x20c415cu = result;
  return result;
}

u32 * main_020510c4_usa_body(u32 *result, int a2, int a3, int a4)
{
  *result = a2;
  result[1] = a3;
  result[2] = a4;
  return result;
}

void main_020511dc_usa_call(void)
{
}

u32 main_02051608_usa(void)
{
    return 0x21ccbd0u;
}

int  main_02051d4c_usa_body(u32 *a1)
{
  while ( *a1 != 0 && a1[*a1] == 0 )
    --*a1;
  return 1;
}
