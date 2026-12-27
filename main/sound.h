// Every sound in Mortimer Manor. One small buzzer, so one clean voice at a time. All of it made for this game. By Jay Chugstein. MIT License.
static uint32_t a_till; static int a_imp;
typedef struct { uint32_t at; uint16_t ms, f; uint8_t v; } hit_t; static hit_t s_hits[24]; static int s_hitn;      // what's been played lately. the lights read this
static void hear_(int in, int ms, int f0, int f1, int vol, int kind) { if (f0 < 0) { for (int i = 0; i < 24; i++) if ((int32_t)(s_hits[i].at - s_ms) > 0) s_hits[i].v = 0; } else if (ms > 24) { s_hits[s_hitn] = (hit_t){ s_ms + in + 26, ms, (f0 + f1) / 2, vol }; s_hitn = (s_hitn + 1) % 24; } snd(in, ms, f0, f1, vol, kind); }
#define snd hear_
#define P_ 9      /* a pluck, like a music box */
#define G_ 1      /* a glide */
static bool st_(int imp, int ms) { if (SV.opt & O_MUTE) return false; if ((int32_t)(a_till - s_ms) > 0 && imp < a_imp) return false; a_imp = imp; a_till = s_ms + ms; if (imp > 1) snd(0, 0, -1, 0, 0, 0); return true; }      // little ticks go on top of whatever's playing. only something big clears the air first
static void nt_(int in, int ms, int f, int v) { snd(in, ms, f, f, v, P_); } static void gl_(int in, int ms, int a, int b, int v) { snd(in, ms, a, b, v, G_); }
static int hz_(int n) { static const uint16_t H[12] = { 1047, 1109, 1175, 1245, 1319, 1397, 1480, 1568, 1661, 1760, 1865, 1976 }; const int o = n / 12; return o >= 2 ? H[n % 12] * 4 : o ? H[n % 12] * 2 : H[n % 12]; }      // 0 is a C
static void run_(const int8_t *n, int c, int step, int v) { for (int i = 0; i < c; i++) if (n[i] >= 0) nt_(i * step, i == c - 1 ? step * 4 : step + 40, hz_(n[i]), v); }
// little things
static void a_tick(void) { if (st_(1, 26)) nt_(0, 26, 1760, 28); }
static void a_yes(void) { if (st_(3, 170)) { nt_(0, 60, 1175, 40); nt_(70, 130, 1661, 44); } }
static void a_no(void) { if (st_(3, 120)) gl_(0, 120, 1245, 880, 34); }
static void a_step(int k) { if (st_(0, 14)) nt_(0, 14, k & 1 ? 620 : 540, 13); }
static void a_bump(void) { if (st_(1, 40)) gl_(0, 40, 520, 430, 24); }
static void a_blip(int who, int c) { static const int16_t B[] = { 1400, 2200, 900, 1250, 1900, 760, 2000, 2350, 1050, 1500, 1900 }; if (st_(1, 22)) nt_(0, 22, B[who % 11] + (c * 37 % 7) * 30, 18); }
static void a_door(void) { if (st_(4, 330)) { for (int i = 0; i < 7; i++) gl_(i * 38, 30, 700 + (i * 53 % 5) * 45, 760 + (i * 31 % 4) * 50, 22); nt_(300, 40, 430, 40); } }      // a long creak and a click
static void a_locked(void) { if (st_(4, 220)) for (int i = 0; i < 3; i++) nt_(i * 70, 30, i & 1 ? 700 : 560, 44); }
static void a_unlock(void) { if (st_(5, 360)) { nt_(0, 30, 880, 44); nt_(80, 30, 1175, 44); gl_(160, 60, 620, 1400, 40); nt_(240, 110, 2093, 46); } }
static void a_coin(int k) { if (st_(6, 700)) { static const int8_t N[8] = { 7, 9, 11, 12, 14, 16, 18, 19 }; for (int i = 0; i < 5; i++) nt_(i * (74 - i * 9), 30, 2700 + (i & 1) * 420, 40 - i * 4); nt_(330, 340, hz_(N[k & 7]), 44); } }      // it lands, and rings, and settles
static void a_spin(void) { if (st_(5, 1500)) for (int i = 0; i < 22; i++) gl_(i * 62, 44, 470 + (i * 7 % 5) * 26, 520 + (i * 7 % 5) * 26, 26); }      // stone on stone
static void a_paper(void) { if (st_(4, 200)) for (int i = 0; i < 6; i++) gl_(i * 28, 16, 2600 + (i * 47 % 5) * 160, 3200, 15); }
static void a_gold(void) { if (st_(3, 150)) { nt_(0, 40, 2637, 38); nt_(46, 100, 3136, 40); } }
static void a_jewel(int set) { static const int8_t N[4][5] = { { 9, 14, 13, 17, 21 }, { 5, 12, 10, 16, 19 }, { 7, 11, 14, 13, 23 }, { 12, 19, 18, 21, 26 } }; if (st_(6, 700)) run_(N[set & 3], 5, 85, 46); }
static void a_item(void) { static const int8_t N[] = { 2, 9, 8, 14, -1, 20 }; if (st_(6, 800)) run_(N, 6, 92, 46); }
static void a_set(void) { static const int8_t N[] = { 14, 9, 14, 17, 16, 21, -1, 20, 26 }; if (st_(7, 1300)) run_(N, 9, 105, 48); }      // a whole set
static void a_huh(void) { if (st_(4, 300)) { gl_(0, 90, 900, 1500, 36); gl_(120, 160, 1500, 1350, 34); } }
static void a_ring(void) { if (st_(3, 640)) { for (int i = 0; i < 7; i++) snd(i * 47, 26, 700 + i * 397 % 900, 420, 24, 4); gl_(350, 120, 392, 523, 20); gl_(490, 130, 523, 440, 16); } }      // a crackle, and somebody nearly saying something
static void a_alarm(void) { if (st_(8, 1500)) for (int i = 0; i < 4; i++) gl_(i * 360, 320, 700, 2300, 46); }
static void a_ask(void) { if (st_(4, 330)) { gl_(0, 130, 290, 520, 30); gl_(170, 120, 620, 1040, 28); } }
static void a_boo(void) { if (st_(6, 420)) { gl_(0, 70, 2800, 1200, 52); gl_(80, 330, 1300, 2300, 46); } }
static void a_drip(void) { if (st_(0, 60)) gl_(0, 50, 1500, 2600, 14); }
static void a_far(int k) { if (!st_(0, 900)) return; switch (k % 5) { case 0: gl_(0, 500, 640, 560, 10); break; case 1: nt_(0, 60, 500, 16); nt_(420, 60, 470, 14); nt_(760, 60, 500, 12); break; case 2: gl_(0, 260, 1700, 2050, 9); gl_(280, 400, 2050, 1500, 9); break; case 3: for (int i = 0; i < 8; i++) nt_(i * 90, 12, 900 + i * 14, 10); break; default: nt_(0, 380, hz_(9), 10); nt_(420, 420, hz_(8), 10); } }      // somewhere else in the house
static void a_thunder(void) { if (st_(5, 700)) { snd(0, 160, 1500, 500, 46, 4); snd(140, 520, 420, 300, 30, 4); } }
static void a_slam(void) { if (st_(7, 260)) { snd(0, 110, 700, 300, 55, 4); nt_(20, 90, 420, 55); nt_(150, 60, 440, 30); } }
// the gear
static void a_deploy(void) { if (st_(6, 520)) { nt_(0, 26, 880, 44); nt_(60, 26, 1175, 44); gl_(110, 330, 500, 2400, 40); nt_(450, 60, 2794, 44); } }
static void a_away(void) { if (st_(5, 260)) { gl_(0, 190, 1900, 520, 34); nt_(200, 40, 700, 36); } }
static void a_wail(int k) { static const int16_t W[G_N][3] = { {1800, 2500, 1900}, {800, 1500, 700}, {1319, 1661, 1245}, {2100, 2700, 1700}, {700, 1000, 620}, {1500, 2300, 1300}, {2350, 2800, 2350}, {900, 1150, 760}, {1250, 2100, 1000} }; if (st_(6, 530)) { gl_(0, 190, W[k][0], W[k][1], 42); gl_(195, 330, W[k][1], W[k][2], 40); } }
static void a_suck(float m, int t) { if (!st_(2, 84)) return; const float f = 620 + 1900 * m; gl_(0, 84, (int)(f * (.92f + .08f * sinf(t * .9f))), (int)(f * 1.22f), 26 + (int)(20 * m)); }
static void a_slip(void) { if (st_(3, 170)) gl_(0, 170, 1500, 700, 36); }
static void a_shake(int n) { static const int16_t N[] = { 2217, 2637, 2489, 2960, 2794, 3322, 3136, 3729 }; if (st_(3, 130)) { nt_(0, 34, N[n & 7], 50); nt_(40, 90, N[(n + 1) & 7], 46); } }
static void a_tell(void) { if (st_(3, 90)) { nt_(0, 20, 3136, 34); nt_(60, 20, 3136, 34); } }
static void a_vanish(void) { if (st_(4, 380)) gl_(0, 380, 2400, 500, 40); }
static void a_gulp(int k) { static const int8_t N[G_N][4] = { {6, 3, 10, 15}, {5, 9, 4, 14}, {9, 12, 8, 17}, {10, 14, 13, 22}, {2, 7, 5, 11}, {12, 9, 16, 21}, {14, 17, 14, 19}, {4, 8, 7, 16}, {8, 11, 14, 20} }; if (!st_(8, 1850)) return; for (int i = 0; i < 5; i++) gl_(i * 130, 120, 420 + i * 90, 640 + i * 130, 46); gl_(690, 190, 900, 4200, 54); gl_(895, 70, 1100, 180, 58); for (int i = 0; i < 4; i++) nt_(1010 + i * 125 + (i == 3) * 60, i == 3 ? 460 : 120, hz_(N[k][i]), 48); }
static void a_scan(float u) { if (st_(2, 60)) gl_(0, 40, 1300 + (int)(u * 900), 1360 + (int)(u * 900), 22); }
static void a_scanned(void) { if (st_(6, 420)) { nt_(0, 60, 1568, 44); nt_(80, 60, 1568, 44); nt_(180, 220, 2489, 46); } }
static void a_static(float near, uint32_t r) { if (!st_(1, 34)) return; if ((r & 255) < near * 230) gl_(0, 34, 700 + (r >> 8) % 500, 900 + (r >> 9) % 700, 18 + (int)(near * 20)); else nt_(0, 10 + (r >> 8) % 14, 300 + (r >> 11) % 2600, 13); }      // chatter: the more it finds, the more it sounds like talking
static void a_word(int c) { if (st_(4, 150)) { gl_(0, 70, 620 + (c * 71 % 9) * 60, 820 + (c * 37 % 9) * 60, 42); gl_(74, 70, 860 + (c * 53 % 7) * 60, 640, 36); } }
// machines
static void a_spark(float u) { if (st_(3, 60)) { nt_(0, 16, 1800 + (int)(u * 1400), 44); nt_(24, 20, 700, 40); } }
static void a_power(void) { if (st_(8, 1500)) { nt_(0, 60, 440, 55); gl_(120, 900, 480, 1760, 40); static const int8_t N[] = { 9, 14, 18, 21 }; for (int i = 0; i < 4; i++) nt_(1050 + i * 90, i == 3 ? 400 : 110, hz_(N[i]), 46); } }
static void a_hum(int up) { if (st_(3, 190)) gl_(0, 180, up ? 480 : 560, up ? 520 : 510, 20); }
static void a_ding(void) { if (st_(5, 600)) { nt_(0, 500, 2093, 46); nt_(6, 480, 1568, 30); } }
static void a_bell(void) { if (st_(6, 1100)) { nt_(0, 900, 1319, 52); nt_(4, 700, 1976, 30); } }
static void a_bigbell(void) { if (st_(8, 1900)) { nt_(0, 1700, 587, 55); nt_(3, 1300, 880, 34); nt_(6, 900, 1397, 22); } }
static void a_drain(void) { if (st_(6, 1300)) for (int i = 0; i < 14; i++) gl_(i * 90, 70, 1500 - i * 70, 900 - i * 30, 34); }
static void a_seal(int k) { static const int8_t N[3] = { 9, 14, 21 }; if (st_(6, 420)) { nt_(0, 40, 480, 55); nt_(70, 340, hz_(N[k]), 48); } }
static void a_open(void) { if (st_(8, 1900)) { for (int i = 0; i < 16; i++) gl_(i * 60, 46, 440 + i * 9, 480 + i * 12, 34); nt_(1010, 300, hz_(9), 46); nt_(1180, 300, hz_(8), 46); nt_(1360, 500, hz_(14), 48); } }
static void a_free(void) { if (st_(8, 2600)) { gl_(0, 700, 500, 2600, 44); for (int i = 0; i < 9; i++) { static const int8_t N[9] = { 7, 12, 10, 16, 14, 19, 17, 24, 21 }; gl_(760 + i * 190, 130, hz_(N[i]), (int)(hz_(N[i]) * 1.5f), 38 - i * 2); } } }
static void a_new(int k) { static const int8_t N[8] = { 0, 4, 9, 7, 11, 16, 14, 19 }; if (st_(8, 2500)) { for (int i = 0; i < 8; i++) nt_(900 + i * 190, i == 7 ? 700 : 240, hz_(N[i] + k * 2), 44); gl_(0, 800, 480, 720, 18); } }      // a room gets its shine back
static void a_reel(void) { if (st_(6, 2600)) { for (int i = 0; i < 3; i++) nt_(i * 750, 90, i == 2 ? 1760 : 1175, 46); for (int i = 0; i < 26; i++) nt_(30 + i * 84, 8, 2600 + (i & 1) * 500, 9); gl_(2260, 260, 900, 2400, 34); } }
static void a_ticks(void) { if (st_(5, 3400)) { for (int i = 0; i < 5; i++) nt_(i * 500 + 60, 24, i & 1 ? 1319 : 1760, 38); nt_(2620, 700, 587, 40); } }      // and then it doesn't
static void a_moo(void) { if (st_(6, 800)) { gl_(0, 260, 620, 930, 52); gl_(264, 480, 930, 880, 52); } }      // the hunting horn
static void a_crown(void) { static const int8_t N[] = { 14, 14, 21, 20, 17, 26 }; if (st_(7, 900)) run_(N, 6, 120, 46); }
static void a_key(int k) { static const int8_t N[4] = { 9, 14, 16, 21 }; if (st_(4, 300)) nt_(0, 300, hz_(N[k & 3]), 48); }      // the piano: left, down, up, right
// tunes. played a note at a time by the clock, so nothing else has to wait
typedef struct { const int8_t *n; int c, step; bool loop; int vol; } tune_t; static tune_t s_tune; static uint32_t s_tune0; static int s_tunei;
static const int8_t TU_MANOR[] = { 14,21,17, 14,22,17, 13,21,16, 13,19,16, 14,17,21, 26,25,21, 22,19,16, 14,-1,-1,  17,21,24, 23,20,17, 16,19,22, 21,18,15, 14,17,20, 19,16,13, 14,9,5, 2,-1,-1 };
static const int8_t TU_EDIE[] = { 19,-1,16,12,14,-1,16,-1,-1,19,-1,-1, 21,-1,19,16,12,-1,14,-1,-1,-1,-1,-1, 19,-1,16,12,14,-1,17,-1,-1,16,-1,-1, 14,-1,11,14,12,-1,-1,-1,-1,-1,-1,-1 };      // her lullaby. the music box has it, and so does the ending
static const int8_t TU_WHISTLE[] = { 26,-1,24,26,29,-1,26,24, 21,-1,22,24,26,-1,-1,-1, 24,-1,22,24,28,-1,24,22, 21,19,17,19,14,-1,-1,-1 };      // when a room's all his
static void a_calm(void) { static const int8_t N[] = { 14, 17, 21, -1, 24, 26, 29 }; if (st_(5, 800)) run_(N, 7, 70, 40); }
static const int8_t TU_LADY[] = { 9,-1,8,9,-1,15,14,-1, 9,-1,8,9,-1,17,16,-1, 9,-1,8,9,-1,20,19,14, 15,14,13,12,11,10,9,8 };
static void tune_(const int8_t *n, int c, int step, bool loop, int vol) { s_tune = (tune_t){ n, c, step, loop, vol }; s_tune0 = s_ms; s_tunei = 0; } static void hush_(void) { s_tune.n = NULL; }
static void tunes_(void)      // every note is booked a little ahead of time, so the beat doesn't wobble with the picture
{
    if (!s_tune.n) return; for (int g = 0; g < 4; g++) { if (s_tunei >= s_tune.c) { if (!s_tune.loop) { if ((int32_t)(s_ms - s_tune0) >= s_tune.c * s_tune.step) hush_(); return; } s_tune0 += s_tune.c * s_tune.step; s_tunei = 0; } const int32_t in = (int32_t)(s_tune0 + s_tunei * s_tune.step - s_ms); if (in > 70) return; const int n = s_tune.n[s_tunei++];
        if (n >= 0 && in > -200 && !(SV.opt & O_MUTE) && (a_imp < 2 || (int32_t)(a_till - s_ms) <= in)) snd(in > 0 ? in : 0, s_tune.step * 3, hz_(n), hz_(n), s_tune.vol, P_); }
}
#define TUNE(t, step, loop, vol) tune_(t, (int)sizeof t, step, loop, vol)
// the quiet moments in the story
static void a_out(void) { if (st_(5, 900)) { snd(0, 220, 900, 500, 18, 4); gl_(260, 600, 1568, 1175, 20); } }      // a candle, and somebody with it
static void a_twink(void) { if (st_(4, 700)) { static const int8_t N[4] = { 19, 26, 24, 28 }; for (int i = 0; i < 4; i++) nt_(i * 130, i == 3 ? 380 : 170, hz_(N[i]), 30); } }
static void a_poof(int i) { static const int8_t N[6] = { 14, 12, 9, 8, 5, 2 }; if (st_(4, 330)) { gl_(0, 90, 700, 1500, 26); nt_(80, 330, hz_(N[i % 6]), 34); } }
static void a_beep(void) { if (st_(4, 160)) { nt_(0, 70, 2489, 40); nt_(90, 60, 2489, 26); } }
