/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Gdb_Printf target_0224b108
#define str_illegal_process_d target_02252618
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef void (*Callback)(int, int, int);
typedef void (*ResultCallback)(int, int *, int);

extern "C" {
extern u8 target_022568b0[];
extern u8 target_022568c0[];
extern const char *target_0225229c[];
extern const char target_022524e8[];
extern const char target_022524f8[];
extern const char target_02252524[];
extern const char target_02252544[];
extern const char target_02252570[];
extern const char target_02252588[];
extern const char target_022525b4[];
extern const char target_022525e0[];
extern const char target_022525f4[];
extern const char target_02252608[];
extern const char str_illegal_process_d[];
void Gdb_Printf(int line, const char *fmt, ...);
int target_0224bb54(int, int);
}

extern "C" void ov030_0224b248_usa_Function(int a0, int a1, int result,
                                            int a3, int *data, int extra) {
  u8 *g = target_022568b0;
  u8 *p = target_022568c0;
  if (I32(g, 4) != 2)
    return;
  int op = I32(g, 8);
  if (result != 0) {
    Gdb_Printf(0x453, target_022524e8, target_0225229c[op], result);
    I32(g, 0xc) = target_0224bb54(I32(g, 8), result);
    I32(g, 4) = 1;
    I32(g, 8) = 0;
    return;
  }
  I32(g, 0xc) = 1;
  switch (op) {
  case 2:
    **(s32 **)(p + 0xc) = data[0];
    Gdb_Printf(0x465, target_022524f8, target_0225229c[op], I32(p, 0),
                    I32(p, 8), **(s32 **)(p + 0xc));
    break;
  case 3:
    Gdb_Printf(0x46e, target_02252524, target_0225229c[op], I32(p, 0),
                    I32(p, 4));
    break;
  case 4:
    Gdb_Printf(0x478, target_02252544, target_0225229c[op], I32(p, 0),
                    I32(p, 4), I32(p, 0xc));
    break;
  case 7:
    Gdb_Printf(0x481, target_02252570, target_0225229c[op], data[0]);
    ((Callback)I32(g, 0x1c))(data[0], data[1], extra);
    break;
  case 8:
    **(s32 **)(p + 4) = data[0];
    **(s32 **)(p + 8) = data[1];
    Gdb_Printf(0x48e, target_02252588, target_0225229c[op], I32(p, 0),
                    **(s32 **)(p + 4), **(s32 **)(p + 8));
    break;
  case 9:
    Gdb_Printf(0x497, target_02252570, target_0225229c[op], data[0]);
    ((Callback)I32(g, 0x24))(data[0], data[1], extra);
    break;
  case 10:
    Gdb_Printf(0x4a2, target_022525b4, target_0225229c[op], I32(p, 0),
                    I32(p, 4), (int)p[8]);
    break;
  case 11:
    Gdb_Printf(0x4ab, target_02252570, target_0225229c[op], data[0]);
    ((Callback)I32(g, 0x40))(data[0], data[1], extra);
    break;
  case 12:
    if (data[0] != 0) {
      Gdb_Printf(0x4b4, target_022525e0, target_0225229c[op]);
      ((ResultCallback)I32(p, 0x10))(1, data, extra);
    } else {
      Gdb_Printf(0x4b7, target_022525f4, target_0225229c[op]);
      ((ResultCallback)I32(p, 0x10))(0, 0, extra);
    }
    break;
  case 13:
    **(s32 **)(p + 0xc) = data[0];
    Gdb_Printf(0x4c0, target_02252608, target_0225229c[op],
                    **(s32 **)(p + 0xc));
    break;
  default:
    Gdb_Printf(0x4c6, str_illegal_process_d);
    break;
  }
  I32(g, 4) = 1;
  I32(g, 8) = 0;
}
