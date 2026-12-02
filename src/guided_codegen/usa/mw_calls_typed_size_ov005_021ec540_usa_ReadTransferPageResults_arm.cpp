#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021ff748(u8 *, u8),
    target_021ff5e0(u8 *, int, u8 *, int);
u8 *target_021fc8ec(u8 *, int);
}
struct Field {
  u8 *name;
  int type;
  union {
    int number;
    u8 *data;
  };
  int size;
};
extern "C" {
extern u8 *target_021a2b90;
extern u8 target_02203b20[], target_02203b28[], target_02203b38[],
    target_02203b44[], target_02203b68[], target_02203b50[], target_02203b8c[],
    target_02203be0[], target_02203b9c[];
int target_020ab570(u8 *, u8 *), target_0202da58(u8 *),
    target_0202d95c(u8 *, u8 *);
void target_020956d8(u8 *, u8 *, int);
}
extern "C" u8 target_02203b30[];

extern "C" void
ov005_021ec540_usa_ReadTransferPageResults(int count, Field **rows, u8 *s) {
  for (int i = 0; i < count; i++) {
    Field *row = rows[i];
    int seen = 0, id = -1, a = -1, b = -1, slot = -1;
    for (int j = 0; j < 10; j++) {
      u8 *name = row[j].name;
      if (!target_020ab570(name, target_02203b30)) {
        id = row[j].number;
        seen = 1;
      } else if (!target_020ab570(name, target_02203b20))
        a = row[j].number;
      else if (!target_020ab570(name, target_02203b28))
        b = row[j].number;
    }
    if (!seen)
      continue;
    if (a < 0 || b < 0 || a >= 3 || b >= 2)
      continue;
    for (unsigned k = 0; k < *(unsigned *)(target_021a2b90 + 0x10f4); k++) {
      if (id == *(int *)((target_021a2b90 + k * 4) + 0xf64)) {
        slot = *(int *)((target_021a2b90 + k * 4) + 0x102c);
        break;
      }
    }
    if (slot < 0)
      continue;
    u8 *target = target_021a2b90 + 0x10f8 + slot * 168 + a * 56 + b * 28;
    target[0] = 1;
    for (int j = 0; j < 10; j++) {
      u8 *name = row[j].name;
      if (!target_020ab570(name, target_02203b38))
        *(int *)(target + 4) = row[j].number;
      else if (!target_020ab570(name, target_02203b44))
        *(int *)(target + 8) = row[j].number;
      else if (!target_020ab570(name, target_02203b68))
        *(int *)(target + 16) = row[j].number;
      else if (!target_020ab570(name, target_02203b50))
        target_020956d8(
            row[j].data,
            target_021a2b90 + 0x31c8 + slot * 1536 + a * 512 + b * 256, 256);
      else if (!target_020ab570(name, target_02203b8c))
        *(int *)(target + 20) = row[j].number;
      else if (!target_020ab570(name, target_02203be0))
        *(int *)(target + 12) = row[j].number;
      else if (!target_020ab570(name, target_02203b9c))
        *(int *)(target + 24) = row[j].number;
    }
    u8 *data = target_021a2b90 + 0x31c8 + slot * 1536 + a * 512 + b * 256;
    if (!target_0202da58(data) || !target_0202d95c(data, s + 0x4ba80))
      *(int *)(target + 8) = 0;
  }
}
