/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GameDatabasePostCallback ov030_0224b5dc_usa_GameDatabasePostCallback
/* NAMES END */
struct Node {
    Node *prev, *next;
    char *key, *value;
    int flags, size;
};

typedef void *(*Alloc)(int, int);
extern "C" {
extern Alloc target_02255854, target_022566a0;
extern int target_02255850, target_022566b0, target_022568b0[], target_022568c0[];
extern char *target_022566bc[];
extern char target_02252630[], target_0225264c[], target_02252674[], target_022526a4[];
int target_02248c08(char *, char *);
int target_0224a708(char *), target_02248fb0(int), target_02248fcc(char *, char *, int);
void target_0224b108(int, char *, ...);
int target_0205a414(int), target_0207682c(int, int *), target_0224bb54(int, int),
    target_0224bbac(int, int), target_02076870(int, int);
}

extern "C" void GameDatabasePostCallback(int request, int arg, int error) {
    ((volatile int *)target_022568b0)[1] = 1;
    target_022568b0[2] = 0;
    if (error) {
        target_0224b108(0x4db, target_02252630, error);
        target_022568b0[3] = 29;
        return;
    }
    int *work = target_022568c0;
    int result;
    if (!target_0207682c(target_0205a414(work[1]), &result)) {
        target_0224b108(0x4e4, target_0225264c);
        target_022568b0[3] = target_0224bb54(6, 22);
        return;
    }
    if (result) {
        target_0224b108(0x4ea, target_02252674, result);
        target_022568b0[3] = target_0224bbac(6, result);
        return;
    }
    if (target_02076870(target_0205a414(work[1]), work[2])) {
        target_022568b0[3] = 1;
        return;
    }
    target_0224b108(0x4f0, target_022526a4);
    target_022568b0[3] = target_0224bb54(6, 22);
}
