/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecvAuthMessageInfo ov030_0221a554_usa_RecvAuthMessageInfo
#define strcmp target_020ab570
/* NAMES END */
typedef unsigned char u8;
struct Friend {
  int data[3];
};
struct Control {
  int fields[5], count;
  Friend *list;
  u8 index, changed;
};
struct Globals {
  int pad[3];
  Control *state;
};
extern "C" {
extern Globals target_02252a08;
int target_02244edc(Friend *);
void *target_02218530();
void target_0224578c(void *, Friend *, char *);
int strcmp(char *, char *);
void target_02245758(Friend *, int);
void target_02244f24(Friend *);
int target_02244e10(Friend *);
void target_02244fa0(Friend *, int);
int target_02245634(void *, Friend *);
int target_02244e40(Friend *);
int target_02219dd0(Friend *, int, int);
void target_02244f70(Friend *, int);
void target_02219854(int);
}
extern "C" void RecvAuthMessageInfo(void *conn, u8 *msg) {
  int i, changed = 0, already = 0;
  char player[24];
  if (*(int *)msg)
    return;
  for (i = 0; i < target_02252a08.state->count; i++) {
    if (target_02244edc((&target_02252a08.state->list[i])) == 1) {
      target_0224578c(target_02218530(), (&target_02252a08.state->list[i]),
                      player);
      if (!strcmp(player, (char *)msg + 0x8e)) {
        target_02245758((&target_02252a08.state->list[i]), (*(int *)(msg + 4)));
        target_02244f24((&target_02252a08.state->list[i]));
        if (target_02244e10((&target_02252a08.state->list[i])))
          target_02244fa0((&target_02252a08.state->list[i]), 1);
        changed = 1;
      }
    } else if (target_02244edc((&target_02252a08.state->list[i])) == 3 ||
               target_02244edc((&target_02252a08.state->list[i])) == 2) {
      if ((*(int *)(msg + 4)) ==
          target_02245634(target_02218530(),
                          (&target_02252a08.state->list[i]))) {
        if (target_02244e40((&target_02252a08.state->list[i])) == 1) {
          already = 1;
        } else {
          target_02245758((&target_02252a08.state->list[i]),
                          (*(int *)(msg + 4)));
          target_02244f24((&target_02252a08.state->list[i]));
          if (target_02244e10((&target_02252a08.state->list[i])))
            target_02244fa0((&target_02252a08.state->list[i]), 1);
          changed = 1;
        }
      }
    }
  }
  if (changed) {
    int slot =
        target_02219dd0(target_02252a08.state->list,
                        target_02252a08.state->count, (*(int *)(msg + 4)));
    if (!already) {
      target_02244f70((&target_02252a08.state->list[slot]), 1);
      if (target_02244e10((&target_02252a08.state->list[slot])))
        target_02244fa0((&target_02252a08.state->list[slot]), 1);
      target_02219854(slot);
    }
    target_02252a08.state->changed = 1;
  }
}
