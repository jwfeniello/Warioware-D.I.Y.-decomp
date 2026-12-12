/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CollectUnlockedItems main_020297b0_usa_ast
#define AddCollectedItem target_0202a6d0
#define CountOccupiedEntries target_02029f0c
#define CountActiveRowEntries target_02029f40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


M2C_UNK AddCollectedItem();
s32 CountOccupiedEntries();
s32 CountActiveRowEntries();

void CollectUnlockedItems(void *arg0)
{
  u8 *new_var;
  if ((*((u8 *) (((u8 *) arg0) + 0x2A83))) != 0)
  {
    AddCollectedItem(arg0, 0x3B, 0);
  }
  if ((*((u8 *) (((u8 *) arg0) + 0x2B23))) != 0)
  {
    AddCollectedItem(arg0, 0x3C, 0);
  }
  if ((*((u8 *) (((u8 *) arg0) + 0x6B6))) != 0)
  {
    AddCollectedItem(arg0, 1, 0);
  }
  if ((*((u8 *) (((u8 *) arg0) + 0x6B6))) != 0)
  {
    AddCollectedItem(arg0, 2, 0);
  }
  if (((*((u8 *) (((u8 *) arg0) + 0x6B6))) != 0) && (((u32) (*((u8 *) (((u8 *) arg0) + 0x2CD8)))) >= 2U))
  {
    AddCollectedItem(arg0, 3, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 1U)
  {
    AddCollectedItem(arg0, 4, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 1U)
  {
    AddCollectedItem(arg0, 5, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 2U)
  {
    AddCollectedItem(arg0, 6, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 3U)
  {
    AddCollectedItem(arg0, 7, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 1U)
  {
    AddCollectedItem(arg0, 8, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 4U)
  {
    AddCollectedItem(arg0, 9, 0);
  }
  if (((u32) (*((u32 *) (((u8 *) arg0) + 0x6BC)))) >= 4U)
  {
    AddCollectedItem(arg0, 0xA, 0);
  }
  if (((*((u8 *) (((u8 *) arg0) + 0x6B6))) != 0) && (((u32) (*((u8 *) (((u8 *) arg0) + 0x2CD8)))) >= 3U))
  {
    AddCollectedItem(arg0, 0xB, 0);
  }
  new_var = (u8 *) arg0;
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 5U)
  {
    AddCollectedItem(arg0, 0xC, 0);
  }
  if (((u32) (*((u8 *) (new_var + 0xA8D)))) >= 9U)
  {
    AddCollectedItem(arg0, 0xD, 0);
  }
  if ((*((u8 *) (new_var + 0x6B8))) != 0)
  {
    AddCollectedItem(arg0, 0xE, 0);
  }
  if (CountActiveRowEntries(arg0, 1, 2) >= 2)
  {
    AddCollectedItem(arg0, 0xF, 0);
  }
  if ((*((u8 *) (new_var + 0xAA0))) == 3)
  {
    AddCollectedItem(arg0, 0x10, 0);
  }
  if (((*((u8 *) (new_var + 0x6B6))) != 0) && (((u32) (*((u8 *) (new_var + 0x2CD8)))) >= 4U))
  {
    AddCollectedItem(arg0, 0x11, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 5U)
  {
    AddCollectedItem(arg0, 0x12, 0);
  }
  if ((*((u8 *) (new_var + 0xAA7))) == 3)
  {
    AddCollectedItem(arg0, 0x13, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 6U)
  {
    AddCollectedItem(arg0, 0x14, 0);
  }
  if ((*((s32 *) (new_var + 0x2B2C))) & 0x400)
  {
    AddCollectedItem(arg0, 0x15, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6C4)))) >= 2U)
  {
    AddCollectedItem(arg0, 0x16, 0);
  }
  if (((*((s32 *) (new_var + 0x2B2C))) & 0x400) && (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 6U))
  {
    AddCollectedItem(arg0, 0x17, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 7U)
  {
    AddCollectedItem(arg0, 0x18, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 7U)
  {
    AddCollectedItem(arg0, 0x19, 0);
  }
  if (((*((u8 *) (new_var + 0x6B6))) != 0) && (((u32) (*((u8 *) (new_var + 0x2CD8)))) >= 5U))
  {
    AddCollectedItem(arg0, 0x1A, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 8U)
  {
    AddCollectedItem(arg0, 0x1B, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 9U)
  {
    AddCollectedItem(arg0, 0x1C, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xAU)
  {
    AddCollectedItem(arg0, 0x1D, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xAU)
  {
    AddCollectedItem(arg0, 0x1E, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xAU)
  {
    AddCollectedItem(arg0, 0x1F, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xBU)
  {
    AddCollectedItem(arg0, 0x20, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xCU)
  {
    AddCollectedItem(arg0, 0x21, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6C4)))) >= 4U)
  {
    AddCollectedItem(arg0, 0x22, 0);
  }
  if (((*((s32 *) (new_var + 0x2B2C))) & 0x400) && (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xCU))
  {
    AddCollectedItem(arg0, 0x23, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xDU)
  {
    AddCollectedItem(arg0, 0x24, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xDU)
  {
    AddCollectedItem(arg0, 0x25, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xEU)
  {
    AddCollectedItem(arg0, 0x26, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xFU)
  {
    AddCollectedItem(arg0, 0x27, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0xFU)
  {
    AddCollectedItem(arg0, 0x28, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x10U)
  {
    AddCollectedItem(arg0, 0x29, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x11U)
  {
    AddCollectedItem(arg0, 0x2A, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x12U)
  {
    AddCollectedItem(arg0, 0x2B, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x13U)
  {
    AddCollectedItem(arg0, 0x2C, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x14U)
  {
    AddCollectedItem(arg0, 0x2D, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6C4)))) >= 0xAU)
  {
    AddCollectedItem(arg0, 0x2E, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x15U)
  {
    AddCollectedItem(arg0, 0x2F, 0);
  }
  if (((*((s32 *) (new_var + 0x2B2C))) & 0x400) && (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x16U))
  {
    AddCollectedItem(arg0, 0x30, 0);
  }
  if (CountOccupiedEntries(arg0, 0) >= 0x5A)
  {
    AddCollectedItem(arg0, 0x31, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x17U)
  {
    AddCollectedItem(arg0, 0x32, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x18U)
  {
    AddCollectedItem(arg0, 0x33, 0);
  }
  if ((((u32) (*((u8 *) (new_var + 0x2CD8)))) >= 6U) && (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x19U))
  {
    AddCollectedItem(arg0, 0x34, 0);
  }
  if (CountOccupiedEntries(arg0, 1) >= 0x1E)
  {
    AddCollectedItem(arg0, 0x35, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x1BU)
  {
    AddCollectedItem(arg0, 0x36, 0);
  }
  if ((((u32) (*((u8 *) (new_var + 0x2CD8)))) >= 6U) && ((*((u8 *) (new_var + 0x6B7))) != 0))
  {
    AddCollectedItem(arg0, 0x37, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x1EU)
  {
    AddCollectedItem(arg0, 0x38, 0);
  }
  if (((*((s32 *) (new_var + 0x2B2C))) & 0x400) && (((u32) (*((u32 *) (new_var + 0x6BC)))) >= 0x23U))
  {
    AddCollectedItem(arg0, 0x39, 0);
  }
  if (((u32) (*((u32 *) (new_var + 0x6BC)))) < 0x28U)
  {
    return;
  }
  AddCollectedItem(arg0, 0x3A, 0);
}



