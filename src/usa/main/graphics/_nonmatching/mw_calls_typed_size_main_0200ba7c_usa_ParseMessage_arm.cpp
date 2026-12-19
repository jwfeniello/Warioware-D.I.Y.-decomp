/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseMessage main_0200ba7c_usa_ParseMessage
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct MsgOut {
  u16 type;
  u16 pad;
  int a;
  int b;
  int c;
  int d;
  u8 pad2[0x10];
  u8 flag;
};

struct MsgCtx {
  u8 pad[0x10];
  u8 *cursor;
  u8 pad2[8];
  int state;
  MsgOut *out;
};

#define U16AT(p, i) ((u16)((p)[i] | ((p)[(i) + 1] << 8)))

/* The tag callback of the message window and the tutorial balloon: moves the
 * text past the tag and decodes it. Group 1 is a command: its kind (the
 * BalloonTag numbers) and up to four arguments go to the MenuMessageCommand
 * the caller gave, with `flag` (its `more`) set for the kinds that take no
 * time, so that reading goes on in the same frame. Group 0xFF sets the text
 * colour: 8 to 12 for colour codes 0 to 4. */
extern "C" void ParseMessage(int kind, MsgCtx *ctx) {
  if (kind != 0x1a)
    return;
  u8 *p = ctx->cursor;
  ctx->cursor = p + p[0] - 1;
  u8 tag = p[1];
  if (tag == 1) {
    MsgOut *o = ctx->out;
    if (o == 0)
      return;
    u16 t = U16AT(p, 2);
    o->type = t;
    o->flag = 0;
    switch (t) {
    case 2:
      o->a = U16AT(p, 4);
      break;
    case 3:
    case 7:
    case 14:
      o->a = p[4];
      o->flag = 1;
      break;
    case 4:
      o->flag = 1;
      break;
    case 5:
      o->a = p[4];
      o->flag = 1;
      break;
    case 6:
    case 10:
    case 12:
    case 15:
      o->a = U16AT(p, 4);
      o->b = U16AT(p, 6);
      o->c = U16AT(p, 8);
      break;
    case 8:
    case 9:
    case 11:
    case 13:
      o->a = p[4];
      break;
    case 16:
    case 17:
      o->a = p[4];
      o->flag = 1;
      break;
    case 19:
      o->a = p[4];
      o->b = p[5];
      o->c = p[6];
      o->flag = 1;
      break;
    case 20:
      o->a = p[4];
      o->b = U16AT(p, 5);
      o->c = U16AT(p, 7);
      o->d = U16AT(p, 9);
      o->flag = 1;
      break;
    case 21:
      o->a = p[4];
      o->b = p[5];
      o->flag = 1;
      break;
    case 22:
      o->a = U16AT(p, 4);
      o->flag = 1;
      break;
    case 23:
      o->a = p[4];
      o->flag = 1;
      break;
    }
  } else if (tag == 0xff) {
    if (p[2] != 0)
      return;
    switch (p[4]) {
    case 0: ctx->state = 8; break;
    case 1: ctx->state = 9; break;
    case 2: ctx->state = 10; break;
    case 3: ctx->state = 11; break;
    case 4: ctx->state = 12; break;
    }
  }
}
