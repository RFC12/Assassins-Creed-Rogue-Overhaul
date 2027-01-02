/* The game goes first: the half of nucleo.h that knows this game. MIT License.
 * The game keeps, for every mission and place, a list of what he is allowed to do, and the missions put one on top of another: 93 of them in the game. It is asked with the game's own function (the same one it uses itself, 49 times),
 * so a mission nobody has thought of is respected as well. Seen in the log of 1 January 2027, at 15:34:11, in the middle of the attack on Shay wounded: the list the game had there was the one without weapons and without whistling.
 * What is going on comes from there, from the scenes, from the fight and from what the game offers on the screen. Everything of the mod that touches a button, his clothes or his weapons asks here first. */
#include "nucleo.h"
enum { PR_AGA, PR_SILBA, PR_CAPA, PR_BOTON, PR_UNA, PR_DA, PR_FORMA, PR_CARGA, PR_TREPA, PR_CARA, PR_VIAJE, PR_N };
static const char *const PR_Q[PR_N] = { "crouching", "the whistle", "the hood and the neckerchief", "the quick buttons", "the sword alone", "giving him weapons", "the look of the weapons", "loading faster", "climbing anything", "other looks", "travelling" };
static const char *const NU_Q[NU_N] = { "a place is loading", "he is not standing", "a video", "a scene", "the game has his hands", "the mission doesn't allow it", "the mission makes him go slowly", "a fight", "the game has something for the button", "the helm", "a menu", "his hands have just come back", "it can't be known", "on the way to the helm or from it", "the original controls were asked for" };
/* what the game allows, as it is asked here. The places are those of its own list (AssassinAbilitySet): +10 a group of 64, +18 another, +20 how fast, +24 how he moves, +30 the two general ones */
enum { PP_TODO = 1, PP_ALTO = 2, PP_AGA = 4, PP_SILBA = 8, PP_ARMAS = 16, PP_GOLPE = 32, PP_TIRO = 64, PP_CARGA = 128, PP_TREPA = 256, PP_CONTRA = 512 };
#define NU_SUYO (NU_CARGA | NU_MUERTO | NU_VIDEO | NU_ESCENA | NU_QUIETO | NU_SEGURO)
/* At sea, and on the way to the helm and from it, nothing of ours touches his hands, his clothes or the ship. On 1 January 2027 (21:17:14, 21:50:05, 22:10:54) the log has his hands going to the hood 1.4 s after taking the helm; and on 2 January a player said
 * that in the mission of Adewale the ship stopped before the last battle until he turned the hood off. It doesn't look at which mission it is: all of them, and with any switch */
#define NU_NAVAL (NU_TIMON | NU_MAR)
static const NuRegla PR_R[PR_N] = {
  /* With his weapons taken away by the story there is no crouching nor whistling by hand: he is wounded, in a lesson or among people */
  { NU_SUYO | NU_PELEA | NU_TIMON, PP_TODO | PP_ALTO | PP_AGA | PP_ARMAS, 5, 0 }, { NU_SUYO | NU_PELEA | NU_TIMON, PP_TODO | PP_SILBA | PP_ARMAS, 4, 0 },
  { NU_SUYO | NU_NAVAL | NU_VUELVE, 0, 0, 300 }, { NU_SUYO | NU_NAVAL | NU_PELEA | NU_VUELVE, 0, 0, 0 },
  { NU_SUYO | NU_NAVAL | NU_VUELVE, PP_TODO | PP_ARMAS | PP_GOLPE, 0, 500 }, { NU_SUYO | NU_PELEA | NU_NAVAL | NU_VUELVE, PP_TODO | PP_ALTO | PP_ARMAS | PP_GOLPE | PP_TIRO, 5, 2500 }, { NU_CARGA | NU_MUERTO | NU_VIDEO | NU_ESCENA | NU_NAVAL | NU_VUELVE, 0, 0, 0 },
  { NU_SUYO | NU_TIMON, PP_TODO | PP_CARGA, 0, 0 }, { NU_SUYO | NU_TIMON, PP_TODO | PP_TREPA, 5, 0 }, { NU_SUYO | NU_NAVAL | NU_PELEA | NU_VUELVE, 0, 0, 0 }, { NU_SUYO, 0, 0, 0 } };
/* the switches of the menu. Each one is for a kind of reason */
enum { PV_MISION, PV_ESCENA, PV_PELEA, PV_BOTON, PV_OFRECE, PV_ARMAS, PV_ROPA, PV_DIARIO, PV_N };
static volatile LONG proV[PV_N] = { 1, 1, 1, 1, 1, 1, 1, 1 };
static volatile LONG proNo[PR_N]; /* why each one waits, 0 it doesn't: written by the game's thread, read by the one of the buttons */
static NuEstado proE[PR_N]; static NuDiario proD; static SRWLOCK proL = SRWLOCK_INIT; static NuFoto proF; static volatile ULONGLONG proT, proSuelto, proEscT, proF12; static volatile LONG proEscN, proDev, proRec; static Q proId; static unsigned proRaw[3];
static ULONGLONG proGolpe; /* when he last hit, shot or aimed by hand */ static int juego_(void);
static void proApunta(int clase, int que, unsigned por, int a) { if (!proV[PV_DIARIO]) return; AcquireSRWLockExclusive(&proL); nuApunta(&proD, clase, que, por, a, GetTickCount64()); ReleaseSRWLockExclusive(&proL); }
static int nuCual(unsigned m) { int i; for (i = 0; i < NU_N; i++) if (m >> i & 1) return i; return -1; }
static unsigned proCuales(int k) { unsigned m = NU_NAVAL | NU_SEGURO | NU_MENU | NU_CARGA | NU_MUERTO | NU_QUIETO; if (proV[PV_MISION]) m |= NU_MISION | NU_LENTO | NU_DUDA; if (proV[PV_ESCENA]) m |= NU_VIDEO | NU_ESCENA | NU_VUELVE; if (proV[PV_PELEA]) m |= NU_PELEA; if (proV[PV_OFRECE]) m |= NU_OFRECE;
  if (((k == PR_UNA || k == PR_DA || k == PR_FORMA) && !proV[PV_ARMAS]) || ((k == PR_CAPA || k == PR_CARA) && !proV[PV_ROPA])) m &= NU_CARGA | NU_MUERTO | NU_NAVAL | NU_SEGURO; return m; }
#define proPuede(k) (!proNo[k])
#define proMar() ((proF.hay & NU_NAVAL) != 0)
/* "Campaign safe mode", and the truce of "Recover the original controls": what the mod adds to playing waits, and everything he chose is kept */
static volatile LONG proSeguro; static volatile ULONGLONG proTregua; static volatile LONG boLimpia; /* 1 to 16 a controller, 32 the keyboard: what was half pressed is forgotten */
#define PRO_TREGUA 30000
static int proOriginal(void) { ULONGLONG t = proTregua; return proSeguro || (t && GetTickCount64() < t); }
/* from the numbers of one of those lists to what is asked here. Apart, to be tried with the 93 of the game */
static unsigned proLee(Q a, Q f, unsigned m, B p) { unsigned r = 0; if (p & 2) r |= PP_TODO; if (p & 1) r |= PP_ALTO; if (m >> 2 & 1) r |= PP_AGA; if (a >> 12 & 1) r |= PP_SILBA; if (f >> 5 & 1) r |= PP_ARMAS; if (f >> 6 & 1) r |= PP_GOLPE; if (f >> 7 & 1) r |= PP_TIRO; if (m >> 25 & 1) r |= PP_CARGA; if (m >> 5 & 1) r |= PP_TREPA; if (f >> 14 & 1) r |= PP_CONTRA; return r; }
/* the list in force: the last one put, or the usual one. 1 read, 0 not */
static Q cap(Q c); static Q unaBolsa(Q h);
/* c: him, the person, not his health. What he carries is found the way the sword alone finds it, which was seen working in the game on 1 January 2027 (15:17:02, "chosen 9 -> 2, now 2") */
static int proLista(Q c, unsigned *deja, int *paso, Q *id) { Q b = 0, s = 0, l = 0, h = 0, o = 0; B v[0x18]; SIZE_T r = 0; int n; if (!c || !(h = cap(c)) || !(b = unaBolsa(h))) { static int ya; if (h && !ya) { Q a = 0; ya = 1; leeq(h - 8, &a); if (a) leeq(a + 8, &a); nota("Protection: nothing to ask it to (%s)", a == c ? "his" : "not his"); } return 0; } h = 0;
  if (((int (*)(Q *, Q *))D(141))(&b, &s) == 3 || s < 0x10000) return 0; *id = 0; n = *(volatile unsigned short *)(s + 0x12);
  if (n && leeq(s + 8, &l) && leeq(l + 8 * (n - 1), &h) && h > 0x10000 && *(volatile int *)(h + 0xc) < 0 && leeq(h, &o) && o) leeq(h + 0x10, id); else if (!leeq(s, &o)) return 0; if (o < 0x10000) return 0;
  if (!ReadProcessMemory(GetCurrentProcess(), (void *)(o + 0x10), v, 0x18, &r) || r != 0x18 || !ReadProcessMemory(GetCurrentProcess(), (void *)(o + 0x30), &r, 1, &l)) return 0; /* +10..+27, and +30 */
  { Q A, F; unsigned M; memcpy(&A, v, 8); memcpy(&F, v + 8, 8); memcpy(paso, v + 16, 4); memcpy(&M, v + 20, 4); if (*paso < 0 || *paso > 64) return 0; proRaw[0] = (unsigned)A; proRaw[1] = M; proRaw[2] = (B)r; *deja = proLee(A, F, M, (B)r); } return 1; }
/* The last things, in a small file of its own beside the log (AC-Rogue-Protection.txt): always the same size, written again every few seconds only if something happened, and never with what was typed. Its first line is the count of everything.
   Taking a picture is one of those things, with its hour, to know what was going on in it */
static void proEscribe(ULONGLONG t) { static unsigned era; static ULONGLONG tl; static const char *const K[] = { "?", "waits", "goes on", "the game allows", "button given back", "scene", "weapon", "clothes", "his hands are his again", "a picture was taken", "map" }; static NuApunte v[24]; char a[MAX_PATH], x[40]; int n = 0, i; unsigned m; FILE *h; SYSTEMTIME s; FILETIME f; ULARGE_INTEGER u, w; if (!proV[PV_DIARIO] || proD.n == era || t - tl < 5000) return; tl = t; AcquireSRWLockShared(&proL); era = m = proD.n; while (n < 24) { const NuApunte *q = nuVe(&proD, n); if (!q) break; v[n++] = *q; } ReleaseSRWLockShared(&proL);
  snprintf(a, sizeof a, "%sAC-Rogue-Protection.txt", dir); if (!(h = fopen(a, "w"))) return; GetSystemTimeAsFileTime(&f); u.LowPart = f.dwLowDateTime; u.HighPart = f.dwHighDateTime; fprintf(h, "given=%ld scenes=%ld back=%ld events=%u known=%d list=%llx pace=%d\n", proDev, proEscN, proRec, m, proF.sabe, proId, proF.paso);
  for (i = 0; i < PR_N; i++) if (proNo[i]) fprintf(h, "now: %s waits (%s)\n", PR_Q[i], NU_Q[nuCual((unsigned)proNo[i])]); for (i = 0; i < n; i++) { const NuApunte *q = &v[i]; int k = nuCual(q->por); w.QuadPart = u.QuadPart - (GetTickCount64() - q->t) * 10000; f.dwLowDateTime = w.LowPart; f.dwHighDateTime = w.HighPart; FileTimeToLocalFileTime(&f, &f); FileTimeToSystemTime(&f, &s); snprintf(x, sizeof x, "%d", q->a); fprintf(h, "%02d:%02d:%02d.%03d  %s%s%s%s%s%s\n", s.wHour, s.wMinute, s.wSecond, s.wMilliseconds, q->clase <= NU_A_PARA + 1 ? q->que < PR_N ? PR_Q[q->que] : "" : "", q->clase <= 2 ? " " : "", q->clase < 11 ? K[q->clase] : "?", k >= 0 ? ", " : "", k >= 0 ? NU_Q[k] : "", ""); if (q->a) fprintf(h, "            %s\n", x); } fclose(h); }
static void proCaptura(void) { static int a[2]; static const int K[2] = { VK_F12, VK_SNAPSHOT }; int i; for (i = 0; i < 2; i++) { int y = (GetAsyncKeyState(K[i]) & 0x8000) != 0; if (y && !a[i]) { int k = nuCual(proF.hay); proApunta(NU_A_CAPTURA, 0, proF.hay, 0); nota("Picture: taken now (%s), %s", i ? "Print Screen" : "F12", k >= 0 ? NU_Q[k] : "nothing in the way"); } a[i] = y; } }
/* Once per turn, with what is going on. hay: NU_ bits, without the ones that come from the list. c: him, for asking the game */
static void proSigue(Q c, unsigned hay, ULONGLONG t) { static ULONGLONG tl, tno, tq; static Q era = 1; static int van, sabia, listo; static unsigned antes; int i, paso = -1; unsigned deja = 0; Q id = 0; NuFoto f;
  f = proF; if (c && t - tl >= 30) { tl = t; if (proLista(c, &deja, &paso, &id)) { f.sabe = 1; f.deja = deja; f.paso = paso; sabia = 1; tno = 0; if (id != era || deja != antes) { era = id; antes = deja; proId = id; proApunta(NU_A_CONTEXTO, 0, deja, paso); if (van++ < 200) nota("Protection: the game allows %03x, pace %d (list %llx, %08x %08x %02x)", deja, paso, id, proRaw[0], proRaw[1], proRaw[2]); } } else { if (!tno) tno = t; if (t - tno > 400) f.sabe = sabia ? -1 : 0; if (!listo && t - tno > 3000) { listo = 1; if (!sabia) nota("Protection: this game can't be asked what it allows; the scenes and the fight are still looked at"); } } }
  if (f.sabe > 0 && (!(f.deja & PP_TODO) || !f.paso)) hay |= NU_QUIETO; if (proT && t - proT > 400) hay |= NU_CARGA; /* he was away: whatever was known is old */
  /* his hands are his again when nothing of the story has held them for a while */
  if (hay & NU_SUYO) tq = t; if (tq && t - tq < 1500) hay |= hay & NU_SEGURO ? 0 : NU_VUELVE; else if (tq) { tq = 0; proSuelto = t; InterlockedIncrement(&proRec); proApunta(NU_A_RECUPERA, 0, 0, 0); }
  f.hay = hay; proF = f; proT = t;
  for (i = 0; i < PR_N; i++) { unsigned m = nuMotivo(&PR_R[i], &f, proCuales(i)); if (nuSigue(&proE[i], m, PR_R[i].tras, t)) { static ULONGLONG dicho[PR_N]; static unsigned ult[PR_N]; unsigned y = proE[i].por; proApunta(y ? NU_A_PARA : NU_A_SIGUE, i, y, 0); if (y && (y != ult[i] || t - dicho[i] > 20000) && !(y & (NU_VUELVE | NU_CARGA)) && (i <= PR_BOTON || i == PR_UNA || i == PR_DA)) { ult[i] = y; dicho[i] = t; nota("Protection: %s waits (%s)", PR_Q[i], NU_Q[nuCual(y)]); } } InterlockedExchange(&proNo[i], (LONG)proE[i].por); } proEscribe(t); { static int era; int si = (hay & NU_NAVAL) != 0; static int n; if (si != era) { era = si; if (n++ < 200) nota("Helm: %s", si ? "his hands, his clothes and the ship are left to the game" : "over, what he chose goes on"); } } if (juego_()) proCaptura(); }
/* nobody there: a place loads, or he has died. Nothing of before is kept */
static void proVacio(void) { static int era; int i; if (proT && GetTickCount64() - proT < 200) { era = 0; return; } if (era) return; era = 1; for (i = 0; i < PR_N; i++) { proE[i].por = NU_CARGA; proE[i].libre = 0; InterlockedExchange(&proNo[i], NU_CARGA); } proF.hay = NU_CARGA; }
/* A press of the game's that the mod had held back: for the log, and to count them */
static void proDevuelve(const char *que, int ms) { static int van; InterlockedIncrement(&proDev); proApunta(NU_A_BOTON, 0, 0, ms); if (van++ < 120) nota("Protection: the button goes back to the game, %s (%d ms)", que, ms); }
/* the keys F1 to F12, Print Screen and the like: with a controller in his hands they are for taking a picture, and the game took them for somebody going over to the keyboard, and the buttons on the screen lost their drawings in the middle of a fight */
static int proTeclaF(int k) { return (k >= 0x3b && k <= 0x44) || k == 0x57 || k == 0x58 || k == 0xb7; }
/* Buttons the game uses in a fight or for moving, in the numbers of an Xbox controller. 0 free, 1 a tap is the game's and holding is free, 2 never */
static int proChoca(unsigned b) { if (!b) return 0; if (b & (b - 1)) return 0; /* two together are nobody's */ if (b & 0xf000) return 2; /* A B X Y */ if (b & 0x30300) return 2; /* shoulders and triggers */ if (b & 0xf) return 1; return b & 0xc0 ? 1 : 2; }
