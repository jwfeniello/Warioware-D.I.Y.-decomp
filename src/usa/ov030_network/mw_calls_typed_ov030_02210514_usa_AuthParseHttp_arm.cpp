/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AuthParseHttp ov030_02210514_usa_AuthParseHttp
#define ParseHttpResponse target_0221214c
/* NAMES END */
typedef unsigned char u8;
typedef u8 *(*Alloc)(char *, unsigned);
typedef void (*Free)(char *, u8 *, int);
extern "C" {
extern u8 target_02252744[], target_02252750[];
extern char target_0224f2dc[], target_0224f2ec[];
int ParseHttpResponse(void *, int);
int target_022106ec();
int target_02215780(u8 *, u8 *);
void target_022157d0(u8 *);
void target_0221573c(u8 *);
}
extern "C" int AuthParseHttp() {
  Alloc alloc = *(Alloc *)((*(u8 **)(target_02252744 + 8)) + 0x120c);
  Free release = *(Free *)((*(u8 **)(target_02252744 + 8)) + 0x1210);
  if (ParseHttpResponse(*(void **)((*(u8 **)(target_02252744 + 8)) + 0x1314),
                      0) != 1) {
    (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e84;
    return 14;
  }
  if (target_022106ec())
    return 14;
  int code = (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008));
  if (code < 0x4e84) {
    if (code == 0x4e22) {
      u8 *work = alloc(target_0224f2dc, 0x71f);
      if (!work) {
        (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e84;
        return 2;
      }
      if (target_02215780(target_02252750,
                          (u8 *)(((unsigned)work + 31) & ~31u)) != 1) {
        release(target_0224f2ec, work, 0);
        (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e84;
        return 15;
      }
      release(target_0224f2ec, work, 0);
    }
    return 21;
  }
  switch (code) {
  case 0x4e88:
    target_022157d0(target_02252750);
    (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e88;
    return 16;
  case 0x4e8c: {
    u8 *work = alloc(target_0224f2dc, 0x700);
    if (!work) {
      (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e8c;
      return 17;
    }
    target_0221573c((u8 *)(((unsigned)work + 31) & ~31u));
    release(target_0224f2ec, work, 0);
    (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e8c;
    return 17;
  }
  default:
    return 18;
  }
}
