typedef unsigned char u8;
struct PaletteList {
  int index[22];
};
extern "C" {
extern const PaletteList target_021ed4c4;
extern u8 target_021a0a6c[], target_021f2404[], target_021a0ad0[],
    target_021a2760[];
int target_021de4e0(int), target_02007eb0(int), target_02009c9c(int);
void target_02007a08(u8 *, int, u8 *, int, int),
    target_02007a6c(u8 *, u8 *, int, int, int), target_02008e20(u8 *, int),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_02009578(u8 *, int, int, int, int, int),
    target_020429c0(u8 *, int, int, int, int, int),
    target_020429ec(u8 *, int, int, int, int, int),
    target_02041598(u8 *, u8 *, u8 *, int, int, int, int, int, int, int),
    target_02011960(u8 *, int, int),
    target_02041740(u8 *, u8 *, int, int, int, int, int, int, int),
    target_020087c8(int, u8 *, u8 *, int, int);
u8 *target_0200c3cc(u8 *, int), *target_02042ad0(u8 *);
}

extern "C" void ov002_021de5a8_usa_DrawMenuEntryPreview(u8 *s, int entry) {
  PaletteList list = target_021ed4c4;
  int index = list.index[entry];
  int kind;
  int special = (entry >= 9 && entry <= 17);
  if (special)
    kind = 0;
  else if (target_021de4e0(entry))
    kind = 1;
  else
    kind = 2;
  int paletteIndex = target_02007eb0(36);
  int pal = paletteIndex * 12;
  target_02007a08(target_021a0a6c + pal, 160, *(u8 **)(s + 0x2e8), 0, 32);
  target_02007a6c(target_021a0a6c + pal, target_021f2404, 224, index << 5, 32);
  int layerIndex = target_02009c9c(*(int *)(s + 216));
  int layer = layerIndex * 20;
  target_02008e20(target_021a0ad0 + layer, 0);
  target_0200906c(target_021a0ad0 + layer, 0, 0, 23, 15, s + 392, 0, 0);
  target_02009578(target_021a0ad0 + layer, 0, 0, 23, 15, 7);
  target_020429c0(s, 32, 16, 19, 9, 7);
  target_020429ec(s, 12, 89, 21, 3, 5);
  if (*(u8 **)(s + 544))
    target_02041598(s, *(u8 **)(s + 544),
                    target_0200c3cc(target_021a2760, entry + 0x60016), 20, 2,
                    14, 0, 0, 0, 0);
  if (*(u8 **)(s + 548))
    target_02011960(*(u8 **)(s + 548), kind, 0);
  target_02041740(s, target_0200c3cc(target_021a2760, entry + 0x50046), 12, 89,
                  21, 3, 2, 80, 1041);
  u8 *data = *(u8 **)(s + 704);
  int bank = *(int *)(s + 216);
  target_020087c8(bank, data + entry * 5472, target_02042ad0(s), 5472, 0);
}
