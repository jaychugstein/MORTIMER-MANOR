// what a room wears: the rugs, the panels and the pictures hung in them, and the wallpaper. by Jay Chugstein. MIT License.
#pragma once
#include "art.h"
// ---------------------------------------------------------------- rugs. the pattern stays inside the rug, and the floor stays quiet
enum { RG_PERSIAN, RG_CREST, RG_ROUND, RG_BEAR, RG_STARS, RG_DUCKS, RG_COMPASS, RG_AISLE };
typedef struct { uint8_t room, kind; int16_t cx, cy, w, h; } rug_t;      // the middle of it, from the corner of the room
static const rug_t RUGS[] = {
    { R_PARLOUR, RG_PERSIAN, 136, 74, 122, 54 }, { R_DINING, RG_CREST, 152, 76, 184, 72 }, { R_CLOAK, RG_ROUND, 88, 68, 62, 38 }, { R_LIBRARY, RG_PERSIAN, 232, 177, 116, 54 }, { R_LIBRARY, RG_ROUND, 232, 78, 64, 40 },
    { R_STUDY, RG_PERSIAN, 96, 74, 80, 46 }, { R_BATH, RG_DUCKS, 72, 104, 44, 18 }, { R_BRIDAL, RG_ROUND, 112, 97, 72, 44 }, { R_LADYBED, RG_PERSIAN, 152, 112, 80, 50 }, { R_NURSERY, RG_STARS, 120, 96, 92, 56 },
    { R_SEWING, RG_ROUND, 104, 116, 88, 54 }, { R_TROPHY, RG_CREST, 144, 66, 132, 46 }, { R_SMOKING, RG_BEAR, 120, 72, 74, 44 }, { R_OBSERV, RG_COMPASS, 104, 70, 76, 47 }, { R_SEANCE, RG_ROUND, 112, 84, 72, 44 },
    { R_CLARA, RG_ROUND, 89, 77, 46, 28 }, { R_MAID, RG_ROUND, 88, 78, 52, 32 }, { R_MUSIC, RG_AISLE, 152, 117, 40, 98 }, { R_TREASURY, RG_AISLE, 104, 100, 40, 100 }, { R_GALLERY, RG_CREST, 144, 104, 112, 44 },
    { R_ANTE, RG_AISLE, 104, 100, 40, 100 },
};
static int I_;
static void dia_(int x, int y, int r, int v) { for (int j = -r; j <= r; j++) { const int k = r - abs(j); if (v < 0) { dot(x - k, y + j, I_); dot(x + k, y + j, I_); } else box(x - k, y + j, k * 2 + 1, 1, v); } }
static void frame2_(int x, int y, int w, int h) { box(x, y, w, 1, I_); box(x, y + h - 1, w, 1, I_); box(x, y, 1, h, I_); box(x + w - 1, y, 1, h, I_); }
static void teeth_(int x, int y, int w, int h)      // a border of little triangles, all pointing in
{
    const int n = (w - 6) / 6, o = (w - n * 6) / 2; for (int i = 0; i < n; i++) for (int s = 0; s < 2; s++) { const int X = x + o + i * 6 + 2; box(X - 1, s ? y + h - 1 : y, 4, 1, I_); box(X, s ? y + h - 2 : y + 1, 2, 1, I_); }
    const int m = (h - 6) / 6, p = (h - m * 6) / 2; for (int i = 0; i < m; i++) for (int s = 0; s < 2; s++) { const int Y = y + p + i * 6 + 2; box(s ? x + w - 1 : x, Y - 1, 1, 4, I_); box(s ? x + w - 2 : x + 1, Y, 1, 2, I_); }
}
static void ell_(int x, int y, float a, float b, int v) { float px = a, py = 0; for (int i = 1; i <= 40; i++) { const float c = qs_(64 + i * 256 / 40) * a, d = qs_(i * 256 / 40) * b; ln_(x + px, y + py, x + c, y + d, v); px = c; py = d; } }
static void fell_(int x, int y, float a, float b, int v) { for (int j = -(int)b; j <= (int)b; j++) { const int k = ir(a * sqrtf(1 - j * j / (b * b + .01f))); box(x - k, y + j, k * 2 + 1, 1, v); } }
static void star5_(int x, int y, int r) { box(x - r, y, r * 2 + 1, 1, I_); box(x, y - r, 1, r * 2 + 1, I_); if (r > 1) box(x - 1, y - 1, 3, 3, I_); }
static void rug1_(const rug_t *r)
{
    const int cx = s_ox + r->cx, cy = s_oy + r->cy, w = r->w, h = r->h, x = cx - w / 2, y = cy - h / 2; if (x > 130 || x + w < -3 || y > 64 || y + h < 0) return; I_ = s_bright ? 0 : 1; const int O = !I_;
    switch (r->kind) {
    case RG_PERSIAN: case RG_CREST: {
        box(x, y, w, h, O); for (int j = 1; j < h; j += 3) { box(x - 2, y + j, 2, 1, I_); box(x + w, y + j, 2, 1, I_); } frame2_(x, y, w, h); teeth_(x + 2, y + 2, w - 4, h - 4); frame2_(x + 6, y + 6, w - 12, h - 12);
        const int c = r->kind == RG_CREST ? 9 : 7; for (int s = 0; s < 4; s++) { const int X = s & 1 ? x + w - 8 : x + 7, Y = s & 2 ? y + h - 8 : y + 7, dx = s & 1 ? -1 : 1, dy = s & 2 ? -1 : 1; for (int k = 0; k <= c; k++) dot(X + dx * k, Y + dy * (c - k), I_); box(X + (dx < 0 ? -2 : 0), Y + (dy < 0 ? -2 : 0), 3, 3, I_); }      // a quarter of a flower in every corner
        const int R = h / 2 - 10; if (r->kind == RG_PERSIAN) { dia_(cx, cy, R, -1); dia_(cx, cy, R - 3, I_); dia_(cx, cy, R - 6, O); dia_(cx, cy, 1, I_); for (int s = -1; s < 2; s += 2) { dia_(cx + s * (R + 5), cy, 2, I_); dot(cx + s * (R + 10), cy, I_); } }
        else { const int Q = R > 12 ? 12 : R; for (int s = -1; s < 2; s += 2) for (int k = 0; k < 4; k++) { const int X = cx + s * (Q + 8 + k * 14); if (abs(X - cx) + 12 > w / 2 - 14) break; dia_(X, cy, k & 1 ? 2 : 4, k & 1 ? I_ : -1); if (!(k & 1)) dia_(X, cy, 1, I_); } fell_(cx, cy, Q + 2, Q, I_); fell_(cx, cy, Q, Q - 2, O); T("M", cx - 2, cy - 3, I_); }
        break; }
    case RG_ROUND: { const float a = w / 2.f, b = h / 2.f; fell_(cx, cy, a + 1, b + 1, O); for (int i = 0; i < 24; i++) { const float c = qs_(64 + i * 256 / 24), d = qs_(i * 256 / 24); disc_(ir(cx + c * a), ir(cy + d * b), 1, I_); } ell_(cx, cy, a - 3, b - 3, I_); ell_(cx, cy, a * .58f, b * .58f, I_); for (int i = 0; i < 8; i++) { const float c = qs_(64 + i * 32), d = qs_(i * 32); ln_(cx + c * a * .22f, cy + d * b * .22f, cx + c * a * .46f, cy + d * b * .46f, I_); } fell_(cx, cy, 2, 1.6f, I_); break; }      // a lace edge, and a flower
    case RG_BEAR: {      // somebody's very flat friend. all but his head
        for (int p = 0; p < 3; p++) { const int Y = cy - 4 + (p == 0 ? 3 : p == 1 ? 1 : 0), v = p == 1 ? O : I_; fell_(cx, Y, w * .3f, h * .29f, v); for (int s = 0; s < 4; s++) { const int dx = s & 1 ? 1 : -1, dy = s & 2 ? 1 : -1; for (int k = 0; k <= 8; k++) fell_(cx + dx * (int)(w * .16f + k * w * .3f / 8), Y + dy * (int)(h * .1f + k * h * .24f / 8), 6 - k * .25f, 3.8f - k * .12f, v); if (p == 2) for (int k = 0; k < 3; k++) box(cx + dx * (int)(w * .46f + 3), Y + dy * (int)(h * .34f) - 2 + k * 2, 2, 1, O); } } ell_(cx, cy - 7, w * .2f, h * .15f, O);
        const int X = cx, Y = cy + h / 2 - 9; for (int s = -1; s < 2; s += 2) { disc_(X + s * 8, Y - 7, 4, O); disc_(X + s * 8, Y - 7, 3, I_); disc_(X + s * 8, Y - 7, 1, O); } fell_(X, Y, 12, 10, O); fell_(X, Y, 11, 9, I_); for (int s = -1; s < 2; s += 2) { line(X + s * 5 - 1, Y - 4, X + s * 5 + 1, Y - 2, O); line(X + s * 5 + 1, Y - 4, X + s * 5 - 1, Y - 2, O); } ell_(X, Y + 3, 6, 4.4f, O); box(X - 2, Y, 5, 2, O); box(X, Y + 2, 1, 2, O); box(X - 3, Y + 4, 7, 1, O); break; }
    case RG_STARS: { box(x + 3, y, w - 6, h, O); box(x, y + 3, w, h - 6, O); for (int k = 0; k < 2; k++) { const int a = x + k * 3, b = y + k * 3, W = w - k * 6, H = h - k * 6; box(a + 3, b, W - 6, 1, I_); box(a + 3, b + H - 1, W - 6, 1, I_); box(a, b + 3, 1, H - 6, I_); box(a + W - 1, b + 3, 1, H - 6, I_); for (int s = 0; s < 4; s++) { const int X = s & 1 ? a + W - 3 : a + 1, Y = s & 2 ? b + H - 2 : b + 1; box(X, Y, 2, 1, I_); dot(s & 1 ? X + 1 : X, s & 2 ? Y - 1 : Y + 1, I_); } } static const int8_t P[8][3] = { {-36, -16, 3}, {-34, 14, 2}, {-14, -20, 1}, {14, -20, 2}, {36, 13, 3}, {-18, 19, 2}, {18, 20, 1}, {38, -2, 1} }; for (int i = 0; i < 8; i++) star5_(cx + P[i][0], cy + P[i][1], P[i][2]); disc_(cx + 32, cy - 15, 6, I_); disc_(cx + 35, cy - 17, 5, O); break; }
    case RG_DUCKS: box(x, y, w, h, I_); box(x + 2, y + 2, w - 4, h - 4, O); for (int j = 1; j < h; j += 2) { dot(x - 1, y + j, I_); dot(x + w, y + j, I_); } for (int k = 0; k < 3; k++) { const int X = cx - 12 + k * 12, Y = cy + 1; box(X - 3, Y, 7, 3, I_); box(X - 4, Y - 1, 1, 2, I_); disc_(X + 2, Y - 3, 1.6f, I_); dot(X + 5, Y - 3, I_); dot(X + 3, Y - 3, O); } break;
    case RG_COMPASS: { const float a = w / 2.f, b = h / 2.f; fell_(cx, cy, a, b, O); ell_(cx, cy, a, b, I_); ell_(cx, cy, a - 2, b - 2, I_); for (int i = 0; i < 24; i++) { const float c = qs_(64 + i * 256 / 24), d = qs_(i * 256 / 24); dot(ir(cx + c * (a - 6)), ir(cy + d * (b - 5)), I_); } for (int i = 0; i < 8; i++) { const float q = i & 1 ? .42f : .74f; const int n = i * 32; const float ex = cx + qs_(64 + n) * a * q, ey = cy + qs_(n) * b * q; ln_(cx + qs_(64 + n + 40) * a * .16f, cy + qs_(n + 40) * b * .16f, ex, ey, I_); ln_(cx + qs_(64 + n - 40) * a * .16f, cy + qs_(n - 40) * b * .16f, ex, ey, I_); } fell_(cx, cy, 3, 2, I_); break; }
    default: box(x, y, w, h, O); frame2_(x, y, w, h); teeth_(x + 2, y - 3, w - 4, h + 6); box(x + 6, y + 1, 1, h - 2, I_); box(x + w - 7, y + 1, 1, h - 2, I_); for (int Y = y + 13; Y < y + h - 8; Y += 18) { dia_(cx, Y, 5, -1); dia_(cx, Y, 2, I_); } for (int k = 0; k < w; k += 3) { box(x + k, y + h, 1, 2, I_); } break;
    }
}
static void rugs_(void) { for (unsigned i = 0; i < sizeof RUGS / sizeof *RUGS; i++) if (RUGS[i].room == SV.room) rug1_(&RUGS[i]); }
static void runner_(int x0, int y0, int w, int h)      // all the way down the hall
{
    I_ = s_bright ? 0 : 1; const int y = y0 + 40, n = h - 40 - 6, a = x0 < 0 ? -x0 : 0, b = w < 128 - x0 ? w : 128 - x0; box(x0 + a, y, b - a, n, !I_); for (int s = 0; s < 2; s++) { box(x0 + a, s ? y + n - 1 : y, b - a, 1, I_); box(x0 + a, s ? y + n - 7 : y + 6, b - a, 1, I_); } for (int x = 3; x < w - 3; x += 6) { const int X = x0 + x; if (X < -4 || X > 128) continue; box(X, y + 2, 4, 1, I_); box(X + 1, y + 3, 2, 1, I_); box(X, y + n - 3, 4, 1, I_); box(X + 1, y + n - 4, 2, 1, I_); }
    const int k = (w + 16) / 48, o = (w - (k - 1) * 48) / 2; for (int i = 0; i < k; i++) { const int X = x0 + o + i * 48, Y = y + n / 2; if (X > -30 && X < 150) { dia_(X, Y, 7, -1); dia_(X, Y, 4, I_); dia_(X, Y, 1, !I_); if (i < k - 1) dia_(X + 24, Y, 2, -1); } }
}
// ---------------------------------------------------------------- the panels are made to fit: a candle or a painting always hangs in the middle of one
static int tall_(int k);
typedef struct { int16_t x; uint8_t w; int8_t art; } panel_t; static panel_t PN_[24]; static int s_pnn, s_pnr = -1;
static int half_(int r, int spr) { return r == R_MHALL && spr == SP_SCONCE ? 8 : 0; }      // these ones hang between the mirrors
static int panel_lay(int r, panel_t *P)
{
    const room_t *R = &ROOM[r]; const int W = R->w * 16; int16_t H[48][3]; int n = 0, m = 0;      // from, to, and is there a panel behind it
    #define HOLD_(a, b, p) do { if (n < 48) { H[n][0] = a; H[n][1] = b; H[n++][2] = p; } } while (0)
    for (int d = 0; d < DOORS_N; d++) for (int q = 0; q < 2; q++) if ((q ? DOOR[d].b : DOOR[d].a) == r && (q ? DOOR[d].sb : DOOR[d].sa) == S_U) { const int x = (q ? DOOR[d].pb : DOOR[d].pa) * 16; HOLD_(x - 7, x + 23, 0); } if (R->lift >= 0) HOLD_(R->lift * 16 - 7, R->lift * 16 + 23, 0);
    for (int i = R->t0; i < R->t0 + R->tn; i++) { const thing_t *t = &THING[i]; const int x = t->x * 16; if (t->y > 1) continue; const int c = x + 8 + half_(r, t->spr); if (t->spr == SP_SCONCE || t->spr == SP_PORTRAIT || t->spr == SP_PICTURE) HOLD_(c - 13, c + 13, 1); else if (t->spr == SP_BANNER) HOLD_(x - 2, x + 18, 0); else if (t->spr == SP_SHIELD) HOLD_(x - 6, x + 22, 0); else if (t->spr == SP_WINDOW) HOLD_(x - 8, x + 26, 0); else if (t->y == 1 && t->spr != SP_ARMOUR && t->spr != SP_BUST && (tall_(t->spr) >= 40 || t->spr == SP_ORGAN || t->spr == SP_VAULT)) HOLD_(x - 1, x + t->w * 16 + 1, 0); }
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && H[j][0] < H[j - 1][0]; j--) for (int k = 0; k < 3; k++) { const int16_t t = H[j][k]; H[j][k] = H[j - 1][k]; H[j - 1][k] = t; }
    for (int i = 0; i + 1 < n; i++) { const int ov = H[i][1] + 3 - H[i + 1][0]; if (ov <= 0) continue; if (H[i][2] && H[i + 1][2]) { H[i][1] -= (ov + 1) / 2; H[i][0] += (ov + 1) / 2; H[i + 1][0] += (ov + 1) / 2; H[i + 1][1] -= (ov + 1) / 2; } else if (H[i][2]) { H[i][1] -= ov; H[i][0] += ov; } else if (H[i + 1][2]) { H[i + 1][0] += ov; H[i + 1][1] -= ov; } }
    int at = 2, arts = 0, last = -999; for (int i = 0; i <= n; i++) { const int b = i < n ? H[i][0] - 3 : W - 3, g = b - at; if (g >= 13) { const int k = g < 46 ? 1 : (g + 17) / 34; for (int j = 0; j < k && m < 24; j++) { const int a = at + j * (g + 4) / k, w = (g + 4) / k - 4; int art = -1; if (w >= 21 && arts < 3 && a - last > 60) { const int c = a + w / 2; bool ok = true; for (int q = R->t0; q < R->t0 + R->tn && ok; q++) { const thing_t *t = &THING[q]; if (t->y == 1 && t->spr != SP_CASE2 && t->spr != SP_COUCH && t->spr != SP_COINS && t->spr != SP_TROPHY && t->spr != SP_SAFE && t->x * 16 < c + (t->spr == SP_ARMOUR ? 14 : 7) && (t->x + t->w) * 16 > c - (t->spr == SP_ARMOUR ? 14 : 7)) ok = false; } if (ok) { art = 0; arts++; last = a; } } P[m++] = (panel_t){ a, w, art }; } } if (i < n) { if (H[i][2] && H[i][1] - H[i][0] > 9 && m < 24) P[m++] = (panel_t){ H[i][0], H[i][1] - H[i][0], -1 }; if (H[i][1] + 3 > at) at = H[i][1] + 3; } }
    return m;
}
static void panels_load(int r)      // every picture in the house is a different one
{
    if (s_pnr == r) return; s_pnr = r; int k = 0; for (int q = 0; q <= r; q++) { if (ROOM[q].wall != WL_PANEL || big_(q)) { if (q == r) s_pnn = 0; continue; } s_pnn = panel_lay(q, PN_); for (int i = 0; i < s_pnn; i++) if (PN_[i].art >= 0) { PN_[i].art = k < ART_FILLN ? ART_FILL + k : -1; k++; } }
}
static void art_(int x, int y, int k)      // in a gold frame
{
    box(x - 1, y - 1, 20, 16, 0); rim_(x, y, 18, 14, 0); for (int s = 0; s < 4; s++) dot(s & 1 ? x + 18 : x - 1, s & 2 ? y + 14 : y - 1, 1); for (int j = 0; j < 10; j++) for (int i = 0; i < 14; i++) if (ART[k][j] >> i & 1) dot(x + 2 + i, y + 2 + j, 1);
    if (k == ART_LIGHTHOUSE && s_ms / 400 % 4 < 2) { box(x + 2, y + 3, 5, 3, 0); box(x + 11, y + 3, 5, 3, 0); } if (k == ART_TEACUP && s_ms / 500 & 1) { box(x + 5, y + 2, 8, 3, 0); dot(x + 7, y + 2, 1); dot(x + 6, y + 3, 1); dot(x + 7, y + 4, 1); dot(x + 11, y + 2, 1); dot(x + 10, y + 3, 1); dot(x + 11, y + 4, 1); } if (k == ART_SEA) { const int u = (int)(s_ms / 70 % 40); if (u < 14) box(x + 12, y + 14 + u, 1, 2, 1); } if (k == ART_MANOR) box(x + 5, y + 7, 1, 1, s_ms / 90 % 11 ? 0 : 1);
}
static void panels_(int x0, int y0)
{
    panels_load(SV.room); for (int i = 0; i < s_pnn; i++) { const panel_t *p = &PN_[i]; const int X = x0 + p->x, w = p->w; if (X > 128 || X + w < 0) continue; const int y = y0 - 6; box(X + 3, y, w - 6, 1, 1); box(X + 3, y + 19, w - 6, 1, 1); box(X, y + 3, 1, 14, 1); box(X + w - 1, y + 3, 1, 14, 1); for (int s = 0; s < 4; s++) { const int a = s & 1 ? X + w - 1 : X, b = s & 2 ? y + 19 : y, dx = s & 1 ? -1 : 1, dy = s & 2 ? -1 : 1; dot(a + dx * 1, b + dy * 2, 1); dot(a + dx * 2, b + dy * 2, 1); dot(a + dx * 2, b + dy * 1, 1); }      // scooped corners, so it's a wall and not an empty frame
        if (p->art >= 0) art_(X + w / 2 - 9, y + 3, p->art); }
}
static int art_here(void)      // the picture he's looking at
{
    if (SV.f != S_U || s_ky != 1 || ROOM[SV.room].wall != WL_PANEL || big_(SV.room)) return -1; panels_load(SV.room); for (int i = 0; i < s_pnn; i++) if (PN_[i].art >= 0 && abs(PN_[i].x + PN_[i].w / 2 - s_kx * 16 - 8) <= 9) return PN_[i].art - ART_FILL; return -1;
}
// ---------------------------------------------------------------- wallpaper. one for every kind of room
static void paper_(int r, int x0, int y0, int w)
{
    int k = 0; switch (r) { case R_DINING: case R_CLOAK: case R_LINEN: k = 1; break; case R_BRIDAL: case R_LADYBED: k = 2; break; case R_MUSIC: k = 3; break; case R_SMOKING: k = 4; break; case R_SEWING: case R_MAID: k = 5; break; case R_CLARA: k = 6; break; } const int a = x0 < 0 ? -x0 : 0, b = w < 128 - x0 ? w : 128 - x0;
    switch (k) {
    case 1: for (int x = 5; x < w; x += 12) if (x >= a && x < b) { for (int y = -7; y < 15; y += 2) dot(x0 + x, y0 + y, 1); for (int y = -3; y < 14; y += 8) dot(x0 + x + 6, y0 + y, 1); } break;      // stripes
    case 2: for (int i = 0, x = 7; x < w; x += 15, i++) { const int X = x0 + x, Y = y0 + (i & 1 ? 6 : -4); dot(X, Y - 1, 1); dot(X - 1, Y, 1); dot(X + 1, Y, 1); dot(X, Y + 1, 1); dot(X - 1, Y - 1, 1); line(X, Y + 2, X, Y + 5, 1); dot(X + 1, Y + 3, 1); dot(X + 2, Y + 2, 1); dot(X - 1, Y + 4, 1); } break;      // roses
    case 3: for (int i = 0, x = 8; x < w; x += 17, i++) { const int X = x0 + x, Y = y0 + (i * 7) % 13; box(X, Y, 2, 2, 1); box(X + 2, Y - 5, 1, 6, 1); if (i & 1) { box(X + 6, Y, 2, 2, 1); box(X + 8, Y - 5, 1, 6, 1); box(X + 2, Y - 5, 7, 1, 1); } else dot(X + 3, Y - 4, 1); } break;      // a tune
    case 4: for (int x = a - 24; x < b + 24; x++) { const int q = ((x % 22) + 22) % 22, y = q < 11 ? q : 22 - q; if (x & 1) { if (x >= a && x < b) { dot(x0 + x, y0 - 8 + y, 1); dot(x0 + x, y0 + 14 - y, 1); } } } break;      // big diamonds
    case 5: for (int i = 0, x = 6; x < w; x += 11, i++) for (int y = (i & 1 ? 0 : -6); y < 14; y += 12) { const int X = x0 + x, Y = y0 + y; box(X, Y - 1, 2, 1, 1); box(X, Y + 2, 2, 1, 1); box(X - 1, Y, 1, 2, 1); box(X + 2, Y, 1, 2, 1); } break;      // buttons
    case 6: for (int i = 0, x = 9; x < w; x += 19, i++) { const int X = x0 + x, Y = y0 + 9 - i * 5 % 16, f = (int)(s_ms / 350 + i) & 1; dot(X, Y, 1); dot(X - 1, Y - 1, 1); dot(X + 1, Y - 1, 1); dot(X - 2, Y - 1 - f, 1); dot(X + 2, Y - 1 - f, 1); dot(X - 3, Y - f, 1); dot(X + 3, Y - f, 1); } break;      // swallows, all flying away
    default: for (int x = 8; x < w; x += 16) for (int y = -5 + (x / 16 % 2) * 5; y < 15; y += 10) { const int X = x0 + x, Y = y0 + y; dot(X, Y, 1); dot(X - 1, Y + 1, 1); dot(X + 1, Y + 1, 1); dot(X, Y + 2, 1); } break;
    }
}
