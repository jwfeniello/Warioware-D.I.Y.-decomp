/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundEditorPanelFlags_021e6f48 ov018_021e6f48_usa_cache_types
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

void SetSoundEditorPanelFlags_021e6f48(void * arg0, unsigned int arg1) {
    *(u8 *)((((u32)arg0) + 0x260c)) = (((*(u8 *)((((u32)arg0) + 0x260c))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x2cc4)) = (((*(u8 *)((((u32)arg0) + 0x2cc4))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x3094)) = (((*(u8 *)((((u32)arg0) + 0x3094))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x441c)) = (((*(u8 *)((((u32)arg0) + 0x441c))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x4ab4)) = (((*(u8 *)((((u32)arg0) + 0x4ab4))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x21c2c)) = (((*(u8 *)((((u32)arg0) + 0x21c2c))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x21cf4)) = (((*(u8 *)((((u32)arg0) + 0x21cf4))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
}
