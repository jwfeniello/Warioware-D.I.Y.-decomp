/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FriendProcess ov030_022191a8_usa_FriendProcess
#define DWCi_GPProcess target_022198f0
#define GetReverseBuddiesCallback target_0221a7e4
#define DWCi_IsError target_02215b50
#define PersistThink target_0206a8c0
#define DWCi_UpdateFriendReq target_022199ac
#define DWCi_EndUpdateServers target_02219c7c
#define DWC_Alloc target_02215bc8
#define DWCi_GetUserData target_02218530
#define DWC_GetGsProfileId target_02245634
#define gpGetReverseBuddiesList target_0205e0f0
/* NAMES END */
typedef unsigned char u8;
struct Friend {
  int data[3];
};
struct Control {
  int active;
  int *connection;
  unsigned frames;
  int pad[2];
  int count;
  Friend *list;
  u8 index, changed, phase, pending;
  char gap[60];
  int *ids;
};
struct Globals {
  int stop, busy, pad;
  Control *state;
};
extern "C" {
extern Globals target_02252a08;
extern char GetReverseBuddiesCallback[];
int DWCi_IsError();
int DWCi_GPProcess();
int target_0221a7a8();
int target_0206a8a0();
void PersistThink();
void target_0206a830();
void DWCi_UpdateFriendReq(Friend *, int);
int target_02244edc(Friend *);
void DWCi_EndUpdateServers();
int *DWC_Alloc(int, int);
void target_02219534(int, int);
void *DWCi_GetUserData();
int DWC_GetGsProfileId(void *, Friend *);
int gpGetReverseBuddiesList(int *, int *, int, int, char *, int);
int target_0221a00c(int);
}
extern "C" void FriendProcess() {
  if (!target_02252a08.state || DWCi_IsError())
    return;
  if (!target_02252a08.state->list) {
    if (target_02252a08.state->connection && *target_02252a08.state->connection)
      DWCi_GPProcess();
    return;
  }
  if (target_0221a7a8() || target_0206a8a0()) {
    target_02252a08.busy = 1;
    target_02252a08.stop = 0;
    PersistThink();
    target_02252a08.busy = 0;
    if (target_02252a08.stop == 1) {
      target_02252a08.stop = 0;
      target_0206a830();
    }
  }
  if (target_02252a08.state->connection && *target_02252a08.state->connection) {
    if (DWCi_GPProcess() || !target_02252a08.state->active)
      return;
    if (target_02252a08.state->list && target_02252a08.state->phase != 3 &&
        target_02252a08.state->frames > 7) {
      if (target_02252a08.state->phase <= 1)
        DWCi_UpdateFriendReq(target_02252a08.state->list,
                        target_02252a08.state->count);
      if (target_02252a08.state->index >= target_02252a08.state->count) {
        target_02252a08.state->phase = 3;
        target_02252a08.state->pending++;
      }
    }
  }
  if (target_02252a08.state->pending < 2)
    return;
  if (target_02252a08.state->connection && *target_02252a08.state->connection) {
    int i, next = 0, count = 0;
    for (i = 0; i < target_02252a08.state->count; i++)
      if (target_02244edc(&target_02252a08.state->list[i]) == 3)
        ++count;
    if (!count) {
      target_02252a08.state->pending = 0;
      DWCi_EndUpdateServers();
      return;
    }
    target_02252a08.state->ids = DWC_Alloc(4, count * 4);
    if (!target_02252a08.state->ids) {
      target_02219534(9, -70001);
      return;
    }
    for (i = 0; i < target_02252a08.state->count; i++)
      if (target_02244edc(&target_02252a08.state->list[i]) == 3) {
        int id =
            DWC_GetGsProfileId(DWCi_GetUserData(), &target_02252a08.state->list[i]);
        target_02252a08.state->ids[next] = id;
        ++next;
      }
    if (target_0221a00c(gpGetReverseBuddiesList(target_02252a08.state->connection,
                                        target_02252a08.state->ids, count, 0,
                                        GetReverseBuddiesCallback, 0)))
      return;
  }
  target_02252a08.state->pending = 0;
}
