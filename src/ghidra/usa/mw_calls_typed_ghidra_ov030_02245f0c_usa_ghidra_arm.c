
typedef int s32;
typedef unsigned char u8;

typedef int bool;
extern s32 target_02245e6c();
extern u8 target_0225586c[];

void ov030_02245f0c_usa_ghidra(void)

{
  if ((*(s32 *)target_0225586c) == 0) {
    return;
  }
  do {
    target_02245e6c(*(int *)((*(s32 *)target_0225586c) + 8));
  } while ((*(s32 *)target_0225586c) != 0);
  return;
}

