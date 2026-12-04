typedef unsigned char u8;
struct ObjectState {
  u8 pad[8];
  int x, y, offsetX, offsetY, mode, unused, parent;
};
extern "C" {
void target_01ffd420(u8 *, int, u8 *), target_020b68d0(void *, int);
}

extern "C" void itcm_01ffd420_usa_UpdateAttachedObjectPositions(u8 *runtime,
                                                                int parent,
                                                                u8 *visited) {
  int i;
  if (visited)
    visited[parent] = 1;
  for (i = 0; i < 15; ++i) {
    if (visited && visited[i])
      continue;
    if (i == parent)
      continue;
    u8 *child = runtime + i * 0x2a14;
    u8 *source = runtime + parent * 0x2a14;
    if (!child[0x50])
      continue;
    switch (*(int *)(child + 0x68)) {
    case 1:
      break;
    default:
      continue;
    }
    if (parent != *(int *)(child + 0x70))
      continue;
    *(int *)(child + 0x58) = *(int *)(source + 0x58) + *(int *)(child + 0x60);
    *(int *)(child + 0x5c) = *(int *)(source + 0x5c) + *(int *)(child + 0x64);
    if (visited)
      target_01ffd420(runtime, i, visited);
    else {
      u8 seen[15];
      target_020b68d0(seen, 15);
      seen[parent] = 1;
      target_01ffd420(runtime, i, seen);
    }
  }
}
