/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameObjectReferenced main_0202df5c_usa_IsMicrogameObjectReferenced
#define CountActiveRuleEntries target_0202de40
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int CountActiveRuleEntries(const u8 *);
unsigned ReadRuleBits(const u8 *, int, int),
    ClampUnsigned_0202dcec(unsigned, unsigned, unsigned);
}
static inline unsigned ReadPackedField(const u8 *entry, int offset, int width,
                                       unsigned maximum) {
  return ClampUnsigned_0202dcec(ReadRuleBits(entry, offset, width), 0, maximum);
}

extern "C" int IsMicrogameObjectReferenced(const u8 *scripts,
                                                             int objectId) {
  if (objectId < 0 || objectId >= 15)
    return 0;
  for (int id = 0; id < 15; ++id) {
    if (objectId == id)
      continue;
    const u8 *object = scripts + id * 0x2d0;
    if (!CountActiveRuleEntries(object))
      continue;
    for (int ruleIndex = 0; ruleIndex < 6; ++ruleIndex) {
      const u8 *rule = object + ruleIndex * 120;
      if (!CountActiveRuleEntries(rule))
        continue;
      for (int i = 0; i < 6; ++i) {
        const u8 *entry = rule + i * 8;
        if (!ReadPackedField(entry, 0, 4, 6))
          break;
        switch (ReadPackedField(entry, 0, 4, 6)) {
        case 3:
          if (ReadPackedField(entry, 50, 2, 1) == 0 &&
              objectId == ReadPackedField(entry, 6, 4, 14))
            return 1;
          break;
        case 4:
          if (objectId == ReadPackedField(entry, 12, 4, 14))
            return 1;
          break;
        }
      }
      for (int i = 0; i < 6; ++i) {
        const u8 *entry = rule + 48 + i * 12;
        if (!ReadPackedField(entry, 0, 4, 7))
          break;
        switch (ReadPackedField(entry, 0, 4, 7)) {
        case 7:
          if (ReadPackedField(entry, 4, 3, 1) == 1 &&
              objectId == ReadPackedField(entry, 13, 4, 14))
            return 1;
          break;
        case 1:
          if (ReadPackedField(entry, 4, 4, 5) == 0 &&
              ReadPackedField(entry, 8, 2, 1) == 1 &&
              ReadPackedField(entry, 10, 2, 1) == 1 &&
              objectId == ReadPackedField(entry, 12, 4, 14))
            return 1;
          if (ReadPackedField(entry, 4, 4, 5) == 2 &&
              ReadPackedField(entry, 8, 4, 1) == 1 &&
              objectId == ReadPackedField(entry, 18, 4, 14))
            return 1;
          if (ReadPackedField(entry, 4, 4, 5) == 3 &&
              objectId == ReadPackedField(entry, 8, 4, 14))
            return 1;
          if (ReadPackedField(entry, 4, 4, 5) == 5 &&
              objectId == ReadPackedField(entry, 8, 4, 14))
            return 1;
          // The retail routine repeats this subtype check.
          if (ReadPackedField(entry, 4, 4, 5) == 5 &&
              objectId == ReadPackedField(entry, 8, 4, 14))
            return 1;
          break;
        }
      }
    }
  }
  return 0;
}
