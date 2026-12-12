/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorPanelInputDisabled ov019_021e31d0_usa_SetEditorPanelInputDisabled
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 rest : 7, disabled : 1;
};
struct Widget {
  u8 pad[32];
  Flags flags;
  void disable(int v) { flags.disabled = v; }
};

extern "C" void SetEditorPanelInputDisabled(u8 *s,
                                                               bool value) {
  ((Flags *)(s + 10768))->disabled = value;
  ((Flags *)(s + 28344))->disabled = value;
  ((Flags *)(s + 31720))->disabled = value;
  ((Flags *)(s + 43544))->disabled = value;
  ((Flags *)(s + 83968))->disabled = value;
  ((Flags *)(s + 87128))->disabled = value;
  ((Flags *)(s + 98448))->disabled = value;
  ((Flags *)(s + 111928))->disabled = value;
  ((Flags *)(s + 126472))->disabled = value;
  ((Flags *)(s + 128352))->disabled = value;
  ((Flags *)(s + 136640))->disabled = value;
  ((Flags *)(s + 92128))->disabled = value;
  ((Flags *)(s + 96392))->disabled = value;
  ((Flags *)(s + 22024))->disabled = value;
  ((Flags *)(s + 72864))->disabled = value;
}
