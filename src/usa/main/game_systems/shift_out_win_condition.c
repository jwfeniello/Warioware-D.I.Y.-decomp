#include "wwdiy/microgame.h"
#include "wwdiy/decls/main_game_systems.h"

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
