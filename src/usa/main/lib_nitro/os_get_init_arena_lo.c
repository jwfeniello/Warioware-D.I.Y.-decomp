#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern OSArenaWork gOSArenaWork;

/* Where each memory area starts when nothing is allocated yet. */
u32 OS_GetInitArenaLo(u32 arena) {
    switch (arena) {
    case 0: /* main memory: after the program, its variables and overlays */
        return 0x02256900;
    case 2: /* extended main memory of development systems */
        if (!gOSArenaWork.useExtendedMemory || (OS_GetConsoleType() & 3) == 1) {
            return 0;
        }
        return 0x023E0000;
    case 3: /* ITCM, after the code in it */
        return 0x01FFE240;
    case 4: /* DTCM, after the variables in it */
        return 0x027E0080;
    case 5: /* shared area */
        return 0x027FF000;
    case 6: /* shared work RAM */
        return 0x037F8000;
    default:
        return 0;
    }
}
