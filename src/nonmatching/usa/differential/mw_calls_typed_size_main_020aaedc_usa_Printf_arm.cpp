typedef char *va_list;
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u8 target_020c806c[];
extern u8 target_021dde10[];
extern u8 target_021d4680[];
extern u8 target_021ddd80[];
extern u8 target_021ddda4[];
int target_020ad0b8(void *, int);
int target_02093d00(void *);
void target_02093be4(void *);
void target_02093c68(void *);
int target_020aa648(void *, void *, const char *, va_list);
void target_020aae6c(void);
}

#define CUR_THREAD (*(u32 *)(*(u8 **)(target_021d4680 + 4) + 0x6c))
#define LOCK_OWNER (*(u32 *)(target_021ddd80 + 0xc))
#define LOCK_COUNT (*(int *)(target_021ddda4 + 0xc))

// printf to stdout under the recursive stdout lock.
extern "C" int main_020aaedc_usa_Printf(const char *fmt, ...) {
    if (target_020ad0b8(target_020c806c, -1) >= 0)
        return -1;
    if (target_02093d00(target_021dde10) == 0) {
        LOCK_OWNER = CUR_THREAD;
        LOCK_COUNT = 1;
    } else if (LOCK_OWNER == CUR_THREAD) {
        LOCK_COUNT++;
    } else {
        target_02093be4(target_021dde10);
        LOCK_OWNER = CUR_THREAD;
        LOCK_COUNT = 1;
    }
    va_list args = (char *)((u32)&fmt & ~3u) + 4;
    int result = target_020aa648((void *)target_020aae6c, target_020c806c, fmt, args);
    if (--LOCK_COUNT == 0)
        target_02093c68(target_021dde10);
    return result;
}
