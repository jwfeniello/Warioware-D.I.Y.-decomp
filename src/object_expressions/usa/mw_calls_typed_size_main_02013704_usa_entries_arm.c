/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StampCanvasBrushLine main_02013704_usa_entries
#define StampCanvasBrush target_02012e3c_a4
/* NAMES END */
struct LineStepper {
    unsigned char unknown_00[0x2c];
    int x;
    int y;
    int end_x;
    int end_y;
    int error;
    int delta_x;
    int delta_y;
    int step_x;
    int step_y;
};

extern void StampCanvasBrush(void *, int, int, int);

/* Advance at most two points along the line. */
int StampCanvasBrushLine(struct LineStepper *line)
{
    int i;

    if (line->delta_x > line->delta_y) {
        for (i = 0; i < 2; ++i) {
            StampCanvasBrush(line, line->x, line->y, 0);
            line->error -= line->delta_y;
            if (line->error < 0) {
                line->error += line->delta_x;
                line->y += line->step_y;
            }
            if (line->x == line->end_x) {
                return 1;
            }
            line->x += line->step_x;
        }
    } else {
        for (i = 0; i < 2; ++i) {
            StampCanvasBrush(line, line->x, line->y, 0);
            line->error -= line->delta_x;
            if (line->error < 0) {
                line->error += line->delta_y;
                line->x += line->step_x;
            }
            if (line->y == line->end_y) {
                return 1;
            }
            line->y += line->step_y;
        }
    }
    return 0;
}

