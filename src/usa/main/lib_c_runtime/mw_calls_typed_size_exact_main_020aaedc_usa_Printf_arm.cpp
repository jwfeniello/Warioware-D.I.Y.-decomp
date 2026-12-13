/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Printf main_020aaedc_usa_Printf
#define OSi_ThreadInfo target_021d4680
#define FileSetOrientation target_020ad0b8
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define FileReadChecked target_020aae6c
/* NAMES END */
typedef char *va_list;
typedef unsigned char u8;
typedef unsigned int u32;

struct Thread { u8 pad[0x6c]; u32 id; };
struct ThreadInfo { u8 pad[4]; Thread *current; };
struct LockWord { u8 pad[0xc]; u32 value; };

extern "C" {
extern u8 target_020c806c[];
extern u8 target_021dde10[];
extern ThreadInfo OSi_ThreadInfo;
extern LockWord target_021ddd80;
extern LockWord target_021ddda4;
int FileSetOrientation(void *, int);
int target_02093d00(void *);
void OS_LockMutex(void *);
void OS_UnlockMutex(void *);
int target_020aa648(void *, void *, const char *, va_list);
void FileReadChecked(void);
}

#pragma optimize_for_size off
// printf to stdout under the recursive stdout lock.
extern "C" int Printf(const char *fmt, ...) {
    int result;
    if (FileSetOrientation(target_020c806c, -1) >= 0)
        return -1;
    if (target_02093d00(target_021dde10) == 0) {
        target_021ddd80.value = OSi_ThreadInfo.current->id;
        target_021ddda4.value = 1;
    } else if (target_021ddd80.value == OSi_ThreadInfo.current->id) {
        target_021ddda4.value++;
    } else {
        OS_LockMutex(target_021dde10);
        target_021ddd80.value = OSi_ThreadInfo.current->id;
        target_021ddda4.value = 1;
    }
    va_list args = (char *)((u32)&fmt & ~3u) + 4;
    result = target_020aa648((void *)FileReadChecked, target_020c806c, fmt, args);
    if (--target_021ddda4.value == 0)
        OS_UnlockMutex(target_021dde10);
    return result;
}
