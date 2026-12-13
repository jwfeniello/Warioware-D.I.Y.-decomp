/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTouchPanelTouched ov020_021e1980_usa_typed
#define GetTouchHistoryEntry target_02005950
/* NAMES END */

/* The touch panel state (data_020c97d8): the latest sample at +0x808 and,
 * at +0x814, 1 when samples are read from the history instead. A sample's
 * third u16 is nonzero while the stylus is down. */
typedef struct TouchPanel {
  unsigned char pad[0x808];
  unsigned short latest[3];     /* 0x808 */
  unsigned char pad80E[0x814 - 0x80E];
  int useHistory;               /* 0x814 */
} TouchPanel;
#define SAMPLE_TOUCHING 2

extern unsigned short *GetTouchHistoryEntry();

/* True when the stylus is down, from the latest sample or history entry 0. */
int IsTouchPanelTouched(TouchPanel *panel)
{
  unsigned short *sample;

  if (panel->useHistory == 1)
    sample = GetTouchHistoryEntry(panel, 0);
  else
    sample = panel->latest;
  return sample[SAMPLE_TOUCHING] != 0;
}
