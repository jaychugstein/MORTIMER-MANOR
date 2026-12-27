// Ghosts you can't see. The nine lights pull towards them, and so does the ticking. By Jay Chugstein. MIT License.
static float s_rx, s_ry, s_rtx, s_rty; static int s_rroom = -1, s_rg = -1, s_flee; static uint32_t s_showt, s_rnext, s_dash, s_rin;
static bool ante_sp(void) { return s_sp >= 20 && s_sp < 30; }
static int roamer(void) { const int g = ghost_in(SV.room); return g ? g : ante_sp() ? s_sp : 0; }      // the ones that go invisible. the little ones only hide in things
static bool seen_(void) { if (ghost_in(SV.room) == G_LADY) return true; if (!roamer()) return true; if (lamp() && hypotf(s_rx - s_px - 8, s_ry - s_py - 8) < 74 && s_ms / 33 % 9 < 2) return true; const int32_t d = (int32_t)(s_showt - s_ms); return d > 0 && (d > 520 || (s_ms / 45) % 2); }
static float far_(void) { return hypotf(s_rx - s_px - 8, s_ry - s_py - 8); }
static bool close_(void) { return !roamer() || ghost_in(SV.room) == G_LADY || (far_() < 46 + cl((s_ms - s_rin) / 1000.f - 22, 0, 60) && (int32_t)(s_ms - s_dash) >= 0); }
static void run_off(void)      // somewhere he can walk to, and not near him
{
    static uint8_t q[600][2]; static uint32_t was[24]; memset(was, 0, sizeof was); int a = 0, b = 0, n = 0; q[b][0] = s_kx; q[b++][1] = s_ky; was[s_ky] |= 1u << s_kx; while (a < b) { const int x = q[a][0], y = q[a++][1]; static const int8_t X[4] = { 0, 0, -1, 1 }, Y[4] = { -1, 1, 0, 0 }; for (int k = 0; k < 4; k++) { const int c = x + X[k], d = y + Y[k]; if (b < 600 && walk_ok(SV.room, c, d) && !(was[d] >> c & 1)) { was[d] |= 1u << c; q[b][0] = c; q[b++][1] = d; } } }
    float best = -1; for (int i = 0; i < 5; i++) { const int k = (int)(rnd() * (b - .01f)); const float d = hypotf(q[k][0] * 16 - s_px, q[k][1] * 16 - s_py) + rnd() * 60; if (d > best) { best = d; n = k; } } s_rtx = q[n][0] * 16 + 8; s_rty = q[n][1] * 16 + 8;
}
static void show_(int ms) { s_showt = s_ms + ms; }
static void a_geig(float near) { if (st_(0, 14)) nt_(0, 12, 900 + (int)(near * 1500), 14 + (int)(near * 18)); }
static void a_giggle(void) { if (st_(4, 330)) { for (int i = 0; i < 4; i++) gl_(i * 76, 54, 2200 + (i & 1) * 300, 2700 - (i & 1) * 260, 34); } }
static void popup_(int x, int y, const char *s);
static void haunt_step(bool busy)
{
    const int g = roamer(); if (!g) { s_rroom = -1; return; } if (s_rroom != SV.room || s_rg != g) { s_rroom = SV.room; s_rg = g; s_rin = s_ms; if (g < G_N) ghost_spot(g, &s_rx, &s_ry); else { s_rx = s_spx; s_ry = s_spy; } s_rtx = s_rx; s_rty = s_ry; s_rnext = s_ms + 5000; s_dash = s_ms; static const uint8_t N[G_N] = { 0, 0, 0, 1, 1, 2, 2, 1, 0 }; s_flee = g < G_N ? N[g] : g > 20; if (g >= 20) { show_(700); s_rnext = s_ms; } }
    if (g == G_LADY) return; if (busy) { if ((int32_t)(s_showt - s_ms) > 0) show_(700); s_rin = s_ms; return; }
    const float dx = s_rtx - s_rx, dy = s_rty - s_ry, d = hypotf(dx, dy), v = ((int32_t)(s_dash - s_ms) > 0 ? 120 : 24) * s_dt; const float D = far_(); if (d > v) { if (D > 40 || (int32_t)(s_dash - s_ms) > 0) { s_rx += dx / d * v; s_ry += dy / d * v; } } else { s_rx = s_rtx; s_ry = s_rty; }      // it holds its breath when you're close
    if (D < 44 && s_flee > 0 && (int32_t)(s_ms - s_dash) >= 0 && s_ms - s_rin > 900) { s_flee--; popup_((int)s_rx, (int)s_ry - 12, "HEE HEE!"); a_giggle(); s_dash = s_ms + 1100; run_off(); s_rnext = s_ms + 9000; } else if (D > 70 && (int32_t)(s_ms - s_rnext) >= 0) { s_rnext = s_ms + 6000 + (int)(rnd() * 4000); run_off(); }
    const float near = cl(1.1f - D / 170, 0, 1); static uint32_t tk; if (s_ms - tk > (uint32_t)(1150 - 950 * near)) { tk = s_ms; a_geig(near); } static uint32_t gl; if (s_ms - gl > (s_ms - s_rin > 40000 ? 2500 : 5200) && D < (s_ms - s_rin > 40000 ? 400 : 100)) { gl = s_ms; show_(s_ms - s_rin > 40000 ? 600 : 180); }      // a glimpse. and if you're really stuck, a better one
}
static int haunted(float *x, float *y)      // what the lights are pulling towards: 1 a ghost you can't see, 2 a little one hiding in something
{
    if (!ev(E_GEAR)) { const int a = !ev(E_CASE) ? A_CASE : !ev(E_COATS) && SV.room != R_DINING ? A_COATS : A_DBELL; const room_t *Q = &ROOM[SV.room]; for (int i = Q->t0; i < Q->t0 + Q->tn; i++) if (THING[i].act == a) { *x = THING[i].x * 16 + THING[i].w * 8; *y = THING[i].y * 16 + 8; return 3; } return 0; } if (ghost_in(SV.room) == G_LADY) return 0; if (roamer()) { *x = s_rx; *y = s_ry; return 1; } if (s_sp >= 0) return 0; const room_t *R = &ROOM[SV.room]; for (int i = R->t0; i < R->t0 + R->tn; i++) if (THING[i].has == H_SPIRIT && !got_(&THING[i])) { *x = THING[i].x * 16 + THING[i].w * 8; *y = THING[i].y * 16 + 8; return 2; } for (int i = R->t0; i < R->t0 + R->tn; i++) if (THING[i].has == H_KEEP && !got_(&THING[i])) { *x = THING[i].x * 16 + THING[i].w * 8; *y = THING[i].y * 16 + 8; return 4; } return 0;
}
