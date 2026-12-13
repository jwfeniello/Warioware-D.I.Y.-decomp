/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessWdsInfo ov030_0220f920_usa_ProcessWdsInfo
#define MemCopyAsm target_020956d8
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
struct Globals {
  u8 *state, *context;
  int step;
};
extern "C" {
extern Globals target_02252738;
extern char target_0220fd04[], target_0220fd18[], target_0220fd2c[],
    target_0220fd40[], target_0220fd54[];
int target_0220f598(void *, char *, int, int), target_0220f670(char *),
    target_0220f738(char *), target_0220f80c(void *), target_0220fcd0(void *),
    target_0220f630(char *);
u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
void MemCopyAsm(void *, void *, int);
}
extern "C" int ProcessWdsInfo() {
  int i;
  u16 best;
  int result;
  int off;
  if (!target_02252738.context || !target_02252738.state)
    return 3;
  result = 1;
  switch (target_02252738.step) {
  case 0:
    target_02252738.step = 1;
    if (target_0220f598(target_02252738.context, target_0220fd04, 0,
                        *(int *)(target_02252738.state + 0x790)))
      target_02252738.step = 11;
    break;
  case 2:
    target_02252738.step = 3;
    if (!target_0220f670(target_0220fd18)) {
      if (!*(u64 *)(target_02252738.state + 4))
        *(u64 *)(target_02252738.state + 4) = OS_GetTick();
    } else
      target_02252738.step = 10;
    break;
  case 4:
    if (UnsignedLongLongDivide(
            (OS_GetTick() - *(u64 *)(target_02252738.state + 4)) << 6,
            0x82ea) < 3000)
      target_02252738.step = 2;
    else
      target_02252738.step = 5;
    break;
  case 5:
    target_02252738.step = 6;
    if (target_0220f738(target_0220fd2c))
      target_02252738.step = 10;
    break;
  case 7: {
    if (target_0220f80c(target_02252738.state + 12))
      target_02252738.step = 10;
    i = 0;
    best = 0;
    (*(int *)(target_02252738.state + 0x78c)) = -1;
    for (; i < 16; i++) {
      off = i * 120;
      if (*(int *)(target_02252738.state + off + 12) &&
          ((target_02252738.state + off)[0x78] & 2) &&
          (target_02252738.state + off)[0x77] <= 3 &&
          target_0220fcd0(target_02252738.state + 0x32 + off) &&
          *(u16 *)(target_02252738.state + off + 16) >= best) {
        (*(int *)(target_02252738.state + 0x78c)) = i;
        best = *(u16 *)(target_02252738.state + off + 16);
      }
    }
    target_02252738.step = 8;
    if (target_0220f630(target_0220fd40))
      target_02252738.step = 11;
    break;
  }
  case 9:
    if ((*(int *)(target_02252738.state + 0x78c)) < 0) {
      target_02252738.step = 11;
      break;
    }
    MemCopyAsm(target_02252738.state + 0x12 +
                        (*(int *)(target_02252738.state + 0x78c)) * 120,
                    (*(u8 **)target_02252738.state), 32);
    MemCopyAsm(target_02252738.state + 0x56 +
                        (*(int *)(target_02252738.state + 0x78c)) * 120,
                    (*(u8 **)target_02252738.state) + 32, 32);
    *(int *)((*(u8 **)target_02252738.state) + 0x40) =
        (target_02252738.state +
         (*(int *)(target_02252738.state + 0x78c)) * 120)[0x77];
    MemCopyAsm(target_02252738.state + 0x32 +
                        (*(int *)(target_02252738.state + 0x78c)) * 120,
                    (*(u8 **)target_02252738.state) + 0x44, 10);
    result = 2;
    break;
  case 10:
    target_02252738.step = 8;
    if (target_0220f630(target_0220fd54))
      target_02252738.step = 11;
    break;
  case 11:
    result = 3;
    break;
  }
  return result;
}
