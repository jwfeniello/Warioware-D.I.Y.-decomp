/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdoptMakerSlotCreations ov008_021e3578_usa_global_method_raw
#define gSaveManager target_021a2d24
#define gBackupDevice target_0219f920
#define IsCreationFromThisSave target_0202878c
#define IsCreationHeaderValid target_0202da58
#define gSaveOwnerMac target_021a2d7a
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 IsCreationFromThisSave(...);
extern "C" s32 IsCreationHeaderValid(...);

/* gSaveManager.record (wwdiy/save.h): saveId and createdDay. */
struct Global_021a2d24 {
    u8 pad[0x50];
    u32 w50;
    u16 w54;
};
extern "C" Global_021a2d24 gSaveManager;

/* The calls below are member functions of objects named after their
 * addresses; the class and method names are part of the link names the
 * build resolves. MI_CpuCopy8 (0x020956d8) from SaveRecord.ownerMac
 * (gSaveManager + 0x56): */
struct Object_021a2d7a {
    void method_020956d8(s32, s32);
};
extern "C" Object_021a2d7a gSaveOwnerMac;
/* CallIfEnabled (0x020075e0) on gBackupDevice: reads the console's 16-byte
 * id (CreationHeader.deviceId). */
struct Object_0219f920 {
    void method_020075e0(s32);
};
extern "C" Object_0219f920 gBackupDevice;

/* A slot's creation (CreationHeader of wwdiy/save.h), with five values at
 * 0xEA6C that are reset or halved here. The limits are frame counts:
 * 0x9E340 = 3 hours and 0x34BC0 = 1 hour at 60 frames a second, and the
 * counts at most 800; probably play statistics of a game (meaning not
 * confirmed). */
struct SlotCreation {
    u8 pad0[0xa5];
    u8 state;                      /* 0xA5 CreationHeader.state */
    u8 unknownA6;                  /* 0xA6 8 makes the statistics reset */
    u8 pad1[0xda - 0xa7];
    u8 authorMac[0xe0 - 0xda];     /* 0xDA */
    u16 authorCreatedDay;          /* 0xE0 */
    u8 pad2[2];
    u32 authorSaveId;              /* 0xE4 */
    u8 pad3[0xf0 - 0xe8];
    u8 deviceId[0xea6c - 0xf0];    /* 0xF0 */
    u32 timeA;                     /* 0xEA6C at most 3 hours */
    u32 timeB;                     /* 0xEA70 at most 1 hour */
    u32 timeC;                     /* 0xEA74 at most 3 hours */
    u16 countA;                    /* 0xEA78 */
    u16 countB;                    /* 0xEA7A */
    u8 pad4[0x10000 - 0xea7c];
};

/* The scene seen as far as the slots (MakerMatic.slotData of
 * wwdiy/makermatic.h). */
struct MakerMaticSlots {
    u8 pad[0x24c8];
    SlotCreation slots[2];
};

#define TIME_A_MAX 0x9e340
#define TIME_B_MAX 0x34bc0
#define COUNT_MAX 0x320
#define COUNT_RESET 200
/* The values a creation gets when its statistics are reset. */
#define RESET_COUNT 0x50
#define RESET_TIME_AC 0xfd20           /* 18 minutes */
#define RESET_TIME_B 0x5460            /* 6 minutes */

/* Makes the creations in the two slots this save's own: a creation whose
 * state (unknownA5) is 1-4 or whose unknownA6 is 8 gets its statistics
 * reset; one made by another save gets them clamped and halved (both
 * counts 200 when they add up to more than 800, countB counted at most
 * 800). Then the state is
 * cleared and the author fields (MAC address, creation day, save id,
 * device id) are set to this save's. */
extern "C" void AdoptMakerSlotCreations(MakerMaticSlots *scene)
{
    for (int i = 0; i < 2; i++) {
        SlotCreation *creation = &scene->slots[i];
        if (IsCreationHeaderValid(creation) == 0) {
            continue;
        }
        int reset = 0;
        switch (creation->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            reset = 1;
            break;
        case 0:
        case 5:
            if (creation->unknownA6 == 8) {
                reset = 1;
                break;
            }
            if (IsCreationFromThisSave(&gSaveManager, creation, 1) != 0) {
                break;
            }
            {
                u32 countA = creation->countA;
                u32 countB = creation->countB;
                if (countB >= COUNT_MAX) {
                    countB = COUNT_MAX;
                }
                if ((s32)(countA + countB) <= COUNT_MAX) {
                    creation->countA = countA >> 1;
                    creation->countB = countB >> 1;
                } else {
                    creation->countA = COUNT_RESET;
                    creation->countB = COUNT_RESET;
                }
                u32 timeA = creation->timeA < TIME_A_MAX ? creation->timeA : TIME_A_MAX;
                u32 timeB = creation->timeB < TIME_B_MAX ? creation->timeB : TIME_B_MAX;
                u32 timeC = creation->timeC < TIME_A_MAX ? creation->timeC : TIME_A_MAX;
                if (timeA > TIME_A_MAX) timeA = TIME_A_MAX;
                if (timeB > TIME_B_MAX) timeB = TIME_B_MAX;
                if (timeC > TIME_A_MAX) timeC = TIME_A_MAX;
                creation->timeA = timeA >> 1;
                creation->timeB = timeB >> 1;
                creation->timeC = timeC >> 1;
            }
            break;
        }
        if (reset) {
            creation->countB = RESET_COUNT;
            creation->countA = RESET_COUNT;
            creation->timeA = RESET_TIME_AC;
            creation->timeB = RESET_TIME_B;
            creation->timeC = RESET_TIME_AC;
            creation->state = 0;
        }
        creation->state = 0;
        gSaveOwnerMac.method_020956d8((s32)creation->authorMac, 6);
        creation->authorCreatedDay = gSaveManager.w54;
        creation->authorSaveId = gSaveManager.w50;
        gBackupDevice.method_020075e0((s32)creation->deviceId);
    }
}
