typedef char *va_list;
typedef unsigned char u8;
typedef unsigned int u32;

struct Thread { u8 pad[0x6c]; u32 id; };
struct ThreadInfo { u8 pad[4]; Thread *current; };
struct LockWord { u8 pad[0xc]; u32 value; };

extern "C" {
extern u8 target_020c806c[];
extern u8 target_021dde10[];
extern ThreadInfo target_021d4680;
extern LockWord target_021ddd80;
extern LockWord target_021ddda4;
int target_020ad0b8(void *, int);
int target_02093d00(void *);
void target_02093be4(void *);
void target_02093c68(void *);
int target_020aa648(void *, void *, const char *, va_list);
void target_020aae6c(void);
}

#pragma optimize_for_size off
// printf to stdout under the recursive stdout lock.
extern "C" int main_020aaedc_usa_Printf(const char *fmt, ...) {
    int result;
    if (target_020ad0b8(target_020c806c, -1) >= 0)
        return -1;
    if (target_02093d00(target_021dde10) == 0) {
        target_021ddd80.value = target_021d4680.current->id;
        target_021ddda4.value = 1;
    } else if (target_021ddd80.value == target_021d4680.current->id) {
        target_021ddda4.value++;
    } else {
        target_02093be4(target_021dde10);
        target_021ddd80.value = target_021d4680.current->id;
        target_021ddda4.value = 1;
    }
    va_list args = (char *)((u32)&fmt & ~3u) + 4;
    result = target_020aa648((void *)target_020aae6c, target_020c806c, fmt, args);
    if (--target_021ddda4.value == 0)
        target_02093c68(target_021dde10);
    return result;
}
