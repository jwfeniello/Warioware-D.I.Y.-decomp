typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern "C" {
extern const u8 target_020b802c[];
extern const s16 target_020b805c[];
extern const s16 target_020b8086[];
void target_0202d44c(void *, void *);
void target_020ab428(void *);
void target_02041740(void *, void *, int, int, int, int, int, int, int);

void main_020416b0_usa_Function(u8 *obj, void *src, int flag) {
  if (flag)
    target_0202d44c(src, obj + 0x1d4);
  else
    target_020ab428(obj + 0x1d4);
  s32 i = *(s32 *)(obj + 0x1c8);
  target_02041740(obj, obj + 0x1d4, target_020b805c[i], target_020b8086[i], 0x10, 3,
                  target_020b802c[i], 0x3b, 0x24c - 0x3b);
}
}
