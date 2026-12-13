/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceMicrogameObjectAndUpdate itcm_01ffd884_usa_parameter_types
#define UpdateAttachedObjectPositions target_01ffd420
#define PlaceMicrogameObjectInRegion target_01ffd5a8
#define DrawMicrogameObjectFrame target_01ffdbdc
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void UpdateAttachedObjectPositions(MicrogameRuntime *runtime, int parent, u8 *visited);
void PlaceMicrogameObjectInRegion(MicrogameRuntime *runtime, int object, int x1, int y1, int x2, int y2,
                                  u8 unrestricted, int attempts);
void DrawMicrogameObjectFrame(MicrogameRuntime *runtime, int object);

/* Places an object at a random spot of the area (x1, y1)-(x2, y2) (up to 8
 * tries for a free spot unless `unrestricted`), moves the objects attached
 * to it, and redraws every other object. */
void PlaceMicrogameObjectAndUpdate(MicrogameRuntime *runtime, int object, int x1, int y1, int x2, int y2,
                                   u8 unrestricted) {
    int other;

    PlaceMicrogameObjectInRegion(runtime, object, x1, y1, x2, y2, unrestricted, MICROGAME_PLACE_ATTEMPTS);
    UpdateAttachedObjectPositions(runtime, object, 0);
    other = 0;
    do {
        if (other != object) {
            DrawMicrogameObjectFrame(runtime, other);
        }
        other += 1;
    } while (other < MICROGAME_OBJECTS);
}
