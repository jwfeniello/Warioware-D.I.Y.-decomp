typedef unsigned char u8;
struct Bounds {
  int id, palette, layer;
  short left, top, right, bottom;
};
extern "C" {
extern int target_021a2c94, target_021a2bc4, target_021a2b8c, target_021a2c84,
    target_021a2bc0, target_021a2bcc, target_021a2c8c, target_021a2c88,
    target_021a2bbc, target_020c0b68, target_020c0b6c;
extern u8 target_021a2b63, *target_021cb850;
Bounds *target_021e1a48(u8 *);
void target_02002298(void *, int),
    target_0202cfec(u8 *, int, int, int, int, int, int, int),
    target_0202ed64(u8 *, int);
int target_0202d284(int, int), target_02030b08(u8 *, int);
}

extern "C" void ov015_021e0330_usa_OpenBoundedSceneEditor(u8 *s) {
  target_02002298(*(void **)(s + 16), 11);
  Bounds *p = target_021e1a48(s);
  if (p->id >= 0)
    target_021a2c94 = 4;
  else
    target_021a2c94 = 3;
  target_021a2bc4 = p->left / 8;
  target_021a2b8c = p->top / 8;
  target_021a2c84 = p->right / 8;
  target_021a2bc0 = p->bottom / 8;
  target_021a2b63 = 0;
  target_021a2bcc = p->id;
  target_021a2c8c = p->palette;
  target_021a2c88 = p->layer;
  target_021a2bbc = target_020c0b68 + (*(int *)(s + 0x21aa0) * 5 + 0x340006);
  target_020c0b6c = target_0202d284(0, *(int *)(s + 0x21aa0));
  if (!target_02030b08(target_021cb850, target_020c0b68)) {
    target_0202cfec(target_021cb850, p->id, p->palette, p->layer, p->left,
                    p->top, p->right, p->bottom);
    target_0202ed64(target_021cb850, target_020c0b68);
  }
}