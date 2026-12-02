typedef unsigned char u8;
typedef unsigned long long u64;
struct Buffer {
  u8 *base, *pos, *end;
  int capacity;
};
extern "C" {
extern u8 target_02211d58[], target_0224f488[];
extern int target_021cdb94;
void target_02211504(u8 *);
int target_0221155c(u8 *);
void target_0207dff0();
void target_0209561c(u8 *, int, int);
void target_0207fee0(u8 *, int);
void target_02082be8(int);
void target_0207df90(int, int, int);
int target_0207e12c();
void target_0207e024();
void target_0207df4c();
int target_020ab40c(u8 *);
int target_0207e858(u8 *, int);
void target_0207e960();
int target_0221148c(u8 *);
u64 target_02094654();
int target_0207e8f0();
u8 *target_0207e350(int *);
void target_020956d8(u8 *, u8 *, int);
void target_02093be4(u8 *);
void target_02093c68(u8 *);
int target_02211570(u8 *);
void target_0207e444(unsigned);
u64 target_020b3f00(u64, u64);
void target_0207e1bc();
void target_0207e1f8();
}
extern "C" void ov030_02211658_usa_HttpThread(u8 *s) {
  u8 *socket = s + 0x1138, *ssl = s + 0x119c;
  Buffer *buf = (Buffer *)(s + 0x1a08);
  int timeout = (*(int *)(s + 0x101c));
  int headers = 0;
  if (timeout <= 0)
    timeout = 60000;
  target_02211504(s);
  int addr = target_0221155c(s);
  if (!addr) {
    (*(int *)(s + 0x1020)) = 2;
    return;
  }
  (*(int *)(s + 0x112c)) = addr;
  target_0207dff0();
  if ((*(int *)(s + 0x1130)) == 1) {
    target_0209561c(ssl, 0, 0x830);
    *(u8 **)(ssl + 0x810) = target_02211d58;
    *(int *)(ssl + 0x800) = (*(int *)(s + 0x1124));
    *(u8 **)(socket + 12) = ssl;
    target_0207fee0(target_0224f488, 12);
    target_02082be8(1);
  }
  target_0207df90(0, *(unsigned short *)(s + 0x1134), addr);
  if (target_0207e12c()) {
    (*(int *)(s + 0x1020)) = 3;
    target_0207e024();
    target_0207df4c();
    return;
  }
  u8 *send = *(u8 **)(s + 0x19f8);
  int count = target_0207e858(send, target_020ab40c(send));
  if (count <= 0) {
    (*(int *)(s + 0x1020)) = 5;
    goto fail;
  }
  target_0207e960();
  if (!target_0221148c(s)) {
    (*(int *)(s + 0x1020)) = 7;
    goto fail;
  }
  {
    buf->pos = buf->base;
    buf->end = buf->base + buf->capacity;
    u64 tick = target_02094654();
    for (;;) {
      if (!target_021cdb94) {
        (*(int *)(s + 0x1020)) = 5;
        goto fail;
      }
      count = target_0207e8f0();
      if (count < 0)
        break;
      if (count > 0) {
        tick = target_02094654();
        u8 *data = target_0207e350(&count);
        if (!data)
          break;
        int length = count, remaining = buf->end - 1 - buf->pos;
        if (length >= remaining)
          length = remaining;
        target_020956d8(data, buf->pos, length);
        buf->pos += length;
        *buf->pos = 0;
        if (headers == 1) {
          target_02093be4(s + 0x1a18);
          (*(int *)(s + 0x1a34)) += length;
          target_02093c68(s + 0x1a18);
        } else
          headers = target_02211570(s);
        if ((unsigned)count > (unsigned)length) {
          target_0207e444(count);
          break;
        }
        target_0207e444(length);
      }
      if ((*(int *)(s + 0x1a30)) >= 0 &&
          (*(int *)(s + 0x1a34)) >= (*(int *)(s + 0x1a30)))
        break;
      if (target_020b3f00((target_02094654() - tick) << 6, 0x82ea) >
          (u64)timeout) {
        (*(int *)(s + 0x1020)) = 6;
        goto fail;
      }
      if (!target_0221148c(s)) {
        (*(int *)(s + 0x1020)) = 7;
        goto fail;
      }
    }
  }
  target_0207e1bc();
  target_0207e1f8();
  target_0207e024();
  target_0207df4c();
  (*(int *)(s + 0x1020)) = 8;
  return;
fail:
  target_0207e1bc();
  target_0207e1f8();
  target_0207e024();
  target_0207df4c();
}
