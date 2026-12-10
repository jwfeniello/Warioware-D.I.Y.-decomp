// Moves every object attached to `parent` along with it, then the objects
// attached to those. `visited` guards against attachment loops.
#include "wwdiy/microgame.h"

#define UpdateAttachedObjectPositions target_01ffd420
#define MemClear target_020b68d0
extern "C" {
void UpdateAttachedObjectPositions(MicrogameRuntime *, int, u8 *),
    MemClear(void *, int);
}

extern "C" void itcm_01ffd420_usa_UpdateAttachedObjectPositions(MicrogameRuntime *runtime,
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
    if (!runtime->objects[i].active)
      continue;
    switch (runtime->objects[i].motion) {
    case MOTION_ATTACHED:
      break;
    default:
      continue;
    }
    if (parent != runtime->objects[i].parent)
      continue;
    runtime->objects[i].x = runtime->objects[parent].x + runtime->objects[i].offsetX;
    runtime->objects[i].y = runtime->objects[parent].y + runtime->objects[i].offsetY;
    if (visited)
      UpdateAttachedObjectPositions(runtime, i, visited);
    else {
      u8 seen[15];
      MemClear(seen, 15);
      seen[parent] = 1;
      UpdateAttachedObjectPositions(runtime, i, seen);
    }
  }
}
