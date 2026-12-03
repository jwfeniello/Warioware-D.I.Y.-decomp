typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[];
extern const u8 target_021ea6dc[];
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov004_021e33e0_usa_LoadMenuTextCollections(u8 *s) {
  int id, i;
  {
    for (id = 524682, i = 0; id <= 524686; id += 2, ++i) {
      ((u8 **)(s + 9428))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524683, i = 0; id <= 524687; id += 2, ++i) {
      ((u8 **)(s + 9416))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524658, i = 0; id <= 524663; id += 1, ++i) {
      ((u8 **)(s + 9440))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524664, i = 0; id <= 524671; id += 1, ++i) {
      ((u8 **)(s + 9464))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524672, i = 0; id <= 524679; id += 1, ++i) {
      ((u8 **)(s + 9496))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524321, i = 0; id <= 524350; id += 1, ++i) {
      ((u8 **)(s + 9528))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524289, i = 0; id <= 524318; id += 1, ++i) {
      ((u8 **)(s + 9592))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524551, i = 0; id <= 524582; id += 1, ++i) {
      ((u8 **)(s + 9656))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524519, i = 0; id <= 524550; id += 1, ++i) {
      ((u8 **)(s + 9784))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524383, i = 0; id <= 524414; id += 1, ++i) {
      ((u8 **)(s + 9912))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524351, i = 0; id <= 524382; id += 1, ++i) {
      ((u8 **)(s + 10040))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    i = 0;
    int group = 0;
    for (id = 0x8007f; id <= 0x800e1; ++id) {
      ((u8 * (*)[5])(s + 0x27b8))[group][i] =
          target_0200c3cc(target_021a2760, id);
      ++i;
      if (i >= target_021ea6dc[group]) {
        i = 0;
        ++group;
      }
    }
  }
  {
    for (id = 524615, i = 0; id <= 524646; id += 1, ++i) {
      ((u8 **)(s + 10808))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
  {
    for (id = 524583, i = 0; id <= 524614; id += 1, ++i) {
      ((u8 **)(s + 10936))[i] = target_0200c3cc(target_021a2760, id);
    }
  }
}
