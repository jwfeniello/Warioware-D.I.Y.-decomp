#pragma once
typedef unsigned char u8;
struct ScriptValue {
  unsigned kind;
  union {
    int integer;
    short half;
    signed char character;
    u8 byte;
  } data;
};
struct ScriptCommand {
  int operation;
  ScriptValue operands[8];
};
extern "C" {
extern ScriptCommand target_021cc998;
ScriptValue *target_02048db8(u8 *, unsigned);
extern u8 target_021cc990[], target_020c0544[];
u8 target_0204c52c(u8 *, u8 *, const void *);
u8 target_0204c6d4(u8 *, u8 *, const void *);
int target_0204ce94(u8 *, int *, const void *);
void target_02034f04(u8 *, int, int);
u8 *target_020b6384(u8 *, const void *, const void *, int);
}
