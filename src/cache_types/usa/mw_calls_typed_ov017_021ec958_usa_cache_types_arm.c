/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetGraphicsEditorControlsFlag ov017_021ec958_usa_cache_types
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

void SetGraphicsEditorControlsFlag(void * arg0, unsigned int arg1) {
    *(u8 *)((((u32)arg0) + 0x2bac)) = (((*(u8 *)((((u32)arg0) + 0x2bac))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x3b1c)) = (((*(u8 *)((((u32)arg0) + 0x3b1c))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x4918)) = (((*(u8 *)((((u32)arg0) + 0x4918))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x5144)) = (((*(u8 *)((((u32)arg0) + 0x5144))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x5970)) = (((*(u8 *)((((u32)arg0) + 0x5970))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x5d40)) = (((*(u8 *)((((u32)arg0) + 0x5d40))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x8e70)) = (((*(u8 *)((((u32)arg0) + 0x8e70))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0xbd48)) = (((*(u8 *)((((u32)arg0) + 0xbd48))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x656c)) = (((*(u8 *)((((u32)arg0) + 0x656c))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x7c1c)) = (((*(u8 *)((((u32)arg0) + 0x7c1c))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
    *(u8 *)((((u32)arg0) + 0x1b990)) = (((*(u8 *)((((u32)arg0) + 0x1b990))) & ~ 0x80u) | ((arg1 << 0x1fu) >> 0x18u));
}
