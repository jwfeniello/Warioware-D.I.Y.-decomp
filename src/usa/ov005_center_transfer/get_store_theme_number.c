#include "wwdiy/center.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern CenterWork *gCenterWork;

/* The number of store theme `index` (0 or 1), from its file name. Declared
 * void, but the value ParseNumberText returns is the result. */
void GetStoreThemeNumber(CenterScene *scene, int index) {
    ParseNumberText((char *)((index * sizeof(CenterNdFile)) +
                                       (int)gCenterWork->store.themeFiles + CENTER_FILE_NUMBER));
}
