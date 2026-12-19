// Picture import into the graphics editor (ov017's paint screen): drop a
// PNG, JPEG, BMP or GIF on the window and it replaces the picture being
// edited (a microgame background, an object's frame, a comic panel or a
// part of one), fitted to its size and reduced to the editor's 14 colours.
// The import is one undo step, like a tool stroke.
//
// Offsets are GraphicsEditor's (include/wwdiy/graphics_editor.h); the
// canvas surface is CanvasSurface (include/wwdiy/canvas.h).
#include "ds.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int port_overlay_active[128];

#define OV_GRAPHICS 17
#define CONSTRUCT_PAINT_SCREEN 0x021de4e0  // ConstructGraphicsEditorPaintScene(editor) -> editor
#define DESTRUCT_PAINT_SCREEN 0x021df070   // DestructGraphicsEditorScene_021df070(editor)
#define SAVE_UNDO_SNAPSHOT 0x021f1a80      // SaveCanvasUndoSnapshot(editor)
#define GET_CLEAR_COLOR 0x021f5de8         // GetCanvasClearColor(editor): 0 or 14

#define EDIT_TARGET 0x021a2c94             // enum GraphicsEditTarget
#define EDIT_FRAME 0x021a2c88              // the frame, for targets 1 and 4
#define TARGET_OBJECT 1
#define TARGET_OBJECT_PART 4

// GraphicsEditor offsets.
#define ED_SUB_EDIT 0x1CD9C                // a pattern or stamp piece is being edited
#define ED_CANVAS_CHANGED 0x1CD9E
#define ED_UNDO_AVAILABLE 0x1CD9F
#define ED_UNDO_SAVED 0x1CDA2
#define ED_UNDO_DONE 0x1CDA4
#define ED_CANVAS 0x1CE40                  // canvas[4][2], 0x80 bytes each
#define ED_CANVAS_BUFFER 0x1DD40
#define ED_CANVAS_WIDTH 0x1DD54
#define ED_CANVAS_HEIGHT 0x1DD58
#define ED_IMAGE_WIDTH 0x1DD5C
#define ED_IMAGE_HEIGHT 0x1DD60
#define CANVAS_SIZE 0x80
#define FRAMES 4
// CanvasSurface offsets.
#define SURF_PIXELS 0x04
#define SURF_WIDTH_TILES 0x0C
#define SURF_HEIGHT_TILES 0x10
#define SURF_FORMAT 0x14                   // 0 4 bpp, 1 8 bpp

// The drawing colours are pixel values 1-14 (colour button n draws n + 1);
// on screen the canvas is an 8-bit BG whose palette entry v shows value v.
#define FIRST_COLOR 1
#define LAST_COLOR 14
#define MAIN_BG_PALETTE 0x05000000

static u32 editor;  // the live paint screen, 0 when there is none
static u32 (*construct_orig)(u32);
static u32 (*destruct_orig)(u32);

static u32 construct_hook(u32 e) {
    u32 r = construct_orig(e);
    editor = e;
    return r;
}
static u32 destruct_hook(u32 e) {
    if (e == editor) editor = 0;
    return destruct_orig(e);
}

void image_overlay_started(u32 id) {
    if (id != OV_GRAPHICS) return;
    editor = 0;
    void *c = port_hook(MOD_OVERLAY + OV_GRAPHICS, CONSTRUCT_PAINT_SCREEN, (void *)construct_hook);
    void *d = port_hook(MOD_OVERLAY + OV_GRAPHICS, DESTRUCT_PAINT_SCREEN, (void *)destruct_hook);
    if (c && d) construct_orig = (u32 (*)(u32))c, destruct_orig = (u32 (*)(u32))d;
    else port_log("image: the paint screen is not native; no picture import");
}
void image_overlay_ended(u32 id) {
    if (id == OV_GRAPHICS) editor = 0;
}

// ---- decoding with GDI+ (flat API, declared here: its headers are C++) ----
typedef struct { UINT32 version; void *debug; BOOL noThread, noCodecs; } GdipStartupInput;
typedef struct { UINT width, height; INT stride; INT format; void *scan0; UINT_PTR reserved; } GdipBitmapData;
typedef struct { INT x, y, width, height; } GdipRect;
int WINAPI GdiplusStartup(ULONG_PTR *token, const GdipStartupInput *input, void *output);
int WINAPI GdipCreateBitmapFromFile(const WCHAR *file, void **bitmap);
int WINAPI GdipGetImageWidth(void *image, UINT *width);
int WINAPI GdipGetImageHeight(void *image, UINT *height);
int WINAPI GdipBitmapLockBits(void *bitmap, const GdipRect *rect, UINT flags, INT format, GdipBitmapData *data);
int WINAPI GdipBitmapUnlockBits(void *bitmap, GdipBitmapData *data);
int WINAPI GdipDisposeImage(void *image);
#define GDIP_READ 1
#define GDIP_ARGB32 0x26200A

// ARGB pixels, width * height, or 0.
static u32 *load_picture(const char *path, int *w, int *h) {
    static ULONG_PTR token;
    if (!token) {
        GdipStartupInput in = {1, 0, FALSE, FALSE};
        if (GdiplusStartup(&token, &in, 0)) return 0;
    }
    WCHAR wide[MAX_PATH];
    if (!MultiByteToWideChar(CP_ACP, 0, path, -1, wide, MAX_PATH)) return 0;
    void *bmp = 0;
    if (GdipCreateBitmapFromFile(wide, &bmp) || !bmp) return 0;
    UINT width = 0, height = 0;
    GdipGetImageWidth(bmp, &width);
    GdipGetImageHeight(bmp, &height);
    u32 *out = 0;
    GdipRect r = {0, 0, (INT)width, (INT)height};
    GdipBitmapData d;
    if (width && height && width <= 8192 && height <= 8192 && !GdipBitmapLockBits(bmp, &r, GDIP_READ, GDIP_ARGB32, &d)) {
        out = (u32 *)malloc((size_t)width * height * 4);
        for (UINT y = 0; y < height; ++y) memcpy(out + (size_t)y * width, (u8 *)d.scan0 + (size_t)y * d.stride, (size_t)width * 4);
        GdipBitmapUnlockBits(bmp, &d);
        *w = (int)width;
        *h = (int)height;
    }
    GdipDisposeImage(bmp);
    return out;
}

// ---- fitting and colours ----
typedef struct { float r, g, b, a; } Rgba;

static int nearest_color(const float palette[][3], float r, float g, float b) {
    int best = FIRST_COLOR;
    float best_d = 1e30f;
    for (int v = FIRST_COLOR; v <= LAST_COLOR; ++v) {
        // Weighted RGB distance (eyes are most sensitive to green).
        float dr = r - palette[v][0], dg = g - palette[v][1], db = b - palette[v][2];
        float d = 2 * dr * dr + 4 * dg * dg + 3 * db * db;
        if (d < best_d) best_d = d, best = v;
    }
    return best;
}

// Writes value v at (x, y) of a tiled surface.
static void put_pixel(u32 surface, int x, int y, int v) {
    u8 *pixels = DSPTR(DS32(surface + SURF_PIXELS));
    int wt = (int)DS32(surface + SURF_WIDTH_TILES);
    int tile = (y >> 3) * wt + (x >> 3);
    if (DS16(surface + SURF_FORMAT) == 1) {
        pixels[tile * 64 + (y & 7) * 8 + (x & 7)] = (u8)v;
    } else {
        u8 *p = pixels + tile * 32 + (y & 7) * 4 + ((x & 7) >> 1);
        *p = (x & 1) ? (u8)((*p & 0x0f) | v << 4) : (u8)((*p & 0xf0) | v);
    }
}

int image_import(const char *path, char *msg, size_t msgn) {
    if (!port_overlay_active[OV_GRAPHICS] || !editor) {
        snprintf(msg, msgn, "Open a picture in the paint screen first (a background, an object's art or a comic panel), then drop the image again.");
        return 0;
    }
    if (DS8(editor + ED_SUB_EDIT)) {
        snprintf(msg, msgn, "Leave the pattern or stamp editor first, then drop the image again.");
        return 0;
    }
    int frame = 0;
    u32 target = DS32(EDIT_TARGET);
    if (target == TARGET_OBJECT || target == TARGET_OBJECT_PART) frame = (int)DS32(EDIT_FRAME);
    if (frame < 0 || frame >= FRAMES) frame = 0;
    int cw = (int)DS32(editor + ED_CANVAS_WIDTH), ch = (int)DS32(editor + ED_CANVAS_HEIGHT);
    int iw = (int)DS32(editor + ED_IMAGE_WIDTH), ih = (int)DS32(editor + ED_IMAGE_HEIGHT);
    if (iw <= 0 || ih <= 0 || iw > cw || ih > ch || cw > 256 || ch > 256) {
        snprintf(msg, msgn, "The paint screen is not ready for an image");
        return 0;
    }
    int sw, sh;
    u32 *src = load_picture(path, &sw, &sh);
    if (!src) {
        snprintf(msg, msgn, "Cannot read %s as a picture (PNG, JPEG, BMP or GIF)", path);
        return 0;
    }
    // Fit the picture inside the image, keeping its shape, centred.
    float scale = (float)iw / sw < (float)ih / sh ? (float)iw / sw : (float)ih / sh;
    int dw = (int)(sw * scale + 0.5f), dh = (int)(sh * scale + 0.5f);
    if (dw < 1) dw = 1;
    if (dh < 1) dh = 1;
    if (dw > iw) dw = iw;
    if (dh > ih) dh = ih;
    int dx0 = (iw - dw) / 2, dy0 = (ih - dh) / 2;
    Rgba *img = (Rgba *)calloc((size_t)dw * dh, sizeof *img);
    for (int y = 0; y < dh; ++y)
        for (int x = 0; x < dw; ++x) {
            // The source box under this pixel, averaged (alpha-weighted);
            // when enlarging the box is under one pixel: nearest.
            int x0 = x * sw / dw, x1 = (x + 1) * sw / dw, y0 = y * sh / dh, y1 = (y + 1) * sh / dh;
            if (x1 <= x0) x1 = x0 + 1;
            if (y1 <= y0) y1 = y0 + 1;
            float r = 0, g = 0, b = 0, a = 0;
            int n = 0;
            for (int sy = y0; sy < y1; ++sy)
                for (int sx = x0; sx < x1; ++sx) {
                    u32 p = src[(size_t)sy * sw + sx];
                    float pa = (p >> 24) / 255.0f;
                    r += ((p >> 16) & 255) * pa, g += ((p >> 8) & 255) * pa, b += (p & 255) * pa, a += pa;
                    ++n;
                }
            Rgba *o = &img[(size_t)y * dw + x];
            if (a > 0) o->r = r / a, o->g = g / a, o->b = b / a;
            o->a = a / n;
        }
    // Photos and gradients have many colours; pixel art has few.
    u32 seen[33];
    int colors = 0;
    for (size_t i = 0; i < (size_t)sw * sh && colors <= 32; ++i) {
        u32 c = src[i];
        if (c >> 24 < 128) continue;
        int k = 0;
        while (k < colors && seen[k] != (c & 0xffffff)) ++k;
        if (k == colors) seen[colors++] = c & 0xffffff;
    }
    free(src);

    // The editor's colours, as the screen shows them.
    float palette[16][3];
    for (int v = 0; v < 16; ++v) {
        u16 c = DS16(MAIN_BG_PALETTE + 2 * v);
        palette[v][0] = (c & 31) * 255 / 31.0f;
        palette[v][1] = (c >> 5 & 31) * 255 / 31.0f;
        palette[v][2] = (c >> 10 & 31) * 255 / 31.0f;
    }
    int blank = ((int (*)(u32))port_native(GET_CLEAR_COLOR))(editor);
    // Dither (Floyd-Steinberg) only pictures with many colours: pixel art
    // keeps its flat colours.
    int dither = colors > 32;

    // One undo step: SaveCanvasUndoSnapshot copies every frame to its other
    // buffer and makes that one current; the import is drawn there.
    DS8(editor + ED_UNDO_SAVED) = 0;
    ((void (*)(u32))port_native(SAVE_UNDO_SNAPSHOT))(editor);
    u32 buffer = DS32(editor + ED_CANVAS_BUFFER) & 1;
    u32 surface = editor + ED_CANVAS + ((u32)frame * 2 + buffer) * CANVAS_SIZE;
    int ox = (cw - iw) / 2, oy = (ch - ih) / 2;
    for (int y = 0; y < ih; ++y)
        for (int x = 0; x < iw; ++x) {
            int v = blank;
            int px = x - dx0, py = y - dy0;
            if (px >= 0 && py >= 0 && px < dw && py < dh) {
                Rgba *p = &img[(size_t)py * dw + px];
                if (p->a >= 0.5f) {
                    float r = p->r, g = p->g, b = p->b;
                    r = r < 0 ? 0 : r > 255 ? 255 : r;
                    g = g < 0 ? 0 : g > 255 ? 255 : g;
                    b = b < 0 ? 0 : b > 255 ? 255 : b;
                    v = nearest_color(palette, r, g, b);
                    if (dither) {
                        float er = r - palette[v][0], eg = g - palette[v][1], eb = b - palette[v][2];
                        static const int off[4][2] = {{1, 0}, {-1, 1}, {0, 1}, {1, 1}};
                        static const float wgt[4] = {7 / 16.0f, 3 / 16.0f, 5 / 16.0f, 1 / 16.0f};
                        for (int k = 0; k < 4; ++k) {
                            int qx = px + off[k][0], qy = py + off[k][1];
                            if (qx < 0 || qx >= dw || qy >= dh) continue;
                            Rgba *q = &img[(size_t)qy * dw + qx];
                            q->r += er * wgt[k], q->g += eg * wgt[k], q->b += eb * wgt[k];
                        }
                    }
                }
            }
            put_pixel(surface, ox + x, oy + y, v);
        }
    free(img);
    DS8(editor + ED_UNDO_SAVED) = 0;  // the next stroke is its own undo step
    DS8(editor + ED_UNDO_AVAILABLE) = 1;
    DS8(editor + ED_UNDO_DONE) = 0;
    DS8(editor + ED_CANVAS_CHANGED) = 1;
    const char *name = strrchr(path, '\\'), *slash = strrchr(path, '/');
    if (slash > name) name = slash;
    snprintf(msg, msgn, "Imported %s (%dx%d to %dx%d%s); Undo takes it back", name ? name + 1 : path, sw, sh, dw, dh,
             dither ? ", dithered" : "");
    return 1;
}
