// Four of the little ghosts won't just come out. One hides, one knocks, one wants a joke, and one's nearly asleep. By Jay Chugstein. MIT License.
static int s_tw, s_twn, s_twr, s_twmiss; static uint32_t s_twt, s_twb;      // which thing it's in. a counter, a round, how many tries, and when this bit started
static void a_knock(void) { a_till = 0; if (st_(6, 90)) { snd(0, 40, 700, 300, 54, 4); nt_(0, 60, 392, 50); } }
static void tw_go(int m) { s_mode = m; s_twn = s_twr = s_twmiss = 0; s_twt = s_twb = s_ms; }
static void tw_win(const char *say) { s_mode = M_WALK; q_wait(200); q_say(W_NONE, say); q_scene(SC_ALARM); q_((step_t){ .op = Q_CALL, .f = NULL, .a = 99, .ms = s_tw }); }
static void tw_quit(void) { s_mode = M_WALK; a_no(); hush_(); }
static bool wiggle_(uint32_t from, uint32_t ms) { return s_ms - from < ms && s_ms / 40 & 1; }
// ---- hattie. three hats, one ghost
static uint8_t s_slot[3], s_hx, s_ha, s_hb; static int s_hs, s_hsw;      // where each hat is, the one she's under, the two that are swapping. what's happening, and how many swaps are left
enum { HT_SHOW, HT_MIX, HT_PICK, HT_LIFT };
static void hats_start(void) { for (int i = 0; i < 3; i++) s_slot[i] = i; s_hx = (uint8_t)(rnd() * 2.99f); s_hs = HT_SHOW; s_twt = s_ms; s_twn = 1; s_hsw = 4 + s_twr * 3; a_giggle(); }
static void hats_go(void) { tw_go(M_HATS); hats_start(); }
static void tophat_(int x, int y) { box(x - 15, y - 5, 31, 7, 0); box(x - 10, y - 25, 21, 24, 0); box(x - 14, y - 4, 29, 4, 1); box(x - 9, y - 24, 19, 21, 1); box(x - 9, y - 9, 19, 3, 0); }
static int mixms_(void) { return s_twr ? 270 : 380; }
static void hats_step(uint8_t hit)
{
    const uint32_t in = s_ms - s_twt; if (hit & K_B) { tw_quit(); return; } switch (s_hs) {
    case HT_SHOW: if (in > 1900) { s_hs = HT_MIX; s_twt = s_ms; s_ha = (uint8_t)(rnd() * 2.99f); s_hb = (s_ha + 1 + (rnd() < .5f)) % 3; a_door(); } break;
    case HT_MIX: if ((int)in > mixms_() + 50) { for (int i = 0; i < 3; i++) s_slot[i] = s_slot[i] == s_ha ? s_hb : s_slot[i] == s_hb ? s_ha : s_slot[i]; s_twt = s_ms; if (--s_hsw <= 0) { s_hs = HT_PICK; a_ask(); } else { s_ha = (uint8_t)(rnd() * 2.99f); s_hb = (s_ha + 1 + (rnd() < .5f)) % 3; a_bump(); } } break;
    case HT_PICK: if (hit & (K_L | K_R)) { s_twn = (s_twn + (hit & K_R ? 1 : 2)) % 3; a_tick(); } if (hit & K_A) { s_hs = HT_LIFT; s_twt = s_ms; if (s_slot[s_hx] == s_twn) { a_boo(); } else { a_huh(); s_twmiss++; } } break;
    default: if (in > 1500) { if (s_slot[s_hx] == s_twn) { if (++s_twr >= 2) { tw_win("You found her twice! She takes her hat, tips it to you, and tumbles right out."); return; } hats_start(); } else hats_start(); } }
}
static void hats_draw(void)
{
    const uint32_t in = s_ms - s_twt; box(0, 0, 128, 64, 0); box(0, 46, 128, 1, 1); for (int x = 0; x < 128; x += 8) box(x, 48, 4, 1, 1); const float u = s_hs == HT_MIX ? ease(cl(in / (float)mixms_(), 0, 1)) : 0; const int sl = s_slot[s_hx]; const bool won = s_hs == HT_LIFT && sl == s_twn;
    for (int back = 1; back >= 0; back--) for (int i = 0; i < 3; i++) {      // the one going behind first
        const int s = s_slot[i]; const bool mv = s_hs == HT_MIX && (s == s_ha || s == s_hb), bh = mv && s == s_ha; if ((bh ? 1 : 0) != back) continue; float x = 24 + s * 40, y = 45; if (mv) { x += (s == s_ha ? s_hb - s_ha : s_ha - s_hb) * 40 * u; y += sinf(u * PI) * (bh ? -13 : 0); } float up = 0; if (s_hs == HT_SHOW && i == s_hx) up = in < 1400 ? ease(in / 260.f) : 1 - ease((in - 1400) / 260.f); if (s_hs == HT_LIFT && s == s_twn) up = ease(in / 200.f);
        if (up > 0 && i == s_hx) { s_t = s_ms / 33; s_look = 0; s_scared = won; s_blink = s_ms % 900 < 90; ghost_(G_SPIRIT, 2, x, 37 - up * 2, .82f, 0, 0, 0); s_scared = false; } else if (up > .5f) { const int a = (int)(in / 14); dot(ir(x) + ir(qs_(a * 5) * 4), 42 - a / 3, 1); dot(ir(x) + 2 + ir(qs_(a * 5) * 4), 41 - a / 3, 1); } tophat_(ir(x), ir(y - up * 19)); }
    if (s_hs == HT_PICK) { const int x = 24 + s_twn * 40, y = 14 - (int)(s_ms / 220 & 1); for (int j = 0; j < 4; j++) box(x - 3 + j, y - 4 + j, 7 - j * 2, 1, 1); box(x - 1, y - 8, 3, 4, 1); } const char *s = s_hs == HT_SHOW ? "Keep your eyes on her!" : s_hs == HT_MIX ? "Round and round..." : s_hs == HT_PICK ? "Which hat?  A: lift it" : won ? "THERE SHE IS!" : "Just a moth."; T(s, 64 - Tw(s) / 2, 54, 1); for (int i = 0; i < 2; i++) { ring_(119 - (1 - i) * 8, 5, 2.4f, 1); if (i < s_twr || (won && i == s_twr)) disc_(119 - (1 - i) * 8, 5, 2, 1); }
}
// ---- knocks. she knocks, you knock back. the last one she leaves for you to finish
static const uint16_t KN[3][6] = { { 0, 420 }, { 0, 300, 860 }, { 0, 340, 510, 680, 1020 } }; static const uint8_t KNN[3] = { 2, 3, 5 }, KNA[3] = { 2, 3, 2 };
static uint32_t s_knt; static int s_kns; enum { KN_HER, KN_YOU, KN_OK, KN_BAD };
static void knock_her(void) { s_kns = KN_HER; s_twt = s_ms + 700; s_twn = 0; }
static void knock_go(void) { tw_go(M_KNOCK); knock_her(); }
static void knock_step(uint8_t hit)
{
    if (hit & K_B) { tw_quit(); return; } const int32_t in = (int32_t)(s_ms - s_twt); switch (s_kns) {
    case KN_HER: if (s_twn < KNN[s_twr] && in >= KN[s_twr][s_twn]) { a_knock(); s_knt = s_ms; s_twn++; } if (s_twn >= KNN[s_twr] && s_ms - s_knt > 420) { s_kns = KN_YOU; s_twt = s_ms; s_twn = 0; } break;
    case KN_YOU: if (hit & K_A) { a_knock(); s_knt = s_ms; s_twn++; } if (s_twn && s_ms - s_knt > 1000) { const bool ok = s_twn == KNA[s_twr]; s_kns = ok ? KN_OK : KN_BAD; s_twt = s_ms; if (ok) { a_giggle(); } else { a_huh(); s_twmiss++; } } else if (!s_twn && in > 7000) knock_her(); break;
    case KN_OK: if (in > 1100) { if (++s_twr >= 3) { tw_win("The door flies open. She curtsies. Finally, somebody with manners."); return; } knock_her(); } break; default: if (in > 1300) knock_her(); }
}
static void knock_draw(void)
{
    box(0, 0, 128, 64, 0); const bool k_ = wiggle_(s_knt, 130), her = s_kns == KN_HER; const int q = k_ ? 1 : 0, X = 64; for (int y = 0; y < 50; y += 8) for (int x = (y / 8 & 1) * 8; x < 128; x += 16) if (x + 15 < 32 || x > 96) rim_(x, y, 15, 7, 0); box(X - 30, 0, 61, 50, 0); rim_(X - 28, -3, 57, 54, 1); rim_(X - 24 + q, 1, 49, 49, 0); rim_(X - 20 + q, 5, 41, 41, 0); const float up = s_ms - s_knt < 130 ? (s_ms - s_knt) / 130.f : 1;
    disc_(X + q, 17, 4, 1); disc_(X + q, 16, 1.4f, 0); const int ry = 25 - ir((up < 1 ? 1 - up : 0) * 6); ring_(X + q, ry, 6.4f, 1); ring_(X + q, ry, 5.2f, 1); disc_(X + q, ry + 6, 2.4f, 1);
    if (s_ms - s_knt < 240) { const int s = her ? 1 : -1; for (int i = 0; i < 3; i++) { const float a = -1 + i, r = 14 + (s_ms - s_knt) / 14.f; ln_(X + s * r, 24 + a * r * .5f, X + s * (r + 6), 24 + a * (r + 6) * .5f, 1); } } if (s_kns == KN_OK) { box(X - 9, 34, 19, 9, 0); rim_(X - 9, 34, 19, 9, 0); for (int e = -1; e < 2; e += 2) { disc_(X + e * 4, 38, 1.6f, 1); } }
    box(0, 51, 128, 13, 0); box(0, 51, 128, 1, 1); if (s_kns == KN_YOU && s_twn) { for (int i = 0; i < s_twn && i < 9; i++) disc_(64 - (s_twn - 1) * 6 + i * 12, 58, 3, 1); } else { const char *s = her ? "Listen..." : s_kns == KN_YOU ? s_twr == 2 ? s_twmiss ? "TWO MORE!  A: knock" : "Finish it!  A: knock" : "Your turn.  A: knock" : s_kns == KN_OK ? "Tee hee!" : "Not quite. Listen again."; T(s, 64 - Tw(s) / 2, 55, 1); } for (int i = 0; i < 3; i++) { ring_(119, 5 + i * 8, 2.4f, 1); if (i < s_twr || (i == s_twr && s_kns == KN_OK)) disc_(119, 5 + i * 8, 2, 1); }
}
// ---- giggles. the punch lines fell out of the book
static const char *const JK[3][2] = { { "WHAT DO GHOSTS", "HAVE FOR DESSERT?" }, { "WHY ARE GHOSTS", "SUCH BAD LIARS?" }, { "WHERE DO GHOSTS", "GO SWIMMING?" } }, *const PL_[3] = { "THE DEAD SEA.", "BOO-BERRY PIE.", "THEY'RE SEE-THROUGH." }; static const uint8_t JA[3] = { 1, 2, 0 }; static int s_jks; static uint8_t s_jkd;
static void joke_go(void) { tw_go(M_JOKE); s_jks = 0; s_jkd = 0; a_paper(); }
static void joke_step(uint8_t hit)
{
    if (hit & K_B) { tw_quit(); return; } const uint32_t in = s_ms - s_twt; if (s_jks == 1) { if (in > 1700) { s_jks = 0; s_jkd |= 1 << s_twn; if (++s_twr >= 3) { tw_win("He laughs so hard he falls out of the bush."); return; } s_twt = s_ms; while (s_jkd >> s_twn & 1) s_twn = (s_twn + 1) % 3; a_paper(); } return; } if (s_jks == 2) { if (in > 1300) s_jks = 0; return; }
    if (hit & (K_U | K_D)) { do s_twn = (s_twn + (hit & K_D ? 1 : 2)) % 3; while (s_jkd >> s_twn & 1); a_tick(); } if (hit & K_A) { s_twt = s_ms; if (JA[s_twr] == s_twn) { s_jks = 1; if (st_(6, 900)) for (int i = 0; i < 7; i++) gl_(i * 118, 80, 1500 + (i & 1) * 260 - i * 40, 1950 - i * 50, 44); } else { s_jks = 2; s_twmiss++; a_no(); } }
}
static void joke_draw(void)
{
    const uint32_t in = s_ms - s_twt; box(0, 0, 128, 64, 0); const bool ha = s_jks == 1; T(JK[s_twr][0], 3, 4, 1); T(JK[s_twr][1], 3, 14, 1); if (ha) box(0, 1, 128, 27, 0); if (s_jks == 2) { box(0, 1, 102, 24, 0); T("...I DON'T", 3, 4, 1); T("GET IT.", 3, 14, 1); } s_t = s_ms / 33; s_scared = ha; s_look = 0; s_blink = s_jks == 2 || s_ms % 2700 < 120; clip_on(0, 0, 128, 28); ghost_(G_SPIRIT, 4, 114, 16 + (ha ? -fabsf(sinf(in / 70.f)) * 5 : sinf(s_t / 14.f)), .9f, ha ? sinf(in / 60.f) * .2f : s_jks == 2 ? .2f : 0, 0, 0); s_scared = false; if (ha) for (int i = 0; i < 3; i++) { const int u = (int)(in / 26 + i * 15) % 45; T("HA", 82 - i * 27 + ir(qs_(u * 9) * 3), 21 - u / 3, 1); } clip_off();
    box(0, 29, 128, 1, 1); for (int i = 0; i < 3; i++) { const int y = 33 + i * 10, w = Tw(PL_[i]); if (s_jkd >> i & 1) { T(PL_[i], 12, y, 1); box(10, y + 3, w + 3, 1, 1); continue; } const bool on = i == s_twn; if (on) box(9, y - 1, w + 6, 10, 1); T(PL_[i], 12, y, !on); if (on) for (int j = 0; j < 4; j++) box(3 + j, y + j, 1, 7 - j * 2, 1); }
}
// ---- sheets. she's so nearly asleep. don't move
static float s_slp, s_jig, s_jt, s_jp; static uint32_t s_wake;
static void still_go(void) { tw_go(M_STILL); s_slp = 0; s_jig = 0; s_jt = s_turn; s_jp = s_pitch; s_wake = s_ms - 9000; TUNE(TU_EDIE, 240, true, 16); }
static void still_step(uint8_t hit, int steps)
{
    if (hit & K_B) { tw_quit(); return; } float d = s_turn - s_jt; while (d > 180) d -= 360; while (d < -180) d += 360; const float mv = (g_nochip ? 0 : fabsf(d) + fabsf(s_pitch - s_jp)) / (steps < 1 ? 1 : steps); if (steps) { s_jt = s_turn; s_jp = s_pitch; s_jig = s_jig * .82f + mv * .18f; } if (s_ms - s_twt < 1500) { s_jig = 0; return; }      // a moment to get comfy
    const float lim = .62f * (1 + s_twmiss * .3f); if ((s_jig > lim || hit) && s_ms - s_wake > 1500) { s_wake = s_ms; s_slp = s_slp > .34f ? s_slp - .34f : 0; s_twmiss++; s_jig = 0; hush_(); a_huh(); } if (s_ms - s_wake < 1500) return; if (!s_tune.n) TUNE(TU_EDIE, 240, true, 16); s_slp += s_dt / 7; if (s_slp >= 1) { hush_(); tw_win("She's fast asleep. And floating. And snoring. She drifts right out of the pile."); }
}
static void still_draw(void)
{
    const bool up = s_ms - s_wake < 1500; const float br = sinf(s_ms / 900.f); box(0, 0, 128, 64, 0); rim_(88, 3, 26, 22, 0); disc_(103, 12, 5, 1); disc_(101, 10, 4.4f, 0); box(100, 4, 1, 20, 1); box(89, 13, 24, 1, 1); box(9, 16, 4, 32, 1); box(108, 30, 4, 18, 1); s_t = up ? s_ms / 33 : 0; s_look = 0; s_scared = false; s_blink = !up && (s_slp > .3f || s_ms % 1500 < 700); ghost_(G_SPIRIT, 9, 30, (up ? 22 : 27) + br * .6f, .95f, up ? 0 : -.3f, 0, 0); s_blink = false;
    { layer_(47, 30 + br * .5f, .8f, .2f, 0, 0); el_(0, 0, 5, 5, 1); el_(-4, -5, 2, 2, 1); el_(4, -5, 2, 2, 1); dot(47, 30, 0); eyes_(2, -1, .8f, .8f); lay_(); } for (int x = 13; x < 108; x++) { const int y = 34 - ir((x < 60 ? 3 : 1.5f) * (1 + br * .5f) * sinf((x - 13) * PI / 95)); box(x, y, 1, 48 - y, 1); if (x % 9 == 4) box(x, y + 3, 1, 44 - y, 0); } box(13, 40, 95, 1, 0);
    if (up) { box(46, 5, 3, 9, 1); box(46, 16, 3, 3, 1); } else for (int i = 0; i < 1 + (int)(s_slp * 3); i++) { const float u = fmodf(s_ms / 2600.f + i * .33f, 1); S("Z", 44 + ir(u * 22 + sinf(u * 9) * 2), 20 - ir(u * 18), 1); } box(0, 50, 128, 14, 0); if (up) { const char *s = "Oh no. Shh. Shh. Shh..."; T(s, 64 - Tw(s) / 2, 54, 1); } else if (s_ms - s_twt < 3000) { const char *s = "Don't move a muscle!"; T(s, 64 - Tw(s) / 2, 54, 1); } else { rim_(14, 54, 100, 7, 0); box(16, 56, ir(96 * s_slp), 3, 1); }
}
static bool tw_start(int k, int i)      // true if this one's got something to say about it first
{
    static const char *const L[4] = { "You put the top hat down. Two more slide out of the dark to join it.|Something small dives under one of them. Watch her!", "A little hand comes out of the bush and grabs the joke book. All the punch lines fall out.|Match them up. He's dying to hear one. So to speak.", "You hang the knocker back on the door. KNOCK KNOCK, it goes. You didn't touch it.|She wants you to knock back, the very same way.", "Something pulls the teddy bear into the sheets, and yawns.|She's nearly asleep. Hold your POOM very, very still." }; const int n = k == 2 ? 0 : k == 4 ? 1 : k == 5 ? 2 : k == 9 ? 3 : -1; if (n < 0) return false; static void (*const G[4])(void) = { hats_go, joke_go, knock_go, still_go }; s_tw = i; q_say(W_NONE, L[n]); q_call(G[n]); return true;
}
static void tw_draw(void) { if (s_mode == M_HATS) hats_draw(); else if (s_mode == M_KNOCK) knock_draw(); else if (s_mode == M_JOKE) joke_draw(); else still_draw(); }
static void tw_step(uint8_t hit, int steps) { if (s_mode == M_HATS) hats_step(hit); else if (s_mode == M_KNOCK) knock_step(hit); else if (s_mode == M_JOKE) joke_step(hit); else still_step(hit, steps); }
static void tw_light(void)
{
    static const uint8_t ORD[9] = { 0, 1, 2, 5, 3, 4, 6, 7, 8 }, WHITE[3] = { 255, 235, 210 }, VIOLET[3] = { 105, 0, 255 }, GRN[3] = { 60, 255, 120 }, BLOOD[3] = { 255, 0, 10 }, PAPER[3] = { 255, 190, 90 }; const float t = s_ms * .001f; const uint32_t in = s_ms - s_twt; if (SV.opt & O_DARK) return;
    if (s_mode == M_HATS) { const int sel = s_hs == HT_PICK || s_hs == HT_LIFT ? s_twn : s_hs == HT_SHOW ? s_slot[s_hx] : -1; const bool lift = s_hs == HT_LIFT, won = lift && s_slot[s_hx] == s_twn; for (int i = 0; i < 9; i++) lp_(ORD[i], won ? GRN : lift ? BLOOD : i / 3 == sel ? TINT[0] : VIOLET, won || lift ? cl(1 - in / 1200.f, 0, 1) : i / 3 == sel ? .7f : s_hs == HT_MIX ? .5f * cl(sinf(t * 14 - i), 0, 1) : .10f); }
    else if (s_mode == M_KNOCK) { const float k = cl(1 - (s_ms - s_knt) / 240.f, 0, 1); for (int i = 0; i < 9; i++) { lp_(ORD[i], VIOLET, s_kns == KN_HER ? .14f : .05f); if ((s_kns == KN_HER) == (i > 5) || s_kns > KN_YOU) lp_(ORD[i], s_kns == KN_OK ? GRN : s_kns == KN_BAD ? BLOOD : i > 5 ? TINT[0] : WHITE, s_kns > KN_YOU ? cl(1 - in / 900.f, 0, 1) : k); } }
    else if (s_mode == M_JOKE) { for (int i = 0; i < 9; i++) lp_(ORD[i], s_jks == 1 ? TINT[(i + s_ms / 90) % G_N] : s_jks == 2 ? BLOOD : PAPER, s_jks == 1 ? .7f : s_jks == 2 ? .25f * cl(1 - in / 900.f, 0, 1) : .12f + .04f * sinf(t * 2 + i)); }
    else { const bool up = s_ms - s_wake < 1500; for (int i = 0; i < 9; i++) if (up) { lp_(ORD[i], WHITE, .9f * cl(1 - (s_ms - s_wake) / 700.f, 0, 1)); } else { lp_(ORD[i], VIOLET, (.10f + .28f * (.5f + .5f * sinf(s_ms / 900.f))) * (1 - s_slp * .6f)); if (i < s_slp * 9) lp_(ORD[i], TINT[0], .12f); } }
}
