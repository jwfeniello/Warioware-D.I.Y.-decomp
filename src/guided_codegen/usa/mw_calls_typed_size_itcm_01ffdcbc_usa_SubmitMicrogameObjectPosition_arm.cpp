typedef unsigned char u8;
struct Renderer {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void position(int, int, int, int, int, int);
};
struct State {
  u8 hdr[8];
  int x, y;
  u8 tail[0x2a14 - 16];
};

extern "C" void itcm_01ffdcbc_usa_SubmitMicrogameObjectPosition(u8 *runtime,
                                                                int obj,
                                                                int arg2,
                                                                int arg3) {
  State *state = &((State *)(runtime + 0x50))[obj];
  int y, x, px, py, flipX, flipY;
  px = state->x + 0x10000000;
  py = state->y + 0x10000000;
  x = (short)(px / 4096 - 65536);
  y = (short)(py / 4096 - 65536);
  flipY = runtime[0x45];
  flipX = runtime[0x44];
  if (flipY)
    y = 128 - y;
  if (flipX)
    x = 192 - x;
  (*(Renderer **)(runtime + 4))
      ->position(obj, arg2, arg3, (short)x, (short)y, 0);
}
