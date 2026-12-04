typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)(void *);
extern "C" {
extern Callback target_020c050c[], target_020bfc00;
extern int target_020c0808[];
void target_0200fe84(u8 *);
}

extern "C" u8 *main_02011bc0_usa_InitCallbackWidget(u8 *self) {
  target_0200fe84(self);
  *(int **)self = target_020c0808;
  *(short *)(self + 0xd6) = 0;
  const Callback &empty = target_020bfc00;
  *(short *)(self + 0xd8) = 0;
  self[0xda] = 0;
  self[0xdb] = 0;
  *(int *)(self + 0xdc) = 0;
  *(Callback *)(self + 0xe0) = empty;
  *(u8 **)(self + 0x58) = self;
  *(Callback *)(self + 0x6c) = target_020c050c[4];
  *(Callback *)(self + 0x7c) = target_020c050c[3];
  *(Callback *)(self + 0x74) = target_020c050c[6];
  volatile Callback saved = empty;
  self[0x20] |= 64;
  return self;
}