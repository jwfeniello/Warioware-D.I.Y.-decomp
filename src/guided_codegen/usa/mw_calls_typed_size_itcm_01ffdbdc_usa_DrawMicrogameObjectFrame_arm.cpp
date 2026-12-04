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
  virtual void render(int, int, int, int, int, int);
};

extern "C" void itcm_01ffdbdc_usa_DrawMicrogameObjectFrame(u8 *s, int obj) {
  u8 *state = s + obj * 0x2a14;
  if (state[0x50]) {
    int anim, frame, sw, y, x, px, py;
    anim = *(int *)(state + 0xa4);
    frame = *(int *)(state + 0xb0);
    sw = state[0x53];
    px = *(int *)(state + 0x58) + 0x10000000;
    py = *(int *)(state + 0x5c) + 0x10000000;
    x = (short)(px / 4096 - 65536);
    y = (short)(py / 4096 - 65536);
    if (s[0x45])
      y = 128 - y;
    if (s[0x44])
      x = 192 - x;
    (*(Renderer **)(s + 4))->render(obj, anim, frame, (short)x, (short)y, sw);
  } else {
    (*(Renderer **)(s + 4))->render(obj, -1, 0, 0, 0, 0);
  }
}
