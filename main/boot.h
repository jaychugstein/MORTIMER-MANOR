// The first time he switches the PolterPoom on, it does just what a real one does. This is the start of the PolterPoom app,
// copied across dot for dot and note for note. By Jay Chugstein. MIT License.
static const uint8_t PNAME[60] = {127,9,9,9,6,0,62,65,65,65,62,0,127,64,64,64,64,0,3,1,127,1,3,0,127,73,73,73,65,0,127,9,25,41,70,0,127,9,9,9,6,0,62,65,65,65,62,0,62,65,65,65,62,0,127,2,28,2,127,0};
static const struct { int8_t shown; int16_t line, hz, ms; uint8_t hold; } THEME[7] = { { 0, 0, 0, 0, 12 }, { 3, -1, 660, 230, 3 }, { 6, -1, 523, 230, 3 }, { 10, -1, 392, 480, 6 }, { -1, 40, 988, 110, 3 }, { -1, 80, 988, 110, 3 }, { -1, 119, 1319, 180, 14 } };
static void boot_sing(void) { hush_(); if (!st_(9, 2900)) return; int at = 0; for (int i = 0; i < 7; i++) { if (THEME[i].hz) { nt_(at, THEME[i].ms, THEME[i].hz, 50); at += THEME[i].ms; } at += THEME[i].hold * 50; } }
static int boot_at(uint32_t in, int *shown, int *line)      // which picture it's up to
{
    int at = 0, f = 0; *shown = *line = 0; for (int i = 0; i < 7; i++) { if (THEME[i].shown >= 0) *shown = THEME[i].shown; if (THEME[i].line >= 0) *line = THEME[i].line; if (THEME[i].hz) { if ((int)in < at + THEME[i].ms) return f; at += THEME[i].ms; f++; } for (int k = 0; k < THEME[i].hold; k++) { if ((int)in < at + 50) return f; at += 50; f++; } } return f + ((int)in - at) / 50;
}
static void boot_draw(uint32_t in)
{
    int shown, lw; const int f = boot_at(in, &shown, &lw); box(0, 0, 128, 64, 0); const float up = f < 14 ? (14 - f) * (14 - f) * .14f : 0; const int gx = 64, gy = (int)(16 + up + 1.5f * sinf(f * .35f)); for (int y = -9; y <= 0; y++) { const int e = (int)sqrtf(81 - y * y + 6); box(gx - (e > 9 ? 9 : e), gy + y, (e > 9 ? 9 : e) * 2 + 1, 1, 1); } box(gx - 9, gy, 19, 12, 1);
    for (int k = 0; k < 4; k++) { const int x = gx - 9 + k * 5, dip = (k + f / 3) % 2 ? 1 : 0, h = 3 + dip; for (int y = 0; y <= h; y++) { const int e = 2 - y * 2 / h; box(x + 2 - e, gy + 11 + y, e * 2 + 1, 1, 1); } } const int look = f < 18 ? 0 : f < 26 ? -1 : f < 32 ? 1 : 0; box(gx - 5 + look, gy - 3, 3, 4, 0); box(gx + 3 + look, gy - 3, 3, 4, 0); box(gx - 2, gy + 4, 5, 3, 0);
    for (int x = 0; x < shown * 6; x++) for (int y = 0; y < 8; y++) if (PNAME[x] >> y & 1) box(4 + x * 2, 38 + y * 2, 2, 2, 1); if (lw) box(4, 56, lw, 1, 1); rim_(0, 0, 128, 64, -1);
}
static void sheet_(int gx, int gy, int f)      // the app's own little ghost, scared stiff
{
    static const uint8_t H[15] = { 3, 5, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 }; gx += f % 3 - 1; const int x0 = gx - 8; for (int y = 0; y < 15; y++) box(gx - H[y], gy + y, H[y] * 2 + 1, 1, 1); for (int c = 0; c < 15; c++) { const int k = (c + f / 2) % 4; dot(x0 + 1 + c, gy + 15, 1); if (k != 3) dot(x0 + 1 + c, gy + 16, 1); if (k < 2) dot(x0 + 1 + c, gy + 17, 1); } const int ay = f / 3 % 2 ? 10 : 8; for (int s = 0; s < 2; s++) { const int ax = s ? x0 + 16 : x0, o = s ? 1 : -1; box(ax, gy + ay, 1, 2, 1); box(ax + o, gy + (ay == 8 ? 7 : 11), 1, 2, 1); }
    for (int e = 0; e < 2; e++) { const int x = x0 + (e ? 10 : 3); box(x + 1, gy + 4, 2, 1, 0); box(x, gy + 5, 4, 4, 0); box(x + 1, gy + 9, 2, 1, 0); dot(x + (e ? 1 : 2), gy + 6, 1); } dot(x0 + 8, gy + 11, 0); box(x0 + 7, gy + 12, 3, 2, 0); dot(x0 + 8, gy + 14, 0);
}
static void alarm_draw(uint32_t in)      // PRESENCE DETECTED, the way the real one shouts it
{
    box(0, 0, 128, 64, 0); const int o = (int)(in / 60 % 8); for (int i = -8; i < 128; i += 8) { box(i + o, 0, 5, 1, 1); box(i + 8 - o, 63, 5, 1, 1); } for (int j = -8; j < 64; j += 8) { box(127, j + o, 1, 5, 1); box(0, j + 8 - o, 1, 5, 1); } if (in / 130 % 5 != 4) { Jm("PRESENCE", 5, 1, 1); Jm("DETECTED", 22, 1, 1); } sheet_(14, 41, (int)(in / 50)); sheet_(113, 41, (int)(in / 50) + 1); S("IT MOVED POOM", 64 - Sw("IT MOVED POOM") / 2, 45, 1); const int w = ir(cl(in / 900.f, 0, 1) * 66); rim_(29, 53, 70, 6, 0); box(31, 55, w, 2, 1);
}
