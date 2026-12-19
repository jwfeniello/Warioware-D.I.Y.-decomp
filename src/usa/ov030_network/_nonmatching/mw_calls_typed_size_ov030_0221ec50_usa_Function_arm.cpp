/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SendResvCommandToFriend ov030_0221ec50_usa_Function
#define DWC_GetCommonValueString target_02216d20
#define strtoul target_020acf44
#define OS_GetTick target_02094654
#define DWCi_GetUserData target_02218530
#define DWC_GetGsProfileId target_02245634
#define DWCi_Acc_IsValidFriendData target_0224544c
#define gpGetBuddyIndex target_0205dcb0
#define gpGetBuddyStatus target_0205db20
#define DWCi_SendResvCommand target_0221ea94
#define DWCi_SendResvCommandToFriend_data_02250854 target_02250854
#define DWCi_SendResvCommandToFriend_data_02250858 target_02250858
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define U64(p, o) (*(u64 *)((u8 *)(p) + (o)))

extern "C" {
u8 *target_02221b20(void);
u64 OS_GetTick(void);
int DWCi_GetUserData(void);
int DWC_GetGsProfileId(int, int);
int DWCi_Acc_IsValidFriendData(int);
int gpGetBuddyIndex(int, int, int *);
int gpGetBuddyStatus(int, int, int *);
int DWC_GetCommonValueString(const char *, char *, char *, int);
long strtoul(const char *, char **, int);
int DWCi_SendResvCommand(int, int);
extern char target_0225085c[];
extern char DWCi_SendResvCommandToFriend_data_02250854[];
extern char DWCi_SendResvCommandToFriend_data_02250858[];
}

// Stack frame layout as retail places it.
struct Frame {
    char patch[4];
    int node;
    char minor[4];
    char major[12];
    int info[2];
    char text[0x20c];
};

extern "C" int DWCi_SendResvCommandToFriend(int flag, int keep, int wanted) {
    int start;
    if (keep != 0) {
        start = target_02221b20()[0x1a5];
    } else {
        u8 *g = target_02221b20();
        if (g[0x1a5] >= I32(target_02221b20(), 0x344) - 1)
            start = 0;
        else
            start = target_02221b20()[0x1a5] + 1;
    }
    int first = keep == 0;
    int looped = 0;
    for (;;) {
        if (first || looped) {
            target_02221b20()[0x1a5]++;
            u8 *g = target_02221b20();
            if (g[0x1a5] >= I32(target_02221b20(), 0x344))
                target_02221b20()[0x1a5] = 0;
        }
        if (looped && start == target_02221b20()[0x1a5]) {
            I32(target_02221b20(), 0x1c8) = 3000;
            u8 *g = target_02221b20();
            U64(g, 0x1cc) = OS_GetTick();
            I32(target_02221b20(), 0x1bc) = 0;
            return 0;
        }
        looped = 1;

        int ctx = DWCi_GetUserData();
        u8 *list = target_02221b20();
        u8 *map = target_02221b20();
        u8 *cur = target_02221b20();
        int handle = DWC_GetGsProfileId(ctx, I32(list, 0x2fc) + map[0x304 + cur[0x1a5]] * 12);
        if (handle == 0 || handle == -1)
            continue;
        list = target_02221b20();
        map = target_02221b20();
        cur = target_02221b20();
        if (DWCi_Acc_IsValidFriendData(I32(list, 0x2fc) + map[0x304 + cur[0x1a5]] * 12) == 0)
            continue;

        int i;
        for (i = 1; i <= target_02221b20()[0xd]; i++) {
            if (handle == I32(target_02221b20() + i * 4, 0xf4))
                break;
        }
        if (i <= target_02221b20()[0xd])
            continue;

        Frame f;
        int e1 = gpGetBuddyIndex(*(int *)target_02221b20(), handle, &f.node);
        int e2 = gpGetBuddyStatus(*(int *)target_02221b20(), f.node, f.info);
        if ((e1 | e2) != 0 || f.info[1] != 4)
            continue;
        int n1 = DWC_GetCommonValueString(target_0225085c, f.major, f.text, 0x2f);
        int n2 = DWC_GetCommonValueString(DWCi_SendResvCommandToFriend_data_02250854, f.minor, f.text, 0x2f);
        int n3 = DWC_GetCommonValueString(DWCi_SendResvCommandToFriend_data_02250858, f.patch, f.text, 0x2f);
        if (n1 <= 0 || n2 <= 0 || n3 <= 0)
            continue;
        if (strtoul(f.major, 0, 10) != 3)
            continue;
        int v = strtoul(f.minor, 0, 10);
        if (v != target_02221b20()[0x16])
            continue;
        if (handle == wanted)
            flag = 1;
        return DWCi_SendResvCommand(handle, flag);
    }
}
