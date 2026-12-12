/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordCoordinates main_02042520_usa_SetRecordCoordinates
/* NAMES END */
typedef signed short s16;
typedef unsigned char u8;
struct Result {
  u8 pad[0x14];
  s16 x, y;
};
struct Context {
  u8 pad[0x1c8];
  int index;
};
extern const s16 target_020b8092[], target_020b8080[];
void SetRecordCoordinates(struct Context *context, int slot,
                                            struct Result *result) {
  if (!result)
    return;
  if (slot < 0)
    return;
  if (slot >= 15)
    return;
  int index = context->index;
  s16 x = target_020b8092[index] + 4 * slot;
  s16 y = target_020b8080[index];
  result->x = x;
  result->y = y;
}
