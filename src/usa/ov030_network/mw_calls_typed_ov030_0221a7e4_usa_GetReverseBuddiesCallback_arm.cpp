/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetReverseBuddiesCallback ov030_0221a7e4_usa_GetReverseBuddiesCallback
#define DWCi_EndUpdateServers target_02219c7c
#define DWC_Free target_02215c0c
#define DWCi_GetUserData target_02218530
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
typedef unsigned char u8;
struct Buddy {
  int id;
  char pad[24];
};
struct Result {
  int error, count;
  Buddy *list;
};
struct Friend {
  int bits[3];
};
extern "C" {
extern u8 target_02252a08[];
void DWC_Free(int, void *, int);
void DWCi_EndUpdateServers();
int target_02244edc(Friend *);
void *DWCi_GetUserData();
int DWC_GetGsProfileId(void *, Friend *);
int target_02244ea4(Friend *);
void target_02244f70(Friend *, int);
int target_02244e10(Friend *);
void target_02244fa0(Friend *, int);
}
extern "C" void GetReverseBuddiesCallback(void *conn,
                                                             Result *r) {
  if (*(void **)((*(u8 **)(target_02252a08 + 12)) + 0x5c)) {
    DWC_Free(4, *(void **)((*(u8 **)(target_02252a08 + 12)) + 0x5c), 0);
    *(void **)((*(u8 **)(target_02252a08 + 12)) + 0x5c) = 0;
  }
  if (r->error) {
    DWCi_EndUpdateServers();
    return;
  }
  for (int i = 0; i < *(int *)((*(u8 **)(target_02252a08 + 12)) + 0x14); ++i) {
    if (target_02244edc(
            (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i)) != 3)
      continue;
    int j;
    for (j = 0; j < r->count; ++j) {
      if (r->list[j].id ==
          DWC_GetGsProfileId(
              DWCi_GetUserData(),
              (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i))) {
        if (!target_02244ea4(
                (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i))) {
          (*(u8 **)(target_02252a08 + 12))[0x1d] = 1;
          target_02244f70(
              (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i), 1);
          if (target_02244e10(
                  (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i)))
            target_02244fa0(
                (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i), 1);
        }
        break;
      }
    }
    if (j == r->count &&
        target_02244ea4(
            (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i)) == 1) {
      (*(u8 **)(target_02252a08 + 12))[0x1d] = 1;
      target_02244f70(
          (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i), 0);
    }
    if (target_02244e10(
            (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i)))
      target_02244fa0(
          (*(Friend **)((*(u8 **)(target_02252a08 + 12)) + 0x18) + i), 1);
  }
  DWCi_EndUpdateServers();
}
