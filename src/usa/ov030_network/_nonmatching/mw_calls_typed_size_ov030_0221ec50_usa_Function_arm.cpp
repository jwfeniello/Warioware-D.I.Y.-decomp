/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_GetTick target_02094654
#define SendReservationCommand target_0221ea94
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define U64(p, o) (*(u64 *)((u8 *)(p) + (o)))

extern "C" {
u8 *target_02221b20(void);
u64 OS_GetTick(void);
int target_02218530(void);
int target_02245634(int, int);
int target_0224544c(int);
int target_0205dcb0(int, int, int *);
int target_0205db20(int, int, int *);
int target_02216d20(const char *, char *, char *, int);
long target_020acf44(const char *, char **, int);
int SendReservationCommand(int, int);
extern char target_0225085c[];
extern char target_02250854[];
extern char target_02250858[];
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

extern "C" int ov030_0221ec50_usa_Function(int flag, int keep, int wanted) {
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

        int ctx = target_02218530();
        u8 *list = target_02221b20();
        u8 *map = target_02221b20();
        u8 *cur = target_02221b20();
        int handle = target_02245634(ctx, I32(list, 0x2fc) + map[0x304 + cur[0x1a5]] * 12);
        if (handle == 0 || handle == -1)
            continue;
        list = target_02221b20();
        map = target_02221b20();
        cur = target_02221b20();
        if (target_0224544c(I32(list, 0x2fc) + map[0x304 + cur[0x1a5]] * 12) == 0)
            continue;

        int i;
        for (i = 1; i <= target_02221b20()[0xd]; i++) {
            if (handle == I32(target_02221b20() + i * 4, 0xf4))
                break;
        }
        if (i <= target_02221b20()[0xd])
            continue;

        Frame f;
        int e1 = target_0205dcb0(*(int *)target_02221b20(), handle, &f.node);
        int e2 = target_0205db20(*(int *)target_02221b20(), f.node, f.info);
        if ((e1 | e2) != 0 || f.info[1] != 4)
            continue;
        int n1 = target_02216d20(target_0225085c, f.major, f.text, 0x2f);
        int n2 = target_02216d20(target_02250854, f.minor, f.text, 0x2f);
        int n3 = target_02216d20(target_02250858, f.patch, f.text, 0x2f);
        if (n1 <= 0 || n2 <= 0 || n3 <= 0)
            continue;
        if (target_020acf44(f.major, 0, 10) != 3)
            continue;
        int v = target_020acf44(f.minor, 0, 10);
        if (v != target_02221b20()[0x16])
            continue;
        if (handle == wanted)
            flag = 1;
        return SendReservationCommand(handle, flag);
    }
}
