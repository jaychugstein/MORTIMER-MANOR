// The twelve things the little ghosts lost, sitting right where they were left, and a few props that need to be easy to make out. By Jay Chugstein. MIT License.
static const char *const LOST_P[12] = {
    "...####......./..#....#....##/..#....#...##./.########.##../.###########../.##########.../.########...../.########...../.########.....",
    "..#####../.#######./#########/###.#.###/#########/###.#.###/#########/.#######./..#####..",
    "..#######../..#######../..#######../..#######../..#######../.........../..#######../###########/.#########.",
    "...##.../...##.../..####../.######./.######./.######./.######./.######./.######./.######./.######./..####../...##.../...##...",
    "##########/##########/##.####.##/##.####.##/##########/#.######.#/##......##/##########/........../##########",
    "...#####.../..#.###.#../..#######../...##.##.../..#######../.##.###.##./##.......##/##.......##/##.......##/.##.....##./..#######../....###....",
    "..####../.#....#./..####../.#....#./#..##..#/#..##..#/#..##..#/.#....#./..####../########/.######./########",
    "#############/#.#########.#/##.#######.##/###.#####.###/####.###.####/#####...#####/#############/#############",
    "..#.#.#../..#.#.#.#/..#.#.#.#/#.#######/#########/.########/..#######/...#####./........./..#.#.#.#/..#######",
    ".##...##./.#######./..#.#.#../..##.##../..#####../.#######./##.###.##/##.###.##/..#####../.#######./.##...##.",
    "...###...../..#.###..../#######..../..####...##/..########./.##########/.###.....##/.#########./..#######..",
    "...##.../...##.../.######./########/##....##/##.##.##/##....##/########/########/.######." };
static const int8_t LOST_AT[12][2] = { {25, -6}, {4, -23}, {3, -28}, {4, -11}, {3, -39}, {10, -11}, {20, -18}, {14, -1}, {12, -14}, {12, 5}, {3, -6}, {12, -14} };
static void lostpic_(const char *p, int x, int y) { for (int k = 0; k < 2; k++) { int a = x, b = y; for (const char *c = p; *c; c++) { if (*c == '/') { a = x; b++; continue; } if (*c == '#') { if (k) dot(a, b, 1); else box(a - 1, b - 1, 3, 3, 0); } a++; } } }
static void lost_(int k, int x, int y, int seed)
{
    x += LOST_AT[k][0]; y += LOST_AT[k][1]; lostpic_(LOST_P[k], x, y); const int u = (int)((s_ms / 70 + seed * 5) % 34);      // it catches the light now and then
    if (u < 7) { const int r = u < 4 ? u : 6 - u, a = x + (k == 10 ? 14 : 10), b = y - (k == 10); box(a - r - 1, b - 1, r * 2 + 3, 3, 0); box(a - 1, b - r - 1, 3, r * 2 + 3, 0); box(a - r, b, r * 2 + 1, 1, 1); box(a, b - r, 1, r * 2 + 1, 1); }
}
// rows of black, then rows of white: how far each one goes either side of the middle
static void wide_(int X, int y, const uint8_t *w, int n) { for (int k = 0; k < 2; k++) for (int j = 0; j < n; j++) { const int q = w[j]; if (k) box(X - q, y + j, q * 2, 1, 1); else box(X - q - 1, y + j - 1, q * 2 + 2, 3, 0); } }
static void dummy_(int x, int y)      // a dressmaker's dummy: a neck, shoulders, a waist, hips, and one leg
{
    static const uint8_t W[24] = { 1, 2, 1, 2, 2, 2, 5, 7, 7, 7, 7, 6, 5, 5, 4, 4, 5, 6, 7, 7, 7, 7, 7, 7 }; const int X = x + 8, Y = y - 18; wide_(X, Y, W, 24); box(X - 2, y + 6, 4, 9, 0); box(X - 1, y + 6, 2, 7, 1); box(X - 6, y + 11, 12, 5, 0); line(X - 1, y + 11, X - 5, y + 14, 1); line(X, y + 11, X + 4, y + 14, 1);
    box(X - 2, Y + 3, 4, 1, 0); for (int q = 0; q < 2; q++) { const int d = q ? 1 : -1, b = X + (q ? 0 : -1); line(b + d * 4, Y + 9, b + d * 2, Y + 14, 0); line(b + d * 2, Y + 15, b + d * 4, Y + 23, 0); } line(X - 2, Y + 5, X - 5, Y + 8, 0); line(X + 1, Y + 5, X + 4, Y + 8, 0);      // seams, and a tape measure
}
static void coats_(int x, int y, int seed)      // a coat stand with a coat on it, and a hat on that. it looks like somebody. that's the trouble with coat stands
{
    static const uint8_t C[22] = { 3, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 7, 7, 7 }; const int X = x + 8, Y = y - 10, v = seed / 37 % 3; box(X - 2, y - 17, 4, 32, 0); box(X - 1, y - 16, 2, 30, 1); box(X - 6, y + 12, 12, 4, 0); box(X - 5, y + 14, 10, 1, 1); box(X - 3, y + 13, 6, 1, 1); wide_(X, Y, C, 22);
    line(X, Y + 1, X - 3, Y + 6, 0); line(X - 1, Y + 1, X + 2, Y + 6, 0); box(X - 4, Y + 5, 1, 14, 0); box(X + 3, Y + 5, 1, 14, 0); box(X - 1, Y + 7, 1, 15, 0); for (int k = 0; k < 3; k++) dot(X + 1, Y + 9 + k * 4, 0); box(X - 7, Y + 16, 3, 1, 0); box(X + 4, Y + 16, 3, 1, 0);
    if (v == 1) { box(X - 4, Y, 8, 3, 0); box(X - 3, Y, 6, 2, 1); box(X + 1, Y + 1, 3, 11, 0); box(X + 1, Y + 1, 2, 10, 1); box(X + 1, Y + 4, 2, 1, 0); box(X + 1, Y + 7, 2, 1, 0); }      // a scarf
    static const uint8_t H[3][8] = { { 3, 4, 4, 4, 0, 4, 7, 7 }, { 2, 4, 5, 5, 0, 5, 7, 6 }, { 4, 4, 4, 4, 4, 0, 4, 7 } }; wide_(X, y - 19, H[v], 8); for (int j = 0; j < 8; j++) if (!H[v][j]) box(X - 4, y - 19 + j, 8, 1, 0);
}
static void drillp_(int x, int y)      // a drill you turn by hand. nobody is
{
    const float a = s_ms / 900.f; box(x + 1, y - 17, 30, 33, 0); box(x + 3, y + 12, 26, 3, 1); box(x + 21, y - 14, 4, 26, 1); dot(x + 22, y - 6, 0); dot(x + 22, y + 6, 0);
    rim_(x + 7, y - 14, 14, 6, 1); box(x + 9, y - 12, 8, 2, 0); box(x + 10, y - 8, 6, 3, 1); box(x + 11, y - 5, 4, 1, 1);      // the head and the chuck
    for (int j = 0; j < 11; j++) { const int k = (j + (int)(s_ms / 160)) % 4, w = j < 9 ? 2 : j == 9 ? 1 : 0; box(x + 12 - w + 1, y - 3 + j, w * 2 + 1 - (w == 2), 1, 1); if (w == 2) { dot(x + 11 + k, y - 3 + j, 0); } }
    box(x + 5, y + 8, 17, 2, 1); box(x + 8, y + 10, 1, 2, 1); disc_(x + 27, y - 8, 4, 0); ring_(x + 27, y - 8, 3.6f, 1); line(x + 27, y - 8, x + 27 + ir(cosf(a) * 3), y - 8 + ir(sinf(a) * 3), 1); line(x + 27, y - 8, x + 27 - ir(cosf(a) * 3), y - 8 - ir(sinf(a) * 3), 1);
}
static void plantb_(int x, int y, int k, int seed)      // three plants nobody could mix up
{
    const int X = x + 8, Y = y + 15; const float t = s_ms / 1000.f + seed; 
    if (k == 0) {      // roses, on stems, with thorns
        static const int8_t P[4][2] = { {-5, -9}, {1, -19}, {6, -11}, {-3, -15} }; for (int q = 0; q < 2; q++) for (int i = 0; i < 3; i++) { const int sx = X + P[i][0] + ir(sinf(t + i) * .7f), sy = Y + P[i][1]; if (!q) { for (int j = 0; j < 14; j++) { const float u = j / 13.f; box(ir(X + (sx - X) * u * u) - 1, ir(Y + (sy - Y) * u) - 1, 3, 3, 0); } disc_(sx, sy - 1, 4.4f, 0); } else {
                for (int j = 0; j < 14; j++) { const float u = j / 13.f; const int a = ir(X + (sx - X) * u * u), b = ir(Y + (sy - Y) * u); dot(a, b, 1); if (j % 5 == 3) { const int d = (j / 5 + i) & 1 ? 1 : -1; box(a + d - (d < 0), b - 1, 2, 2, 1); dot(a + d * 3, b - 2, 1); } }
                disc_(sx, sy - 1, 3.2f, 1); dot(sx, sy - 1, 0); dot(sx + 1, sy - 2, 0); dot(sx - 1, sy - 2, 0); dot(sx - 2, sy, 0); dot(sx + 1, sy + 1, 0); dot(sx, sy + 1, 0); dot(sx + 2, sy, 0); } } box(X - 5, Y - 1, 11, 2, 0); box(X - 4, Y, 9, 1, 1);
    } else if (k == 1) {      // a fern: long arching fronds, all feathers
        for (int q = 0; q < 2; q++) for (int i = 0; i < 5; i++) { const float g = (i - 2) * .62f + sinf(t * 1.3f + i) * .04f, L = 21 - abs(i - 2) * 2, D = abs(i - 2) * 3.5f; float pa = X, pb = Y; for (int j = 1; j < 10; j++) { const float u = j / 9.f; const float a = X + sinf(g) * L * u, b = Y - cosf(g) * L * u + D * u * u; const float w = j < 3 ? 0 : 3.6f * (1.12f - u), c = cosf(g + D * u * .1f), d = sinf(g + D * u * .1f); if (!q) for (int m = -1; m < 2; m++) { line(ir(pa) + m, ir(pb), ir(a) + m, ir(b), 0); box(ir(a) - 2, ir(b) - 1, 5, 3, 0); } else { line(ir(pa), ir(pb), ir(a), ir(b), 1); if (w > .8f) { line(ir(a), ir(b), ir(a - c * w - d * -1), ir(b - d * w - c * -1), 1); line(ir(a), ir(b), ir(a + c * w + d), ir(b + d * w + c), 1); } } pa = a; pb = b; } }
    } else {      // a hosta: three big fat striped leaves
        static const float P[3][5] = { {0, -11, 0, 5, 7.5f}, {-6, -5, -1.05f, 4.2f, 7}, {6, -5, 1.05f, 4.2f, 7} }; for (int i = 0; i < 3; i++) { layer_(X + P[i][0], Y + P[i][1], 1, P[i][2] + sinf(t + i) * .05f, 0, 0); const float a = P[i][3], b = P[i][4]; PO(1, 0, -b, a * .7f, -b * .45f, a, b * .1f, a * .75f, b * .6f, 0, b, -a * .75f, b * .6f, -a, b * .1f, -a * .7f, -b * .45f); li_(0, -b * .6f, 0, b, 0); li_(-a * .55f, -b * .15f, -a * .45f, b * .6f, 0); li_(a * .55f, -b * .15f, a * .45f, b * .6f, 0); lay_(); }
    }
}
static void cattail_(int x, int y, int seed)      // brown velvet sausages on sticks
{
    static const int8_t P[3][2] = { {3, 24}, {8, 29}, {13, 21} }; for (int q = 0; q < 2; q++) { for (int i = 0; i < 3; i++) { const int s = ir(sinf(s_ms / 900.f + seed + i) * 1.2f), a = x + P[i][0], t = y + 15 - P[i][1]; if (!q) { line(a, y + 15, a + s, t, 0); line(a + 1, y + 15, a + s + 1, t, 0); line(a - 1, y + 15, a + s - 1, t, 0); box(a + s - 2, t + 2, 5, 10, 0); } else { line(a, y + 14, a + s, t, 1); box(a + s - 1, t + 3, 3, 8, 1); } }
        for (int d = -1; d < 2; d += 2) for (int j = 0; j < 9; j++) { const int a = x + 8 + d * (1 + j * j / 12), b = y + 14 - j; if (!q) box(a - 1, b - 1, 4, 3, 0); else box(a, b, 2, 1, 1); } }
}
static void water_(int x, int y)      // the fountain, once somebody has cheered the house up
{
    const int X = x + 32, Y = y - 32; for (int i = 0; i < 30; i++) { const float u = fmodf(s_ms / 900.f + i * .137f, 1), d = (i % 6 - 2.5f) / 2.5f; const int a = X + ir(d * 19 * u), b = Y + 9 - ir(sinf(u * PI * .62f) * 9) + ir(u * u * 26); box(a - 1, b - 1, 3, 4, 0); box(a, b, 1, 2, 1); }
    for (int i = 0; i < 3; i++) { const float u = fmodf(s_ms / 1400.f + i / 3.f, 1); for (int k = 0; k < 40; k++) { const float g = k * PI / 20; const int a = X + ir(cosf(g) * 25 * u), b = Y + 31 + ir(sinf(g) * 5 * u); if (k & 1) dot(a, b, 0); } }
}
