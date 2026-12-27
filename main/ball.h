// The ballroom. Four tall windows, a chandelier, and a floor for dancing on. by Jay Chugstein. MIT License.
#pragma once
#define TOPB 100
static uint32_t s_panat;      // looking up, the first time you walk in
static void oval3_(float x, float y, float a, float b, int v) { p2_t p = P3_(x + a, y, 0); for (int i = 1; i <= 40; i++) { const p2_t q = P3_(x + qs_(64 + i * 256 / 40) * a, y + qs_(i * 256 / 40) * b, 0); if ((p.x > -20 && p.x < 148) || (q.x > -20 && q.x < 148)) ln_(p.x, p.y, q.x, q.y, v ^ s_inv); p = q; } }
static void arch_(int X, int Y, int w, int h, int v) { for (int j = 0; j < h; j++) { const int k = j < w ? (int)sqrtf(w * w - (w - j) * (w - j)) : w; bx_(X - k, Y - h + j, k * 2 + 1, 1, v); } }
static void tallwin_(float x)      // as tall as three of you
{
    const p2_t p = P3_(x, 0, 15); const int X = ir(p.x), Y = ir(p.y), H = 62; if (X < -26 || X > 154 || Y - H > 66) return; const bool L = bolt_() && !s_day; arch_(X, Y + 1, 16, H + 5, 0); arch_(X, Y, 15, H + 3, 1); arch_(X, Y - 2, 12, H - 2, L ? 1 : 0);
    if (!L && !s_day) { for (int k = 0; k < 6; k++) { const int u = (int)((s_ms / 26 + k * 13) % 60); if (u < 46) bx_(X - 10 + (k * 7) % 21, Y - 50 + u, 1, 3, 1); } if (((int)x / 64) & 1) { disc_(X + 4, Y - 44, 4, 1); disc_(X + 2, Y - 45, 3.4f, 0); } }
    const int F = L ? 0 : 1; bx_(X, Y - H + 1, 1, H - 2, F); for (int j = 0; j < 3; j++) bx_(X - 12, Y - 14 - j * 14, 25, 1, F); bx_(X - 18, Y, 37, 3, 1); bx_(X - 17, Y + 1, 35, 1, 0);
    const float s = sinf(s_ms / 1300.f + x) * 1.2f; for (int q = -1; q < 2; q += 2) for (int j = 0; j < 58; j++) { const int w = j < 34 ? 7 - j / 8 : j < 38 ? 3 : 4 + (j - 38) / 6, o = j > 38 ? ir(s * (j - 38) / 20) : 0, a = X + q * 17 + o; bx_(q < 0 ? a : a - w, Y - 58 + j, w, 1, j % 4 != 3 || j == 35); }      // curtains, tied back
}
static void ball_back(void)
{
    const float W = ROOM[R_BALLROOM].w * 16, D = (ROOM[R_BALLROOM].h - 1) * RD_, H = TOPB; { const float q[] = { 0, 0, 0, W, 0, 0, W, D, 0, 0, D, 0 }; q3_(q, -1, 1); }
    L3_(0, 0, 0, 0, 0, H, 1); L3_(W, 0, 0, W, 0, H, 1); for (int k = 0; k < 3; k++) { const float z = H - (k ? k * 3 + 1 : 0); L3_(0, 0, z, W, 0, z, 1); L3_(0, 0, z, 0, D, z, 1); } for (float x = 6; x < W; x += 9) { const p2_t p = P3_(x, 0, H - 9); bx_(ir(p.x), ir(p.y), 5, 2, 1); } for (int q = 0; q < 2; q++) { L3_(0, 0, 9 + q * 3, W, 0, 9 + q * 3, 1); L3_(0, 0, 9 + q * 3, 0, D, 9 + q * 3, 1); }
    for (int k = 0; k < 3; k++) { const float a = 6 + k * 44 + (k > 0) * 10, b = a + (k ? 32 : 40); left3_(a, b, 20, 84, 0, -1, 1); left3_(a + 3, b - 3, 24, 80, 0, -1, 1); }      // big mirrors, all down one side
    // the carpet under the table, and the floor for dancing on
    QD_(-1, 1, 42, 47, 0, 294, 47, 0, 294, 93, 0, 42, 93, 0); QD_(-1, 1, 50, 51, 0, 286, 51, 0, 286, 89, 0, 50, 89, 0); for (int i = 0; i < 41; i++) for (int s = 0; s < 2; s++) { const p2_t p = P3_(46 + i * 6.1f, s ? 91 : 49, 0); bx_(ir(p.x), ir(p.y), 3, 1, 1); }
    const float cx = 168, cy = 114; oval3_(cx, cy, 112, 19, 1); oval3_(cx, cy, 106, 17.4f, 1); oval3_(cx, cy, 26, 7.4f, 1); for (int i = 0; i < 12; i++) { const p2_t p = P3_(cx + qs_(64 + i * 256 / 12) * 72, cy + qs_(i * 256 / 12) * 12, 0); const int X = ir(p.x), Y = ir(p.y); bx_(X - 2, Y, 5, 1, 1); bx_(X, Y - 1, 1, 3, 1); } { const p2_t p = P3_(cx, cy, 0); T("M", ir(p.x) - 2, ir(p.y) - 3, 1 ^ s_inv); }
    doors3_(R_BALLROOM, 0);
}
static void column3_(float x, float y)      // all the way up to the ceiling
{
    const p2_t p = P3_(x, y, 0); const int X = ir(p.x), Y = ir(p.y); if (X < -14 || X > 142) return; bx_(X - 8, Y - 86, 17, 88, 0); bx_(X - 6, Y - 80, 13, 76, 1); bx_(X - 5, Y - 80, 11, 76, 0); bx_(X - 3, Y - 78, 1, 72, 1); bx_(X, Y - 78, 1, 72, 1); for (int j = 0; j < 76; j += 2) { bx_(X + 3, Y - 5 - j, 1, 1, 1); bx_(X + 4, Y - 6 - j, 1, 1, 1); } bx_(X - 7, Y - 4, 15, 2, 1); bx_(X - 9, Y - 1, 19, 2, 1); bx_(X - 8, Y - 84, 17, 3, 1); bx_(X - 10, Y - 88, 21, 3, 1); for (int q = -1; q < 2; q += 2) disc_(X + q * 8, Y - 81, 2.4f, 1 ^ s_inv);
}
static void feast3_(float x, float y, float w)      // the long table, with a cloth that nearly touches the floor
{
    const float a = x + 2, b = x + w - 2, c = y - 17, d = y + 7, z = 15; { const p2_t p = P3_(a, d, z), q = P3_(b, d, z); const int A = ir(p.x), B = ir(q.x), Y = ir(p.y); QD_(0, 1, b, c, 3, b, d, 3, b, d, z, b, c, z); for (int i = A; i <= B; i++) { const int h = 10 + ((i - A) % 16 < 8 ? (i - A) % 8 : 7 - (i - A) % 8) / 2; bx_(i, Y, 1, h, 0); if ((i - A) % 8 > 0) bx_(i, Y + 1, 1, h - 1, 1); bx_(i, Y + h, 1, 1, 0); } QD_(1, 1, a, c, z, b, c, z, b, d, z, a, d, z); L3_(a, d, z - .6f, b, d, z - .6f, 0); }
    for (int i = 0; i < 6; i++) for (int s = 0; s < 2; s++) { const p2_t p = P3_(a + 14 + i * 23, s ? d - 5 : c + 6, z); const int X = ir(p.x), Y = ir(p.y); for (int j = -1; j < 2; j++) bx_(X - 4 + abs(j), Y + j, 9 - abs(j) * 2, 1, 0); bx_(X - 2, Y, 5, 1, 1); bx_(X + 6, Y - 1, 1, 3, 0); }
    for (int i = 0; i < 3; i++) { const p2_t p = P3_(a + 25 + i * 46, (c + d) / 2 + 1, z); const int X = ir(p.x), Y = ir(p.y); bx_(X - 7, Y - 16, 15, 17, 0); bx_(X - 3, Y - 1, 7, 1, 1); bx_(X, Y - 11, 1, 11, 1); bx_(X - 5, Y - 7, 11, 1, 1); for (int k = -1; k < 2; k++) { bx_(X + k * 5, Y - 10 - !k * 3, 1, 4, 1); bx_(X + k * 5 - (int)((s_ms / 130 + k + i) & 1), Y - 13 - !k * 3, 2, 2, 1); } }
}
static void chandelier_(void)      // it's never been dusted. it's too high
{
    const float a = sinf(s_ms / 1500.f) * .05f; const p2_t top = P3_(168, 70, TOPB), p = P3_(168, 70, 60); const int X = ir(p.x + sinf(a) * 60), Y = ir(p.y); if (X < -40 || X > 168) return; bx_(X - 1, Y - 24, 3, 8, 0); { const int n = (int)(p.y - top.y) - 22; for (int j = 0; j < n; j += 3) { const float u = (float)j / (n + 22); bx_(ir(top.x + (X - top.x) * u), ir(top.y) + j, 1, 2, 1); } }
    for (int j = 0; j < 22; j++) { const int w = j < 11 ? 3 + j * 16 / 11 : 17 + (j - 11) * 13 / 11; bx_(X - w, Y - 20 + j, w * 2 + 1, 1, 0); }      // so the window doesn't show through it
    disc_(X, Y - 20, 3, 1 ^ s_inv); for (int k = 0; k < 2; k++) { const int w = k ? 28 : 15, y = k ? Y : Y - 11, n = k ? 5 : 3; for (int j = -4; j < 6; j++) { const int e = (int)((w + 2) * sqrtf(1 - (j < 0 ? j * j / 17.f : j * j / 26.f))); bx_(X - e, y + j, e * 2 + 1, 1, 0); } for (int i = -w; i <= w; i++) { const int d = (int)(3.6f * sqrtf(1 - (float)i * i / (w * w + 20))); bx_(X + i, y + d - 1, 1, 3, 1); if ((i + 60) % 6 == 0) bx_(X + i, y + d, 1, 1, 0); }
        for (int i = -w; i <= w; i += 2) { const int up = k ? 9 : 7; const float u = (float)abs(i) / w; bx_(X + i, y - 1 - ir((1 - u) * (1 - u) * up), 1, 1, 1); }      // strings of beads
        for (int i = 0; i < n; i++) { const int x = X + (i * 2 - n + 1) * (w - 3) / (n - 1), d = (int)(3.6f * sqrtf(1 - (float)(x - X) * (x - X) / (w * w + 20))), b = y + d - 1; bx_(x - 1, b - 8, 4, 8, 0); bx_(x, b - 4, 2, 4, 1); const int f = (int)(s_ms / 110 + i * 3 + k) % 3; bx_(x + (f == 0), b - 7, 1, 1, 1); bx_(x, b - 6, 2, 1, 1); if (k) { bx_(x, b + 4, 1, 2 + (i & 1) * 2, 1); bx_(x - 1, b + 6 + (i & 1) * 2, 3, 2, 1); } } }
    bx_(X, Y + 5, 1, 3, 1); for (int j = -3; j < 4; j++) { const int e = 3 - abs(j); bx_(X - e, Y + 11 + j, e * 2 + 1, 1, 1); } if (s_ms / 90 % 23 < 2) { bx_(X - 5, Y + 11, 11, 1, 1); bx_(X, Y + 6, 1, 11, 1); }      // one crystal catches the light
}
static bool dancer_(int k, float *x, float *y)      // when it's all over, they dance
{
    if (!ev(E_END) || k >= bits(SV.spirits) / 2 * 2 || k >= 10) return false; const int n = bits(SV.spirits) / 2 > 5 ? 5 : bits(SV.spirits) / 2; const float a = s_ms / 2600.f + (k / 2) * 2 * PI / n, t = s_ms / 520.f + k / 2, s = k & 1 ? 1 : -1; *x = 168 + cosf(a) * 78 + s * cosf(t) * 9; *y = 114 + sinf(a) * 12 + s * sinf(t) * 2.4f; return true;
}
static void dancers_(int row)
{
    float x, y; for (int k = 0; k < 10; k++) { if (!dancer_(k, &x, &y) || (int)cl(y / RD_ + .6f, 1, 12) != row) continue; int id = -1; for (int i = 0, n = 0; i < 12; i++) if (SV.spirits >> i & 1 && n++ == k) id = i; const p2_t p = P3_(x, y, 0); if (p.x < -14 || p.x > 142) continue; s_t = s_ms / 33; s_scared = false; s_blink = (s_ms + k * 430) % 2900 < 140; s_look = k & 1 ? -1 : 1; bx_(ir(p.x) - 5, ir(p.y), 11, 1, 1); ghost_(G_SPIRIT, id, p.x, p.y - 12 - fabsf(sinf(s_ms / 260.f + k / 2)) * 3, .55f, 0, 0, 0); M_[0] = M_[1] = M_[4] = M_[5] = M_[6] = 0; M_[2] = M_[3] = 1; }
}
