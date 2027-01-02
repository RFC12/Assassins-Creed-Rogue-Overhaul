/* Crouching by hand. MIT License.
 * The game crouches Shay when he goes into a bush: the bush asks his body for it, and takes it back when he leaves. Body = cap(c), the one that also has the hood.
 * +0x5d0 asks (it only counts one more), +0x5d8 takes back (one less), +0x600 says whether somebody is asking. The second argument means "and hidden": here it is always 0,
 * so he moves the same way, but guards can still see him, from nearer: the game already multiplies their sight by a number of its own while somebody is asking.
 * Everything is a count, so a real bush and this one never get in each other's way. Nothing is ever asked twice. */
/* Hanging and still: a tap of the button that lets go whistles, and holding it lets go. The whistle is in reclamo.h */
static volatile int agaArma; /* a weapon in his hand: state 215 of the game, seen going on with the attack and off each time the button was held */ static int agaCuelga = 1; static volatile LONG agaOculto; static volatile ULONGLONG agaColg;
#define AGA_COLGADO (agaCuelga && GetTickCount64() - agaColg < 350)
static int agaSilbaSi = 1; static ULONGLONG agaSono; static struct { Q h, c; int si, nivel; float *vista[5], v0[5]; int quitaV; ULONGLONG silb; } aga = { .nivel = 1 };
static volatile LONG agaPide, agaTapado, agaDentro, agaSilba; static volatile ULONGLONG agaCerca; /* soldiers near */ static volatile ULONGLONG agaCasi; /* nothing against it but he is in the middle of something */ /* and inside a real bush, where it whistles */ /* on a wall or in a bush the game uses those buttons for something else */ static volatile ULONGLONG agaCorre, agaRapido, agaPelea; /* asked to run upright, asked to run crouched, in a fight */
#define AGA_PELEA (GetTickCount64() - agaPelea < 600)
 static const float AGA_F[3] = { 1, .65f, .4f };
#define AGA(h, o) (*(Q **)(h))[(o) / 8]
/* Places where he can crouch but not walk crouched: the captain's cabin (told by a player and seen in his log, 29 December 2026: 0.1 m/s with the stick pushed). Nothing in the game says so beforehand, so it is seen:
   the stick is pushed for a while and he stays where he is, so he gets up. If then he walks, it was the place and not a wall, and he isn't crouched again until he leaves it */
static int siHaz(Q c); static B (*siF)(Q, void *, int); static volatile LONG agaAlza, agaVuelve; static const char *volatile agaPor = "asked"; static volatile ULONGLONG agaPalanca; /* the stick or the keys that move him, when they were last pushed */ static volatile int agaNo; static V4 agaNoP;
/* raro: he is fighting, killing, whistling, climbing or on an edge; not moving then says nothing about the place. A rail or a wall also stops him once, so a place needs to do it twice, in the same spot and at the same height,
   and then it only counts for a few metres (four false alarms in one game, 29 December 2026: a rail, two kills and a crow's nest) */
#define AGA_SITIO 8
static void agaAtasco(V4 p, ULONGLONG t, int raro) { static ULONGLONG t0, t1, tv; static V4 p0, p1, pv; static int veces; float d; int empuja = t - agaPalanca < 200; if (InterlockedExchange(&agaVuelve, 0)) { agaNo = 0; t0 = t1 = 0; veces = 0; if (aga.si) { agaPor = "a place was loaded"; agaAlza = 1; } }
#define AGA_D(a, b) sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y))
  if (agaNo && AGA_D(p, agaNoP) > AGA_SITIO) { agaNo = 0; nota("Crouch: out of that place"); }
  if (raro) { t0 = t1 = 0; return; }
  if (!empuja) { t0 = 0; if (t1 && t - t1 > 4000) t1 = 0; return; } if (!t0) { t0 = t; p0 = p; return; } d = AGA_D(p, p0);
  if (aga.si) { if (t - t0 < 2000) return; if (d < .35f) { agaPor = "he pushes and doesn't move"; agaAlza = 1; t1 = t; p1 = p; } t0 = t; p0 = p; return; }
  if (!t1) { t0 = t; p0 = p; return; } if (t - t1 > 4000) { t1 = 0; return; } if (t - t0 >= 600) { if (d > .45f && d < 8) { t1 = 0; if (fabsf(p.z - p1.z) > .4f) { t0 = t; p0 = p; return; } if (!veces || t - tv > 60000 || AGA_D(p1, pv) > 4) veces = 0; veces++; tv = t; pv = p1; if (veces < 2) { t0 = t; p0 = p; return; } veces = 0; agaNo = 1; agaNoP = p; nota("Crouch: this place doesn't let him walk crouched (%.0f %.0f %.1f), off until he leaves", p.x, p.y, p.z); } t0 = t; p0 = p; } }
static int agaCuenta(Q h) { /* where the count is, read from the three pieces of code themselves; 0 if they are not the ones known */
  static Q vt; static int d; Q v = 0, f[3]; B a[3][9]; SIZE_T r; int i, z; if (!leeq(h, &v) || !v) return 0; if (v == vt) return d; vt = v; d = 0;
  static const int O[3] = { 0x5d0, 0x5d8, 0x600 }; for (i = 0; i < 3; i++) if (!leeq(v + O[i], f + i) || !ReadProcessMemory(GetCurrentProcess(), (void *)f[i], a[i], 9, &r) || r != 9) return 0;
  if (a[0][0] != 0xff || a[0][1] != 0x81 || a[0][6] != 0x84 || a[0][7] != 0xd2 || a[1][0] != 0x8b || a[1][1] != 0x81 || a[2][0] != 0x33 || a[2][1] != 0xc0 || a[2][2] != 0x39 || a[2][3] != 0x81) { nota("Crouch: this body works in another way, left alone"); return 0; }
  z = *(int *)(a[0] + 2); if (z != *(int *)(a[1] + 2) || z != *(int *)(a[2] + 4) || z < 0x100 || z > 0x4000) return 0; nota("Crouch: ready"); return d = z; }
/* the number that multiplies the sight of the guards: mov rax,[x] / mov rcx,[rax+830] / mulss xmm6,[rcx+dc], only once in the whole game */
static Q agaDonde; static void agaBusca(const B *t, SIZE_T n) { static const B P[] = { 0x48, 0x8b, 0x88, 0x30, 8, 0, 0, 0xf3, 0x0f, 0x59, 0xb1, 0xdc, 0, 0, 0 }; const B *p = t + 7, *e = t + n - 15; int k = 0; Q g = 0;
  while (p < e && (p = memchr(p, 0xb1, e - p))) { const B *q = p - 10; if (q - 7 >= t && q + 15 <= t + n && !memcmp(q, P, 15) && q[-7] == 0x48 && q[-6] == 0x8b && q[-5] == 5) { k++; g = (Q)q + *(int *)(q - 4); } p++; }
  agaDonde = k == 1 ? g : 0; nota("Crouch: sight of the guards %s", agaDonde ? "found" : "not found, it stays as the game has it"); }
static void balaBusca(const B *, SIZE_T); static void agaBuscaVel(const B *, SIZE_T); static void poBusca(const B *, SIZE_T);
static void agaPrepara(void) { const B *m = (const B *)GetModuleHandleA(0); const IMAGE_NT_HEADERS *n = (const void *)(m + ((const IMAGE_DOS_HEADER *)m)->e_lfanew); const IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(n); agaBusca(m + s->VirtualAddress, s->Misc.VirtualSize); agaBuscaVel(m + s->VirtualAddress, s->Misc.VirtualSize); poBusca(m + s->VirtualAddress, s->Misc.VirtualSize); balaBusca(m + s->VirtualAddress, s->Misc.VirtualSize); }
/* the ones beside it are the same thing for a guard who is looking for him or fighting him: without them, crouching would do nothing once they are after him. The last one is a distance that is added */
static const int AGA_O[5] = { 0xdc, 0xd8, 0xe0, 0xe4, 0xe8 };
static void agaVista(int si) { Q a, b; float v; int i, n = 0; if (aga.quitaV) { if (si && aga.nivel == aga.quitaV - 1) return; for (i = 0; i < 5; i++) if (aga.vista[i] && *aga.vista[i] == aga.v0[i] * AGA_F[aga.quitaV - 1]) *aga.vista[i] = aga.v0[i]; memset(aga.vista, 0, sizeof aga.vista); aga.quitaV = 0; }
  if (!si || !aga.nivel || !agaDonde || !leeq(agaDonde, &a) || !a || !leeq(a + 0x830, &b) || !b) return;
  for (i = 0; i < 5; i++) { SIZE_T r = 0; if (!ReadProcessMemory(GetCurrentProcess(), (void *)(b + AGA_O[i]), &v, 4, &r) || r != 4 || !(v > (i == 4 ? .01f : .05f) && v < (i == 4 ? 80.f : 4.f))) { static int d; if (d++ < 5) nota("Crouch: sight number %x is %g, left alone", AGA_O[i], v); continue; } aga.vista[i] = (float *)(b + AGA_O[i]); aga.v0[i] = v; *aga.vista[i] = v * AGA_F[aga.nivel]; n++; }
  if (n) { static int k; aga.quitaV = aga.nivel + 1; if (k++ < 3) nota("Crouch: guards' sight x%.2f (they have %.2f %.2f %.2f %.2f %.2f)", AGA_F[aga.nivel], aga.v0[0], aga.v0[1], aga.v0[2], aga.v0[3], aga.v0[4]); } }
/* Getting up without moving: the game lets go of the crouch at once, but his pose only changes with his next step, and until then he looked crouched (seen on 30 December 2026). So he takes a very short one by himself:
   the stick is pushed for 150 ms, once the button is up, and never if he moves, crouches again or presses something else */
static volatile ULONGLONG agaEmpuja, agaEmp0;
static int agaPaso(int suelto, int quieto) { ULONGLONG t = GetTickCount64(); if (!agaEmpuja) return 0; if (!quieto || agachado || t - agaEmpuja > 2500 || (agaEmp0 && !suelto)) { agaEmpuja = agaEmp0 = 0; return 0; } if (!agaEmp0) { if (!suelto || t - agaEmpuja < 100) return 0; agaEmp0 = t; } if (t - agaEmp0 >= 150) { agaEmpuja = agaEmp0 = 0; return 0; } return 1; }
/* h: his body, c: him. puede: nothing going on that would make it wrong */
static void agaSigue(Q h, Q c, int puede, ULONGLONG t) { int d = h ? agaCuenta(h) : 0, n = d ? *(volatile int *)(h + d) : 0; LONG p = InterlockedExchange(&agaPide, 0); static ULONGLONG tp; if (p) tp = t; else if (tp && t - tp < 900) p = 1; else tp = 0; /* asked in the middle of a step where he can't: it waits a moment for him */
  if (aga.si && (h != aga.h || c != aga.c || n < 1)) { nota("Crouch: somebody else now, forgotten"); aga.si = 0; } /* the other body went away with its count */
  /* The whistle. For a moment his body is told that he is hidden, with the same count a bush uses, and the button goes to the game meanwhile. Seen in the game on 29 December 2026, on the deck of a ship: the waves of the whistle come out.
     In that game "Whistle" was also on the screen before the trick, so [Stance] Whistle=2 only passes the button on, without hiding him: not tried yet */
  if (aga.silb && (h != aga.h || c != aga.c || n < 1 + (aga.si != 0))) aga.silb = 0; /* what was asked is only forgotten when it is really gone: it used to be lost if he got up in the middle of a whistle, and he stayed hidden and crouched for good (seen on 29 December 2026) */
  if (InterlockedExchange(&agaSilba, 0) && d && aga.si && puede && !p && !aga.silb && !AGA_PELEA && !proNo[PR_SILBA]) { agaSono = t; if (siHaz(c)) nota("Whistle: asked, crouched"); else if (agaSilbaSi > 1) nota("Whistle: crouched and still"); else { ((void (*)(Q, B))AGA(h, 0x5d0))(h, 1); aga.silb = t; nota("Whistle: asked, crouched and still"); } }
  else if (aga.silb && (p || !puede || !aga.si || AGA_PELEA || proNo[PR_SILBA] || agaAlza || t - agaCorre < 160 || t - aga.silb > 900 || (t - aga.silb > 420 && t - agaPalanca < 150) /* he wants to walk */)) { ((void (*)(Q, B))AGA(h, 0x5d8))(h, 1); aga.silb = 0; }
  if (!d) { agachado = aga.si = 0; aga.silb = 0; agaVista(0); return; }
  if (agaTapado && !aga.si) { p = 0; tp = 0; } /* up on something the button was the game's: nothing is left asked for later */
  { LONG al = InterlockedExchange(&agaAlza, 0); if (al && aga.si && !p) { tp = 0; ((void (*)(Q, B))AGA(h, 0x5d8))(h, 0); aga.si = 0; nota("Crouch: up (%s), %d left", agaPor, *(volatile int *)(h + d)); } } if (agaNo && !aga.si) { p = 0; tp = 0; }
  if (aga.si && (p || !puede || t - agaCorre < 160)) { tp = 0; ((void (*)(Q, B))AGA(h, 0x5d8))(h, 0); aga.si = 0; if (p && puede && (LONGLONG)(t - agaPalanca) > 300) { agaEmp0 = 0; agaEmpuja = GetTickCount64(); } nota("Crouch: up (%s), %d left", p ? "asked" : puede ? "running" : "scene or helm", *(volatile int *)(h + d)); }
  else if (!aga.si && p && puede) { tp = 0; ((void (*)(Q, B))AGA(h, 0x5d0))(h, 0); aga.si = 1; aga.h = h; aga.c = c; nota("Crouch: down, %d asking", *(volatile int *)(h + d)); }
  agachado = aga.si; agaDentro = *(volatile int *)(h + d) > (aga.si ? 1 : 0) + (aga.silb ? 1 : 0); agaVista(aga.si); }

/* Running crouched. His steps come from his animations, and the game has a function that makes those of one person faster: he goes faster with his own steps, against the same walls, and his feet don't slide.
   It aims at AGA_MS metres a second, little by little */
#define AGA_MS 2.5f
static volatile LONG cargando; static Q agaF[3]; /* his animations, make them faster, how fast they are */
static Q agaUno(const B *t, SIZE_T n, const char *p, const char *m, int k, int raro) { const B *q = t, *e = t + n - k; Q r = 0; int c = 0, i; while (q < e && (q = memchr(q, (B)p[raro], e - q))) { const B *z = q - raro; q++; if (z < t) continue; for (i = 0; i < k && (m[i] == '?' || z[i] == (B)p[i]); i++); if (i == k) { c++; r = (Q)z; } } return c == 1 ? r : 0; }
#include "silbo.h"
static void agaBuscaVel(const B *t, SIZE_T n) {
  agaF[0] = agaUno(t, n, "\x48\x8b\x51\x08\x48\x85\xd2\x74\x09\x48\x83\xc1\x18\xe9\0\0\0\0\x33\xc0\xc3", "xxxxxxxxxxxxxx????xxx", 21, 2);
  agaF[1] = agaUno(t, n, "\x48\x89\x5c\x24\x10\x48\x89\x6c\x24\x18\x48\x89\x7c\x24\x20\x41\x54\x48\x83\xec\x20\x0f\xb7\x05\0\0\0\0\x45\x33\xe4\x4c\x8b\xd1\x44\x3b\xc0\x74\x21", "xxxxxxxxxxxxxxxxxxxxxxxx????xxxxxxxxxxx", 39, 32);
  agaF[2] = agaUno(t, n, "\x48\x83\xec\x28\xe8\0\0\0\0\x48\x85\xc0\x75\x0d\xf3\x0f\x10\x05\0\0\0\0\x48\x83\xc4\x28\xc3\xf3\x0f\x10\x00\x48\x83\xc4\x28\xc3", "xxxxx????xxxxxxxxx????xxxxxxxxxxxxxx", 36, 13);
  nota("Crouch: running crouched %s", agaF[0] && agaF[1] && agaF[2] ? "available" : "not available"); }
static struct { float f, puesta, propia, total, dp, dt_, base; V4 p, meta; ULONGLONG t, tp; int hay; } agaV = { .f = 1, .puesta = 1, .propia = 1.4f, .base = 1.4f };
static void agaPonVel(Q h, float f) { Q o, g; int k; static int dice; if (!agaF[0] || !agaF[1] || !agaF[2] || !leeq(h - 0x1f0 + 0x1e8, &o) || !o || !(g = ((Q (*)(Q))agaF[0])(o))) return;
  for (k = 0; k < 2; k++) { float y; if (cargando && (k || (LONGLONG)(agaV.t - agaPalanca) >= 200)) continue; /* he is loading: his arms, and all of him when he stands still, belong to recarga.h. Until revision 33 crouching took them back to normal at every picture */ y = ((float (*)(Q, int, int))agaF[2])(g, k, 0); if (fabsf(y - f) < .004f) continue; ((void (*)(Q, float, int, int, int))agaF[1])(g, f, k, 0, 0); if (dice < 12 && f > 1.3f) { dice++; nota("Crouch: steps of layer %d were x%.2f, now x%.2f", k, y, ((float (*)(Q, int, int))agaF[2])(g, k, 0)); } } agaV.puesta = f; }
/* His steps alone don't take him any further: seen in the game, 1.4 m/s whatever they are told. So each picture he is also moved a bit more along the way he has just moved by himself.
   Never more than his own step, never towards a wall and never where there is no ground: against a wall he doesn't move by himself, and then there is nothing to add. Returns 1 and where to put him */
static int agaAnda(Q h, V4 p, ULONGLONG t, V4 *da) { float dt, meta, dx, dy, d; int corre; if (!h) return 0; if (!agachado) { if (agaV.puesta != 1 && !cargando) agaPonVel(h, 1); agaV.f = 1; agaV.hay = 0; agaV.tp = 0; agaV.propia = agaV.base; agaV.t = t; return 0; }
  dt = agaV.t && t > agaV.t && t - agaV.t < 500 ? (t - agaV.t) / 1000.f : .016f; agaV.t = t; dx = agaV.hay ? p.x - agaV.p.x : 0; dy = agaV.hay ? p.y - agaV.p.y : 0; d = sqrtf(dx * dx + dy * dy); if (d > .3f) { d = dx = dy = 0; agaV.tp = 0; } agaV.p = p; agaV.hay = 1;
  if (!agaV.tp) { agaV.tp = t; agaV.dp = agaV.dt_ = 0; } else { agaV.dp += d; if (t - agaV.tp >= 180) { float s = 1000.f / (t - agaV.tp), v = agaV.dp * s; if (v < 6) { agaV.propia += (v - agaV.propia) * .5f; agaV.total = (agaV.dp + agaV.dt_) * s; } agaV.tp = t; agaV.dp = agaV.dt_ = 0; } }
  corre = t - agaRapido < 200; meta = 1; if (corre) { float v = agaV.propia > 1 ? agaV.propia : 1; meta = AGA_MS / v; if (meta < 1) meta = 1; if (meta > 1.9f) meta = 1.9f; }
  agaV.f += (meta - agaV.f) * (dt * 5 > 1 ? 1 : dt * 5); if (fabsf(agaV.f - meta) < .01f) agaV.f = meta; agaPonVel(h, corre && agaV.f > 1.02f ? agaV.f > 1.6f ? 1.6f : agaV.f : 1);
  if (corre) { static ULONGLONG tn; static int k; if (t - tn > 2500 && k < 60) { tn = t; k++; nota("Crouch: running, x%.2f, %.1f m/s, %.1f of his own", agaV.f, agaV.total, agaV.propia); } }
  if (agaV.f < 1.02f || d < .002f) return 0; *da = p; d = agaV.f - 1; if (d > .9f) d = .9f; da->x += dx * d; da->y += dy * d; return 1; }
static void agaPuesto(V4 p) { float x = p.x - agaV.p.x, y = p.y - agaV.p.y; agaV.dt_ += sqrtf(x * x + y * y); agaV.p = p; } /* he was moved: the next look starts from here */

/* The buttons. A long press for A, B and X, so a tap still does what it always did; a tap for the left trigger, so aiming stays the same; R3 with the right trigger held */
enum { AGA_B, AGA_A, AGA_X, AGA_LT, AGA_R3, AGA_NO, AGA_SUYO /* the one he chose: see agaSuyo in menu.h */, AGA_N };
typedef struct { int abajo, usado, fuera, eco, modo, libre, sil, ok0; DWORD t, te, pasa; int paso, corre, mia; } Boton;
static volatile LONG agaMant; /* 1: crouched only while the button is held */
/* What needs him on his feet: the helm, a chest, a body, a door. The game asks to hold the same button for all of them, so when holding it has got him up, the same press goes on to the game, once he is standing.
   By the helm and by the doors, known places, it doesn't wait to see whether it was a tap */
static volatile int agaLugar; /* by one of those places, or the game has something on the screen for it */
#define AGA_DEPIE 220
#define AGA_PASA(b, t) ((b)->pasa && !agachado && (t) - (b)->pasa >= AGA_DEPIE && (agaLugar || (t) - (b)->t >= AGA_TOQUE + 150))
/* B by default: a short tap and he crouches. If it is held, the game gets it, so looting and the rest stay the same. A and X hit and jump with a tap: those are held.
   Crouched, the same button: a tap gets him up; standing still, a tap whistles and holding it gets him up.
   baja: pressed now. otro: something else that makes it a combination. gatillo: running. ok: 1 he can now, 2 he will in a moment, 0 he can't (a wall, a scene, the helm).
   Returns 1 to hide it from the game, 2 to press it for the game, 3 to press the one that whistles, 0 to leave it as it is.
   In a fight these buttons block and strike, and there a late tap is a lost fight: nothing is hidden, it only counts how long it is held */
#define AGA_TOQUE 300
static int agaToca = 1;
#define AGA_DEMAS(m) ((m) < AGA_LT && (m) != AGA_B) /* A and X: with the trigger held they are running up things and the strong blow, and after a jump they are still down. Until the R37 holding them there crouched him in the middle of it */
#define AGA_QUIETO (GetTickCount64() - agaPalanca > 180)
static DWORD agaUlt; static int agaHubo; /* some controllers reach the game two ways at once: one press, one change */
static int agaManda(int ok) { return AGA_PELEA || ok == 0 || proNo[PR_AGA]; } /* the game needs its button: a fight, a scene, a place where he can't */
static int agaDa(DWORD desde, DWORD t) { if (agaHubo && ((int)(agaUlt - desde) >= -60 || t - agaUlt < 60)) return 0; agaHubo = 1; agaUlt = t; InterlockedExchange(&agaPide, 1); return 1; }
/* After a whistle the same button gets him up, for a moment: pressing again always does something */
#define AGA_OTRA 2500
static volatile DWORD agaSilbo; static int agaBoton_(Boton *b, int modo, int baja, int otro, int gatillo, int ok, DWORD t) { int toque = modo == AGA_B && agaToca && !agaMant; if (b->modo != modo) { *b = (Boton){ .modo = modo, .fuera = baja }; }
  if (b->eco == 1 && (t - b->te >= 65 || baja)) b->eco = 0; if (b->eco == 2 && (t - b->te >= (agaSilbaSi > 1 ? 110 : 240) || baja)) b->eco = 0;
  if (b->eco == 3 && ((int)(t - b->te) >= 110 || baja)) b->eco = 0;
  if (!baja) { int corto = b->abajo && !b->usado && !b->fuera, r = 0;
    if (b->abajo && b->usado && b->pasa && !b->paso && agaLugar) { b->eco = 3; b->te = b->pasa + AGA_DEPIE; if ((int)(t - b->te) > 0) b->te = t; } /* only a tap, and there is something to do here: once he is up it is given to the game */
    if (corto && modo == AGA_LT && !b->libre && t - b->t < 250 && ok == 1) agaDa(b->t, t);
    /* held back while something started that needs it: the game is given the whole press, down and up. Until dev.005 it was lost, and in a fight that was a block or a counter (seen on 1 January 2027, 15:34) */
    if (corto && modo < AGA_LT && !b->libre && proV[PV_BOTON] && nuBoton(b->sil || t - b->t < AGA_TOQUE, 0, agaManda(ok)) == NU_REPITE) { b->sil = 0; b->eco = 1; b->te = t; proDevuelve("pressed again for it", (int)(t - b->t)); corto = 0; }
    if (corto && modo < AGA_LT) { if (b->sil) { if (AGA_QUIETO) { InterlockedExchange(&agaSilba, 1); if (!agaSilbo || t - agaSilbo >= AGA_OTRA) agaSilbo = t ? t : 1; /* pressing it fast doesn't keep him whistling */ if (!siF) { b->eco = 2; b->te = t; } } else agaDa(b->t, t); }
      else if (toque) { if (t - b->t < AGA_TOQUE && b->ok0 && ok && !AGA_PELEA) agaDa(b->t, t); } else if (!b->libre) { b->eco = 1; b->te = t; } }
    b->abajo = b->usado = b->fuera = b->libre = b->sil = 0; b->pasa = 0; b->paso = 0; if (b->eco == 3 && (int)(t - b->te) >= 0) r = 2; if (b->eco == 1) r = 2; if (b->eco == 2 && t - b->te >= (agaSilbaSi > 1 ? 0 : 140)) r = 3; return r; }
  if (b->fuera) return 0;
  if (!b->abajo) { b->abajo = 1; b->usado = b->libre = b->sil = 0; b->t = t; b->ok0 = ok; b->corre = gatillo;
    if (agachado && modo < AGA_LT) { if (agaDentro) { b->fuera = 1; return 0; } if (agaSilbaSi && !proNo[PR_SILBA] && !agaLugar && !otro && !gatillo && !AGA_PELEA && AGA_QUIETO && !(agaSilbo && t - agaSilbo < AGA_OTRA && t - agaSilbo > 120)) { b->sil = 1; return 1; }
      b->usado = 1; b->pasa = t ? t : 1; if (AGA_PELEA && proV[PV_PELEA]) { b->libre = 1; agaPor = "a fight"; agaAlza = 1; return 0; } agaDa(t, t); if (AGA_PELEA) b->libre = 1; return !b->libre; } /* down already and moving: the same button gets him up at once, whatever else is pressed */
    if (modo < AGA_LT && !otro && (AGA_PELEA || gatillo || ok != 1)) { b->libre = 1; return 0; }
    if (ok != 1 || otro) { b->fuera = 1; return 0; } if (modo == AGA_R3) { b->usado = 1; agaDa(t, t); return 1; } }
  if (!b->libre && modo < AGA_LT && proV[PV_BOTON] && nuBoton(b->sil || (!b->usado && toque && t - b->t < AGA_TOQUE) || (b->usado && !b->paso), 1, agaManda(ok)) == NU_ENTREGA) { if (agachado && !b->usado) { agaPor = "the game needs the button"; agaAlza = 1; } b->sil = 0; b->usado = b->libre = b->paso = 1; proDevuelve("still down", (int)(t - b->t)); return 0; }
  if (b->sil) { if (t - b->t >= AGA_TOQUE) { b->sil = 0; b->usado = 1; b->pasa = t; agaDa(b->t, t); } return 1; }
  if (b->libre) { if ((otro || (AGA_DEMAS(modo) && (gatillo || b->corre || !b->ok0))) && !b->usado) b->fuera = 1; else if ((!toque || AGA_PELEA) && !(AGA_PELEA && proV[PV_PELEA]) /* holding it is how he defends himself */ && ok == 1 && !b->usado && t - b->t >= (AGA_PELEA ? 500 : 350)) { b->usado = 1; agaDa(b->t, t); } return 0; }
  if (b->usado) { if (AGA_PASA(b, t)) { b->paso = 1; return 0; } return 1; } if (otro || ok != 1) { b->fuera = 1; return 0; } if (modo == AGA_LT) return 0; if (toque) return t - b->t < AGA_TOQUE; if (t - b->t >= 350) { b->usado = 1; agaDa(b->t, t); } return 1; }
/* While held: what this press did is undone when it is let go. It is looked at from outside, so the rest doesn't know */
static int agaBoton(Boton *b, int modo, int baja, int otro, int gatillo, int ok, DWORD t) { DWORD u0 = agaUlt; int h0 = agaHubo, de = agachado != 0, r = agaBoton_(b, modo, baja, otro, gatillo, ok, t); if (!agaMant) { b->mia = 0; return r; }
  if (baja && !de && agaHubo && (!h0 || agaUlt != u0)) b->mia = 1; if (!baja && b->mia) { b->mia = 0; if (agachado || agaPide) { InterlockedExchange(&agaPide, 0); agaPor = "the button was let go"; if (agachado) InterlockedExchange(&agaAlza, 1); } } return r; }
/* The button while he hangs. -1: the usual applies. 0 as it is, 1 hidden from the game, 3 pressed for the game.
   Moving the stick or holding it a moment: it is the button of the game, and it lets go */
static volatile LONG reclama; static volatile ULONGLONG reHay;
static int agaCuelgaBoton(Boton *b, int baja, int otro, DWORD t) { static Boton *de; static int fase; static DWORD t0; /* 1 pressed, 2 let through until it is let go */
  if (baja < 0) { if (de == b) fase = 0; return -1; } /* the menu is open: what was half pressed is forgotten */
  if (fase && de != b) return -1;
  if (!fase) { if (!agaCuelga || !baja || b->abajo || agachado || !AGA_COLGADO || otro || !AGA_QUIETO || AGA_PELEA || proNo[PR_SILBA]) return -1; de = b; fase = 1; t0 = t; return 1; }
  if (fase == 1) { if (baja) { if (t - t0 < AGA_TOQUE && !otro && AGA_QUIETO && AGA_COLGADO && !AGA_PELEA && !proNo[PR_SILBA]) return 1; fase = 2; return 0; } fase = 0; *b = (Boton){ .modo = AGA_B }; if (proV[PV_BOTON] && (AGA_PELEA || proNo[PR_SILBA] || !AGA_COLGADO)) { b->eco = 1; b->te = t; proDevuelve("pressed again for it, hanging", (int)(t - t0)); return 3; } if (AGA_COLGADO) InterlockedExchange(&reclama, 1); return 1; }
  if (!baja) { fase = 0; *b = (Boton){ .modo = AGA_B }; } return 0; }
