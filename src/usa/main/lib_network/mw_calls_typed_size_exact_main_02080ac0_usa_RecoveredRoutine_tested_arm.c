/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define rcv_server_hello main_02080ac0_usa_RecoveredRoutine
#define MemCopyAsm target_020956d8
#define memcmp target_020a8d1c
#define purge_session target_0207fdb0
/* NAMES END */

typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef long long s64;
typedef unsigned long long u64;
inline static u32 ROTATE_RIGHT(u32 value, unsigned shift)
{
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}

inline static s32 MULT_HI(s32 a, s32 b)
{
  return (s32) (((u64) (((s64) a) * b)) >> 32);
}

inline static u32 MULTU_HI(u32 a, u32 b)
{
  return (u32) ((((u64) a) * b) >> 32);
}
extern int memcmp();
extern void purge_session();
extern void MemCopyAsm();
void rcv_server_hello(void *a1, void *a2)
{
  int v4;
  char v7;
  int v5;
  char *v6;
  MemCopyAsm(((char *) a2) + 2, ((unsigned int) a1) + 84, 0x20u);
  v4 = *(((unsigned char *) a1) + 48);
  v5 = (((((((*(((unsigned char *) a2) + 34)) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu;
  v6 = ((char *) a2) + 35;
  if ((((*(((u8 *) a1) + 48)) != 0) && (v5 == 32)) && (memcmp(((char *) a1) + 116, v6, 0x20u) == 0))
  {
    *(((u8 *) a1) + 49) = 1;
  }
  else
  {
    if (v4 != 0)
    {
      purge_session(a1);
    }
    if (v5 != 0)
    {
      MemCopyAsm(v6, ((unsigned int) a1) + 116, 0x20u);
      v7 = 1;
    }
    else
    {
      v7 = 0;
    }
    *(((u8 *) a1) + 48) = v7;
    *(((u8 *) a1) + 49) = 0;
  }
  *(((u16 *) a1) + 25) = (((unsigned char) v6[v5]) << 8) + ((unsigned char) (*((v6 + v5) + 1)));
  *(((u8 *) a1) + 1109) = 2;
}
