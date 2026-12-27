// Every ghost is stuck to something it loved. Find the thing, and you've found the ghost. By Jay Chugstein. MIT License.
#define PAIRS_N 21
static const char *const KEEP_N[15] = { "WATERING CAN", "VELVET BUTTON", "TOP HAT", "ROLLING PIN", "JOKE BOOK", "DOOR KNOCKER", "OIL LAMP", "LOVE LETTER", "LACE GLOVE", "TEDDY BEAR", "RUBBER DUCK", "SILVER FLASK", "DINNER BELL", "HUNTING HORN", "EMPTY CHAIR" };
static const char *const KEEP_SAY[12] = { "Still dripping, after 130 years.", "It fell off his favourite cushion.", "One of thirty. It's the best one.", "Floury, and slightly dented.", "Every joke in it is about ghosts.", "Knock knock.", "It lights itself. That's normal.", "'Same bench tomorrow?' Never sent.", "Just the left one.", "One eye, no stuffing, much loved.", "It has seen things.", "Empty. He made sure of that." };
// what they say down the spirit box, what he makes of it, and what they tell him if he asks again
static const char *const CALL[12][3] = {
    { "SO . . . THIRSTY . . . DRY . . . FOUNTAIN", "Sprout lost a watering can. Look for something that used to splash, and doesn't any more.",
      "Sprout haunts the west hall. His watering can is in the sun room, by a dry fountain." },
    { "MY . . . BUTTON . . . ROLLED . . . AWAY", "Cushion lost a velvet button. If you needed to sew one back on, where would you go?",
      "Cushion haunts the parlour. His velvet button ended up in the sewing room." },
    { "MY . . . HAT . . . BLEW . . . UP . . . HIGH", "Hattie lost a top hat. It blew up, and up, and up. What's right under the roof?",
      "Hattie haunts the cloakroom. Her top hat is all the way up in the attic." },
    { "WHO . . . TOOK . . . MY . . . ROLLING . . . PIN", "Puff lost a rolling pin. Somebody thought it was a tool, and put it away with the big ones.",
      "Puff haunts the pantry. His rolling pin is in the garage, with the tools." },
    { "WHO . . . READS . . . JOKES . . . TO . . . GHOSTS", "Giggles lost a joke book. It's hiding with a hundred thousand other ones.",
      "Giggles haunts the sun room. His joke book is lost in the great library." },
    { "KNOCK . . . KNOCK . . . NO . . . KNOCKER", "Knocks lost her door knocker. Somebody's sticking it on a birdhouse. Where do things get built?",
      "Knocks haunts the graveyard. Her door knocker is down in the workshop." },
    { "TOO . . . DARK . . . DOWN . . . HERE", "Slick lost an oil lamp. It's somewhere dark, where the grapes are very old.",
      "Slick haunts the boiler room. His oil lamp is in the wine cellar." },
    { "SHE . . . NEVER . . . GOT . . . MY . . . LETTER", "Benchy lost a love letter. It slipped down the side of something, while he looked at the paintings.",
      "Benchy haunts the second hall. His love letter is in the gallery." },
    { "I . . . ONLY . . . HAVE . . . ONE . . . GLOVE", "Veil lost a lace glove. She was asked up for tea, by the lady of the house.",
      "Veil haunts the bridal room. Her lace glove is in Lady M's room." },
    { "CAN . . . NOT . . . SLEEP . . . WITHOUT . . . TEDDY", "Sheets can't sleep without her teddy bear. It's with another bear, near some very small beds.",
      "Sheets haunts the linen closet. Her teddy bear is in the nursery." },
    { "RUB . . . A . . . DUB . . . WHERE . . . IS . . . DUCKY", "Suds lost a rubber duck. It got tired of the big pool, and went to find a small one.",
      "Suds haunts the pool room. His rubber duck is in the bathroom." },
    { "ONE . . . MORE . . . SONG . . . ONE . . . MORE . . . DRINK", "Tipsy lost a silver flask. The band was playing. He put it down on the loudest thing in the room.",
      "Tipsy haunts the smoking room. His silver flask is in the music room." } };
// SV.more: the first twelve bits are the things he's carrying, the next twelve are who has asked him for help
static bool got_keep(int k) { return SV.more >> k & 1; } static bool heard_(int k) { return SV.more >> (12 + k) & 1; } static bool home_(int k) { return SV.spirits >> k & 1; } static bool known_(int k) { return SV.known >> k & 1; } static bool open_(int k) { return heard_(k) && !home_(k); }
static int opens_(void) { int n = 0; for (int k = 0; k < 12; k++) n += open_(k); return n; }
static int where_(int has, int id) { for (int r = 0; r < ROOMS_N; r++) for (int i = ROOM[r].t0; i < ROOM[r].t0 + ROOM[r].tn; i++) if (THING[i].has == has && THING[i].id == id) return r; return 0; }
static const char *room_(int r) { static char b[2][24]; static int f; f ^= 1; const char *s = ROOM[r].name; if (!strncmp(s, "THE ", 4)) s += 4; int i = 0; for (; s[i] && i < 23; i++) b[f][i] = s[i] >= 'A' && s[i] <= 'Z' && !(r == R_LADYBED && (i == 0 || i == 5)) ? s[i] + 32 : s[i]; b[f][i] = 0; return b[f]; }
static const char *job_(int k) { static char b[120]; if (!got_keep(k)) return CALL[k][known_(k) ? 2 : 1]; const char *n = SPIRIT_N[k]; char l[16]; int i = 0; for (; n[i] && i < 15; i++) l[i] = i ? n[i] + 32 : n[i]; l[i] = 0; char o[24]; const char *q = KEEP_N[k]; for (i = 0; q[i] && i < 23; i++) o[i] = q[i] >= 'A' && q[i] <= 'Z' ? q[i] + 32 : q[i]; o[i] = 0; snprintf(b, sizeof b, "You're carrying %s's %s! Take it to the %s.", l, o, room_(where_(H_SPIRIT, k))); return b; }
static bool pair_ghost(int i) { return i < 8 ? gh(i + 1) : i == 8 ? has(I_STAR_SEAL) : SV.spirits >> (i - 9) & 1; }
static bool pair_thing(int i) { static const uint8_t IT[9] = { 99, I_SHEET_MUSIC, I_WEDDING_RING, 99, I_FISH, I_WINDING_KEY, I_BELL_CLAPPER, 99, I_STAR_SEAL }; return pair_ghost(i) || (i == 0 ? ev(E_DBELL) : i == 3 ? ev(E_HORN) : i == 7 ? ev(E_DINNER) : i < 9 ? has(IT[i]) : got_keep(i - 9)); }
static const char *pair_name(int i) { static const uint8_t IT[9] = { 99, I_SHEET_MUSIC, I_WEDDING_RING, 99, I_FISH, I_WINDING_KEY, I_BELL_CLAPPER, 99, I_STAR_SEAL }; return i == 0 ? KEEP_N[12] : i == 3 ? KEEP_N[13] : i == 7 ? KEEP_N[14] : i < 9 ? ITEM[IT[i]] : KEEP_N[i - 9]; }
static int pairs_(void) { int n = 0; for (int i = 0; i < PAIRS_N; i++) n += pair_ghost(i) && pair_thing(i); return n; }
static void relic_(int i, float x, float y, float s, float tw)
{
    layer_(x, y, s, tw, 0, 0); switch (i) {
    case 0: PO(1, -6, -4, 6, -4, 7, 9, -7, 9); PO(1, 6, 5, 6, 1, 13, -7, 15, -5); el_(14, -7, 3, 2.4f, 1); el_(-7, 1, 5, 5, 1); el_(-7, 1, 3, 3, 0); PO(1, -6, -3, 0, -3, 0, 6, -6, 6); li_(-4, -8, 4, -8, 1); li_(-4, -8, -6, -4, 1); li_(4, -8, 6, -4, 1); li_(-4, 2, 4, 2, 0); break;
    case 1: el_(0, 0, 11, 11, 1); el_(0, 0, 8.6f, 8.6f, 0); el_(0, 0, 7.4f, 7.4f, 1); for (int k = 0; k < 4; k++) el_(k & 1 ? 2.6f : -2.6f, k & 2 ? 2.6f : -2.6f, 1.4f, 1.4f, 0); break;
    case 2: PO(1, -7, -11, 7, -11, 6, 6, -6, 6); el_(0, 7, 13, 3.4f, 1); PO(0, -6.4f, 1, 6.4f, 1, 6.2f, 4, -6.2f, 4); break;
    case 3: PO(1, -8, -3.6f, 8, -3.6f, 8, 3.6f, -8, 3.6f); PO(1, -14, -1.4f, 14, -1.4f, 14, 1.4f, -14, 1.4f); el_(-14, 0, 2, 2, 1); el_(14, 0, 2, 2, 1); li_(-8, -4, -8, 4, 0); li_(8, -4, 8, 4, 0); li_(-5, -1, 4, -1, 0); break;
    case 4: PO(1, -9, -11, 9, -11, 9, 11, -9, 11); li_(-6, -11, -6, 11, 0); li_(-3, -6, 6, -6, 0); li_(-2, -3, 5, -3, 0); el_(-1, 2, 1, 1.6f, 0); el_(4, 2, 1, 1.6f, 0); li_(-2, 5, 0, 7, 0); li_(0, 7, 3, 7, 0); li_(3, 7, 5, 5, 0); break;
    case 5: el_(0, -7, 5, 5, 1); el_(0, 4, 9, 8, 1); el_(0, 3, 6, 5.4f, 0); el_(0, 11, 3, 2.4f, 1); el_(-1.8f, -8, 1, 1.2f, 0); el_(1.8f, -8, 1, 1.2f, 0); li_(-2, -5, 2, -5, 0); break;
    case 6: PO(1, -6, 7, 6, 7, 8, 11, -8, 11); el_(0, 4, 7, 4.4f, 1); PO(1, -4, -9, 4, -9, 5, 0, -5, 0); PO(0, -2.6f, -8, 2.6f, -8, 3.4f, -1, -3.4f, -1); el_(0, -3.4f, 1.6f, 2.6f, 1); li_(-3, -11, 3, -11, 1); break;
    case 7: PO(1, -12, -8, 12, -8, 12, 8, -12, 8); li_(-12, -8, 0, 1, 0); li_(0, 1, 12, -8, 0); el_(-2, 1, 2.6f, 2.6f, 0); el_(2, 1, 2.6f, 2.6f, 0); PO(0, -4.2f, 2, 4.2f, 2, 0, 7); break;
    case 8: PO(1, -5, -1, 5, -1, 4, 12, -4, 12); for (int k = 0; k < 4; k++) { const float a = -4 + k * 2.7f; PO(1, a - 1.1f, -9 + (k == 0 || k == 3 ? 2 : 0), a + 1.1f, -9 + (k == 0 || k == 3 ? 2 : 0), a + 1.1f, 1, a - 1.1f, 1); } PO(1, 4, 2, 9, -3, 10, -1, 5, 6); for (int k = 0; k < 3; k++) el_(-2.4f + k * 2.4f, 8, .8f, .8f, 0); li_(-4, 5, 4, 5, 0); break;
    case 9: el_(-6, -10, 3, 3, 1); el_(6, -10, 3, 3, 1); el_(0, -5, 7.4f, 6.6f, 1); el_(0, 6, 6.6f, 6, 1); el_(-8, 3, 2.6f, 4, 1); el_(8, 3, 2.6f, 4, 1); el_(-4, 12, 3, 2.4f, 1); el_(4, 12, 3, 2.4f, 1); el_(-2.6f, -6, 1.1f, 1.3f, 0); li_(1.6f, -7, 4, -5, 0); li_(4, -7, 1.6f, -5, 0); el_(0, -3, 1.4f, 1, 0); li_(0, 2, 0, 9, 0); break;
    case 10: el_(-1, 5, 11, 6, 1); el_(6, -4, 5.4f, 5.4f, 1); PO(1, 10, -5, 15, -3, 10, -1); PO(1, -12, 4, -14, -3, -7, 1); el_(7, -5, 1.2f, 1.4f, 0); li_(-5, 4, 0, 7, 0); li_(0, 7, 4, 4, 0); break;
    case 11: PO(1, -7, -6, 7, -6, 8, 0, 7, 11, -7, 11, -8, 0); PO(1, -2.4f, -9, 2.4f, -9, 2.4f, -6, -2.4f, -6); PO(1, -3.4f, -12, 3.4f, -12, 3.4f, -9.6f, -3.4f, -9.6f); PO(0, -4, -2, 4, -2, 4, 5, -4, 5); PO(1, -3, -1, 3, -1, 3, 4, -3, 4); break;
    case 12: PO(1, -3, -8, 3, -8, 6, 1, 10, 7, -10, 7, -6, 1); el_(0, -10, 2.4f, 2.4f, 1); el_(0, 9.4f, 2.4f, 2, 1); li_(-9, 5, 9, 5, 0); break;
    case 13: { float px = -12, py = -4; for (int k = 0; k < 12; k++) { const float a = 2.9f - k * .24f, X = cosf(a) * 11, Y = sinf(a) * 9 - 4, w = 1 + k * .32f; el_(X, Y, w, w, 1); px = X; py = Y; } el_(px + 1, py - 2, 5, 3, 1); el_(px + 1, py - 3, 3, 1.4f, 0); li_(-9, -4, -6, -10, 1); li_(-6, -10, 6, -10, 1); break; }
    default: PO(1, -7, -13, 7, -13, 7, 2, -7, 2); PO(0, -4, -10, 4, -10, 4, -1, -4, -1); li_(0, -10, 0, -1, 1); PO(1, -9, 2, 9, 2, 9, 5, -9, 5); PO(1, -9, 5, -6.6f, 5, -6.6f, 13, -9, 13); PO(1, 6.6f, 5, 9, 5, 9, 13, 6.6f, 13); break; } lay_();
}
static void pair_art(int i, float x, float y, float s, float tw) { static const uint8_t IT[9] = { 99, I_SHEET_MUSIC, I_WEDDING_RING, 99, I_FISH, I_WINDING_KEY, I_BELL_CLAPPER, 99, I_STAR_SEAL }; if (i == 0) relic_(12, x, y, s, tw); else if (i == 3) relic_(13, x, y, s, tw); else if (i == 7) relic_(14, x, y, s, tw); else if (i < 9) item_(IT[i], x, y, s, tw); else relic_(i - 9, x, y, s, tw); }
