/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_FriendInit ov030_0221908c_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_02252a08[];
extern void target_02244fd0();

void  DWCi_FriendInit(int *a1, int *a2, void *a3, int a4, int a5)
{
  int v5; 
  int v6; 
  int v7; 

  (*(u32 *)(target_02252a08 + 0xc)) = (int)a1;
  v5 = 0;
  *a1 = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 4) = a2;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 8) = 0;
  v6 = (*(u32 *)(target_02252a08 + 0xc));
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 12) = 0;
  *(u32 *)(v6 + 16) = 0;
  *(u32 *)(v6 + 20) = a5;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 24) = a4;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 28) = 0;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 29) = 0;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 30) = 0;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 31) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 32) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 36) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 40) = a3;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 44) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 48) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 52) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 56) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 60) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 64) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 68) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 72) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 76) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 80) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 84) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 88) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 92) = 0;
  if ( a5 > 0 )
  {
    v7 = 0;
    do
    {
      target_02244fd0((unsigned int *)(*(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 24) + v7), 0);
      ++v5;
      v7 += 12;
    }
    while ( v5 < a5 );
  }
}

