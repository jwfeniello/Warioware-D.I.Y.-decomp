/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShiftOutWinCondition main_0202dee0_usa_loadtypes
#define WriteRuleBits target_0202d610
/* NAMES END */
#include "wwdiy/microgame.h"

extern int WriteRuleBits();
extern int target_0209561c();  /* (destination, value, size); probably MI_CpuFill8 */

/* Removes win condition `index` of a group of six one-byte entries: the
 * later ones move up and the freed slots at the end are cleared. */
void ShiftOutWinCondition(u8 *group, int index)
{
    if (index < 0 || index >= 6)
        return;
    for (; index < 5; index += 1)
    {
        group[index] = group[1 + index];
    }
    for (; index < 6; index += 1)
    {
        target_0209561c(&group[index], 0, 1);
        WriteRuleBits(&group[index], RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
    }
    return;
}
