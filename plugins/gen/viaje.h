/* Travel, hood and pause screen. All with functions of the game itself; every address is checked by its first bytes before use. */
#include <math.h>
#define ICONOS D(134)   /* MapIconManager */
#define VT_ICONO D(112) /* MapIcon */
#define VT_PUERTA D(113) /* the same for a gate to another region */
#define VT_PAUSA D(110) /* pause screen */
typedef struct { float x, y, z, w; } V4;
static volatile LONG hayObj, hayMarca, hayVuelta, esPuerta, capucha, nMat; static V4 pObj, pMarca, pVuelta, pBarco; static float dObj, dMarca, dBarco; static volatile LONG hayBarco; static volatile ULONGLONG tPide, tSalvo; /* no damage until then: a trip must never kill Shay */
static float lejos(V4 a, V4 b) { return sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)); }
static int vale(float x, float y, float z) { return x == x && y == y && z == z && fabsf(x) < 20000 && fabsf(y) < 20000 && fabsf(z) < 3000 && (x || y); }
static V4 donde(Q en) { V4 v = { 0 }; SIZE_T r; ReadProcessMemory(GetCurrentProcess(), (void *)(en + 0x50), &v, 16, &r); return v; }

static volatile ULONGLONG tMeta, tQuiere; static volatile LONG metaNo; /* last look finished; he asked before it did; and there was none */
/* The mission goal is an icon of the map. They live in the heap, so another thread looks for them while the Travel page is open */
typedef struct { V4 p; Q id; int f, n; float d; } Meta; /* the goal of the mission being played: an icon that comes and goes with it, always without the top byte of the marks the fixed ones carry */
#define META_ID 0x16f7aa5a0ull
typedef struct { V4 yo, mejor, pp; int n, np; float dp, dm; Meta m[24]; int nm; } Busca;
static void apuntaMeta(Busca *u, V4 v, Q id, int f, float d) { int i; for (i = 0; i < u->nm && (u->m[i].id != id || lejos(u->m[i].p, v) > 1.5f); i++); if (i == 24) return; if (i == u->nm) { u->nm++; u->m[i].p = v; u->m[i].id = id; u->m[i].f = f; u->m[i].d = d; u->m[i].n = 0; } u->m[i].n++; }
/* the nearest of the ones that are really on the map: the same goal has a copy for every place it is shown in, a leftover has few */
static int eligeMeta(const Meta *m, int n) { int i, k = -1, c, mx = 0; for (c = 0; c < 2 && k < 0; c++) { for (mx = i = 0; i < n; i++) if ((m[i].id == META_ID) == !c && m[i].n > mx) mx = m[i].n; for (i = 0; i < n; i++) if ((m[i].id == META_ID) == !c && m[i].n * 2 >= mx && (k < 0 || m[i].d < m[k].d)) k = i; } return k; }
static struct { char *p; SIZE_T n; } zonaI[64]; static int nZona; /* where the icons were: looked at first, everything takes seconds */
static int miraZona(Busca *u, char *x, SIZE_T tam) { static B b[(1 << 20) + 128]; int hubo = 0; for (SIZE_T o = 0; o < tam; o += 1 << 20) { SIZE_T r = 0, k = tam - o, i; B *p = (B *)x + o; if (k > sizeof b) k = sizeof b; if (p < b + sizeof b && p + k > b) continue;
    ReadProcessMemory(GetCurrentProcess(), p, b, k, &r); for (i = 0; i < 1 << 20 && i + 0x88 <= r; i += 16) if (*(Q *)(b + i) == VT_ICONO || *(Q *)(b + i) == VT_PUERTA) { float *f = (float *)(b + i + 8); Q h = *(Q *)(b + i + 0x28), id; V4 v = { f[0], f[1], f[2], 0 }; if (!vale(v.x, v.y, v.z) || !leeq(h - 8, &id)) continue; hubo = 1; float d = lejos(v, u->yo); if (*(Q *)(b + i) == VT_PUERTA) { if (*(int *)(b + i + 0x80) & 0x200000) { u->np++; if (d < u->dp) { u->dp = d; u->pp = v; } } continue; } if (!(*(int *)(b + i + 0x80) & 0xff000000)) apuntaMeta(u, v, id, *(int *)(b + i + 0x80), d); if (id < 0xb79319800ull || id > 0xb79319804ull) continue; u->n++; if (d < u->dm) { u->dm = d; u->mejor = v; } } } return hubo; }
static void buscaMeta(void) {
  static ULONGLONG tTodo; Busca u = { 0 }; MEMORY_BASIC_INFORMATION m; char *x = 0; Q c = persona(); int i; ULONGLONG t0 = GetTickCount64(); if (!c) return; u.dp = u.dm = 1e9f; u.yo = donde(c);
  for (i = 0; i < nZona; i++) if (VirtualQuery(zonaI[i].p, &m, sizeof m) == sizeof m && m.State == MEM_COMMIT && m.Protect == PAGE_READWRITE) miraZona(&u, m.BaseAddress, m.RegionSize);
  if (!u.n && !u.nm && (!tTodo || t0 - tTodo > 4000 || !nZona)) { u.np = u.nm = 0; u.dp = 1e9f; nZona = 0; while (VirtualQuery(x, &m, sizeof m) == sizeof m) { if (m.State == MEM_COMMIT && m.Type == MEM_PRIVATE && m.Protect == PAGE_READWRITE && miraZona(&u, m.BaseAddress, m.RegionSize) && nZona < 64) { zonaI[nZona].p = m.BaseAddress; zonaI[nZona++].n = m.RegionSize; } x = (char *)m.BaseAddress + m.RegionSize; } tTodo = GetTickCount64(); { static int v; if (v < 10) { v++; nota("goal: everything looked at in %llu ms, %d places with icons", tTodo - t0, nZona); } } }
  { int k = eligeMeta(u.m, u.nm); static Q ui; static V4 up; if (k >= 0) { u.mejor = u.m[k].p; u.dm = u.m[k].d; u.n = 1; if (ui != u.m[k].id || lejos(up, u.m[k].p) > 25) { static int v; ui = u.m[k].id; up = u.m[k].p; if (v++ < 30) { char z[400] = ""; int l = 0, q; for (q = 0; q < u.nm && l < 340; q++) l += snprintf(z + l, 400 - l, " %llx/%x*%d %.0fm", u.m[q].id, u.m[q].f, u.m[q].n, u.m[q].d); nota("goal of the mission: %.0f m, number %d of:%s", u.dm, k, z); } } } }
  if (!u.n && u.np) { u.mejor = u.pp; u.dm = u.dp; u.n = u.np; esPuerta = 1; } else esPuerta = 0; if (u.n) { pObj = u.mejor; dObj = u.dm; } hayObj = u.n; tMeta = GetTickCount64(); }
static void buscaBarco(Q c, Q b) { if (b) { pBarco = donde(b); pBarco.z = 0; dBarco = lejos(pBarco, donde(c)); } hayBarco = b && vale(pBarco.x, pBarco.y, 0); }
static void buscaMarca(void) { Q g, c = persona(); float f[2]; SIZE_T r; if (!c || !leeq(ICONOS, &g) || !g) { hayMarca = 0; return; } if (!*(volatile B *)(g + 0x141)) { hayMarca = 0; return; } if (!ReadProcessMemory(GetCurrentProcess(), (void *)(g + 0x98), f, 8, &r) || !vale(f[0], f[1], 0)) { hayMarca = 0; return; } pMarca.x = f[0]; pMarca.y = f[1]; pMarca.z = 0; dMarca = lejos(pMarca, donde(c)); hayMarca = 1; }
static int menuAbierto(void);
static DWORD WINAPI hiloMapa(void *z) { ULONGLONG u = 0; (void)z; for (;; Sleep(120)) { ULONGLONG t = GetTickCount64(); int espera = tQuiere && t - tQuiere < 20000; if (!espera && !menuAbierto() && (!tPide || t - tPide > 1500)) continue; buscaMarca(); if (!espera && u && t - u < 2500) continue; buscaMeta(); u = GetTickCount64();
    if (tQuiere && tMeta > tQuiere) { ULONGLONG q = tQuiere; if (hayObj && dObj >= 12) { tQuiere = 0; pide("meta", 1); } else if (u - q > 9000 || hayObj) { tQuiere = 0; metaNo = 1; } } } }

/* First solid thing between two points */
static int rayo(Q mundo, V4 a, V4 dir, float dist, V4 *da) { B r[0x240] __attribute__((aligned(16))); V4 t __attribute__((aligned(16))), A __attribute__((aligned(16))) = a, D __attribute__((aligned(16))) = dir; Q h; int si = 0; memset(r, 0, sizeof r); A.w = 1; D.w = 0;
  ((void (*)(void *))D(36))(r); ((void (*)(void *, int, int))D(34))(r, 11, 0);
  if (((B (*)(void *, Q, V4 *, V4 *, float, B, B))D(35))(r, mundo, &A, &D, dist, 0, 1) && (h = ((Q (*)(void *, int))D(2))(r + 0x10, -1))) { *da = *((V4 *(*)(Q, V4 *))D(1))(h, &t); si = 1; }
  ((void (*)(void *))D(4))(r + 0x50); ((void (*)(void *))D(3))(r + 0x40); ((void (*)(void *))D(39))(r + 0x10); return si; }
static int suelo(Q c, V4 p, float alto, float bajo, V4 *da) { Q m; V4 a = p, d = { 0, 0, -1, 0 }; a.z += alto; return leeq(c + 0x70, &m) && m && rayo(m, a, d, alto + bajo, da); }
/* A flat, open spot a few steps away from the target, never on top of it */
static int seguro(Q c, V4 a, int marca, V4 *da) { static const float R1[] = { 7, 11, 16, 4 }, R2[] = { 2, 3.5f, 5, 7 }; const float *R = marca == 2 ? R2 : R1; V4 h, g, arriba = { 0, 0, 1, 0 }; Q m; int i, k, j; float alto = marca == 2 ? 9 : marca ? 340 : 2.5f, bajo = marca == 2 ? 8 : marca ? 460 : 7; if (!leeq(c + 0x70, &m) || !m || !suelo(c, a, marca == 2 ? 9 : marca ? 340 : 1.4f, marca == 2 ? 8 : marca ? 460 : 12, &h)) return 0;
  for (i = 0; i < 4; i++) for (k = 0; k < 8; k++) { V4 p = a, t; int mal = 0; p.x += R[i] * cosf(k * .7853982f + i); p.y += R[i] * sinf(k * .7853982f + i); if (!suelo(c, p, alto, bajo, &g) || fabsf(g.z - h.z) > 2.5f || g.z < .3f) continue;
      t = g; t.z += .4f; if (rayo(m, t, arriba, 2.2f, &t)) continue; for (j = 0; j < 4 && !mal; j++) { V4 q = g, w; q.x += j == 0 ? 1.f : j == 1 ? -1.f : 0; q.y += j == 2 ? 1.f : j == 3 ? -1.f : 0; if (!suelo(c, q, 1.2f, 1.8f, &w) || fabsf(w.z - g.z) > .6f) mal = 1; } if (mal) continue; *da = g; return 2; }
  *da = h; return 1; }
/* Open water for the ship: nothing solid within 110 m, looking down from above and also along the surface */
static int tierra(Q c, V4 a) { V4 h, d = { 0 }; Q m; int i, k; if (!leeq(c + 0x70, &m) || !m) return 0; for (k = 1; k < 4; k++) for (i = 0; i < 12; i++) { V4 p = a; float R = k == 1 ? 38 : k == 2 ? 72 : 110, x = i * .5235988f; p.x += R * cosf(x); p.y += R * sinf(x); p.z = 0; if (suelo(c, p, 160, 7, &h)) return k * 100 + i; }
  for (i = 0; i < 16; i++) { V4 p = a; float x = i * .3926991f; d.x = cosf(x); d.y = sinf(x); d.z = 0; p.x += d.x * 32; p.y += d.y * 32; p.z = 3; if (rayo(m, p, d, 80, &h)) return 1000 + i; } return 0; }
/* The same thing the game does in its own "teleport to ghost position" */
static void pon4(Q en, V4 p) { Q at; V4 v = donde(en); p.w = v.w; if (leeq(en + 0x18, &at) && at) ((Q (*)(Q))D(32))(at); *(V4 *)(en + 0x50) = p; ((void (*)(Q, Q))D(6))(en, en + 0x20); }
static struct { int fase, marca, paso; V4 a, meta, desde; ULONGLONG t0, tc; } vj;
static void enBarco(void) { float d = lejos(vj.meta, vj.desde), k = d > 1 ? (d - 130 - 45 * (vj.paso / 3)) / d : 0, l = vj.paso % 3 == 1 ? 90 : vj.paso % 3 == 2 ? -90 : 0; if (k < 0) k = 0; vj.a = vj.desde; vj.a.x += (vj.meta.x - vj.desde.x) * k; vj.a.y += (vj.meta.y - vj.desde.y) * k; if (d > 1) { vj.a.x -= (vj.meta.y - vj.desde.y) / d * l; vj.a.y += (vj.meta.x - vj.desde.x) / d * l; } }
static void viaja(Q c, V4 a, int marca) { Q s = ((Q (*)(Q))D(92))(objeto); V4 h; int ya; memset(&vj, 0, sizeof vj); vj.marca = marca; vj.meta = vj.a = a; vj.t0 = GetTickCount64(); tSalvo = vj.t0 + 15000; vj.desde = donde(s ? s : c); pVuelta = donde(c); hayVuelta = 1;
  if (s) { enBarco(); vj.fase = 3; pon4(s, vj.a); }
  else { ya = seguro(c, a, marca, &h); if (ya) { vj.a = h; vj.a.z += .05f; tSalvo = vj.t0 + 6000; } else { vj.a.z = marca == 2 ? 9 : marca ? 60 : a.z + .6f; vj.fase = 1; } pon4(c, vj.a); if (ya) nota("Ground already there (%d)", ya); }
  nota("Travel to %.0f %.0f %.1f%s", vj.a.x, vj.a.y, vj.a.z, s ? " with the ship" : ""); }
static void sigue(Q c) { V4 h; ULONGLONG n = GetTickCount64(), t = n - vj.t0; int ya; if (!vj.fase) return;
  if (vj.fase == 3) { Q s = ((Q (*)(Q))D(92))(objeto); int q; static int libre; if (!s || t > 30000) { vj.fase = 0; tSalvo = n + 8000; return; } tSalvo = n + 10000; if (n - vj.tc < 250 || t < 600) return; vj.tc = n; q = tierra(c, vj.a);
    if (!q) { if (++libre < 5) return; libre = 0; vj.fase = 0; nota("Open water, %d tries", vj.paso); return; } libre = 0; /* it has to stay clear for a second, so what loads late counts too */
    nota("Something solid (%d) at %.0f %.0f", q, vj.a.x, vj.a.y); do { vj.paso++; enBarco(); } while (vj.paso <= 60 && tierra(c, vj.a)); if (vj.paso > 60) { pon4(s, vj.desde); vj.fase = 0; nota("No open water near: back to the start"); return; } pon4(s, vj.a); return; }
  if (t > 700 && n - vj.tc > 200 && (vj.tc = n, ya = seguro(c, vj.meta, vj.marca, &h))) { h.z += .05f; pon4(c, h); vj.fase = 0; tSalvo = n + 6000; nota("Ground at %.1f after %llu ms (%d)", h.z, t, ya); return; } /* waits in the air until the ground has loaded */
  if (t > (vj.marca ? 9000 : 6000)) { V4 p = vj.a; if (vj.marca) p.z = .5f; pon4(c, p); vj.fase = 0; tSalvo = n + 6000; nota("No ground there"); return; } pon4(c, vj.a); }

/* Hood: 0 as the game, 1 up in fights and cutscenes and down otherwise, 2 always up, 3 always down */
static Q cap(Q c) { Q a, h; if (!leeq(c + 0x130, &a) || !a || !leeq(a + 0x40, &h) || !h) return 0; return ((Q (*)(Q, int))(*(Q **)h)[0x90 / 8])(h, 0); }
static int peleando(Q c) { Q b, k; if (!leeq(c + 0x70, &b) || !b || !leeq(b + 0xe80, &k) || !k) return 0; return ((B (*)(Q))D(80))(k); }
static int estados(Q c, unsigned *v) { Q b, k, m, d; SIZE_T r = 0; if (!leeq(c + 0x70, &b) || !b || !leeq(b + 0xe80, &k) || !k || !leeq(k + 0x30, &m) || !m || !leeq(m + 0x78, &d) || !d) return 0; ReadProcessMemory(GetCurrentProcess(), (void *)d, v, 64, &r); return r == 64; }
static int puesta(Q h) { return ((int (*)(Q))(*(Q **)h)[0x6f8 / 8])(h) != 1; } /* the game says 1 when it's down */
/* 0x155: whether this outfit is allowed to use its hood. Some have one and the game keeps it locked */
/* The game's own gesture, with the hands. It only starts it when he stands still or walks: here it's started right away, and the hood changes when the hands get there instead of waiting for the end */
static struct { ULONGLONG t; int si, f; } gesto; static int CUANDO = 1300; /* only if something cut the gesture short */
static int empieza(Q h, int si); /* starts the gesture; 0 if he can't this instant */
static Q capMia; /* the body the mod put the hood on, 0 when it was not the mod */ static Q capLlave; /* the outfit whose hood the mod unlocked: it is locked again when the hood is the game's */
static int ponCap(Q h, int si, int ya) { Q g = 0, y = h - 0x1f0, v; capMia = si ? h : 0; if (!*(volatile B *)(h + 0x155)) { *(volatile B *)(h + 0x155) = 1; capLlave = h; nota("Hood unlocked for this outfit"); }
  (void)g; (void)y; (void)v; if (!ya) { int f = empieza(h, si); if (f < 0) return 0; gesto.t = GetTickCount64(); gesto.si = si; gesto.f = f; return 1; }
  gesto.t = 0; return ((B (*)(Q, B, B, B))(*(Q **)h)[(si ? 0x710 : 0x708) / 8])(h, 1, 1, 0); }
static int empieza(Q h, int si) { Q g = 0, y = h - 0x1f0, v, o = 0, l = 0; int fue; if (leeq(y, &v) && v) g = ((Q (*)(Q, int))(*(Q **)y)[0x90 / 8])(y, 0x4b); if (!g) return -1; /* in the air: later */
  ((B (*)(Q))(*(Q **)g)[(si ? 0x10 : 0) / 8])(g); fue = ((B (*)(Q))(*(Q **)g)[(si ? 0x18 : 8) / 8])(g);
  /* Never on a ship nor with a goal of a mission on the map: this tells his body to change what it is doing, and there the story may be counting on it */
  if (!fue && !hayObj && !(leeq((Q)persona() + 0x18, &v) && v) && leeq(g - 0x80, &o) && o && leeq(o + 0x1028, &l) && l && leeq(l + 0x20, &l) && l) { ((void (*)(Q, int))D(33))(l + 0x48, 0x1d); fue = 2 * ((B (*)(Q))(*(Q **)g)[(si ? 0x18 : 8) / 8])(g); } /* running, it doesn't ask by itself: asked for him */
#ifdef LAB
  nota("gesture %d: %d", si, fue);
#endif
  return fue; }
static int sinCapucha(void); /* the looks of somebody who has no hood: nothing to put on or take off, and no gesture either */
static void sigueGesto(Q c) { Q h; static ULONGLONG tr; if (gesto.t && !gesto.f && GetTickCount64() - tr > 60 && (h = cap(c))) { tr = GetTickCount64(); gesto.f = empieza(h, gesto.si); if (gesto.f < 0) gesto.f = 0; if (gesto.f) gesto.t = tr; } if (!gesto.t || (int)(GetTickCount64() - gesto.t) < CUANDO) return; gesto.t = 0; if ((h = cap(c)) && puesta(h) != gesto.si) ((B (*)(Q, B, B, B))(*(Q **)h)[(gesto.si ? 0x710 : 0x708) / 8])(h, 1, 1, 0); }
static int cine(int);
static volatile int mano; /* by hand. 1: put on, stays on until it's taken off by hand. 2: taken off, stays off until there's a new reason to put it on */
static ULONGLONG manoT; static volatile LONG manoS = 60; /* seconds that what he did by hand rules over the rules, when they are on. 0: until he changes it. Until the R36 it was always 0: one press in the wheel and the hood was nailed for the whole session (1 January 2027) */
static int escondido(Q c); static volatile LONG agachado; /* by hand: see sigilo.h */
#ifdef LAB
static int labAuto;
#endif
static volatile ULONGLONG boT; /* on foot and nothing going on, when it was last seen: the quick buttons, in botones.h */ static volatile ULONGLONG tApunta; /* the button that aims */ static volatile ULONGLONG tCorre; /* the run button, with the stick or the keys pushed: known before he has even started */
static int escTarda(void); static int hayEnemigo(Q c, float r); static int aguila(Q c) { Q m, g; return leeq(c + 0x70, &m) && m && leeq(m + 0xe88, &g) && g && *(volatile B *)(g + 0x38) & 1; } static int suelo(Q, V4, float, float, V4 *);
/* Nothing under his feet and not falling: up a wall, on a branch, hanging from a ledge */
static int trepa(Q c, V4 p, ULONGLONG t) { static ULONGLONG tl, t0; static float z; static int r; V4 g; float vz; if (t - tl < 90) return r; vz = tl && t - tl < 600 ? (p.z - z) * 1000 / (t - tl) : 0; tl = t; z = p.z; if (p.z < .8f || vz < -5 || suelo(c, p, .6f, .9f, &g)) { t0 = 0; return r = 0; } if (!t0) t0 = t; return r = t - t0 > 220; }
/* ---- Why he would cover himself ----
   One place looks at what is going on, and the hood and the neckerchief both ask it, each with its own switches. A reason lasts a moment after it is gone, so what goes up stays up while any other one is left */
enum { MO_PELEA = 1, MO_CORRE = 2, MO_OCULTO = 4, MO_AGA = 8, MO_VISTO = 16, MO_CERCA = 32, MO_HUMO = 64, MO_N = 7 };
static volatile LONG boAviso; /* what was just asked by hand, to say it on the screen: 1 hood on, 2 off, 4 neckerchief on, 8 off */ static volatile LONG panModo = 1, rato = 1500; static int panMano; static ULONGLONG moT[MO_N]; static float moVel; static int visto(Q c), humoCerca(Q c);
static int moDura(int i, ULONGLONG t) { static const int MIN[MO_N] = { 1500, 600, 900, 300, 1200, 1200, 900 }; int d = rato > MIN[i] ? rato : MIN[i]; return moT[i] && t - moT[i] < (ULONGLONG)d; }
static void motivos(Q c, ULONGLONG t) { static ULONGLONG tl, tq, tn, barco_; static V4 u; static Q cc; V4 p; int r = !!(quiero[T_CVIS] || (quiero[T_PVIS] && !quiero[T_PSIN])), z = !!(quiero[T_CCER] || (quiero[T_PCER] && !quiero[T_PSIN])); if (t - tl < 40) return; tl = t; if (c != cc) { cc = c; memset(moT, 0, sizeof moT); tq = 0; moVel = 0; }
  p = donde(c); { Q at = 0; if (leeq(c + 0x18, &at) && at) barco_ = t; } if (t > tq && t - tq < 1500) { float v = lejos(p, u) * 1000 / (t - tq); moVel += ((v > 14 ? moVel : v) - moVel) * .5f; } u = p; tq = t;
  if (peleando(c)) moT[0] = t; /* on a deck that moves, how fast he goes is mostly how fast the ship goes: there only the button counts */ if ((LONGLONG)(t - tCorre) < 160 ? moVel > .5f : t - barco_ > 1500 && (moVel > 3.7f || (moVel > 2.7f && t - moT[1] < 300))) moT[1] = t; if (escondido(c) || trepa(c, p, t) || aguila(c)) moT[2] = t; if (agachado) moT[3] = t;
  if (t - tn > 350) { tn = t; if (r && visto(c)) moT[4] = t; if (z && hayEnemigo(c, t - moT[5] < 1200 ? 20 : 15)) moT[5] = t; } if (humoCerca(c)) moT[6] = t; }
static int moCuales(ULONGLONG t, const int *T) { int i, r = 0; for (i = 0; i < MO_N; i++) if (T[i] >= 0 && quiero[T[i]] && moDura(i, t)) r |= 1 << i; return r; }
static const int MO_CAP[MO_N] = { T_CPEL, T_CCOR, T_CESC, T_CAGA, T_CVIS, T_CCER, T_CHUM }, MO_PAN[MO_N] = { T_PPEL, T_PCOR, T_PESC, T_PAGA, T_PVIS, T_PCER, -1 };
static void capCierra(Q c) { Q h; if (!capLlave || !(h = cap(c))) return; if (h == capLlave) { if (puesta(h)) return; *(volatile B *)(h + 0x155) = 0; nota("Hood locked again for this outfit, as the game had it"); } capLlave = 0; }
static void cuidaCap(Q c) { static ULONGLONG tl, tMal, tGesto; static int antesQ = -1; int trig; ULONGLONG t = GetTickCount64(); int q, esc; Q h; 
  /* The helm goes before everything here, scenes and "always" too: nothing is changed, and a gesture half asked for is forgotten, not finished */
  if (proMar() || (proF.hay & NU_SEGURO)) { gesto.t = 0; tl = t; if (proF.hay & NU_SEGURO) capCierra(c); return; }
  motivos(c, t); if (GetAsyncKeyState(VK_RBUTTON) & 0x8000) tApunta = t;
  if (!capucha && !mano) capCierra(c); if (sinCapucha()) { if (t - tl < 45) return; tl = t; mano = 0; antesQ = -1; gesto.t = 0; if ((h = cap(c)) && puesta(h)) ((B (*)(Q, B, B, B))(*(Q **)h)[0x708 / 8])(h, 1, 1, 0); return; } if (((!capucha || capucha == 4) && mano != 1 && !(capucha == 4 && mano)) || t - tl < 45) return;
#ifdef LAB
  if (!labAuto) return; /* the lab moves it by hand */
#endif
  tl = t; if (!(h = cap(c))) return; esc = cine(0) > 0; trig = moCuales(t, MO_CAP); if (capMia && (capMia != h || (!puesta(h) && !gesto.t))) capMia = 0;
#define HACE(x, ms) (x && t - x < ms)
  /* Always on means always: with the switch for scenes, going aboard took it down and put it back with his hands (reported by BigJubs) */
  if (esc && !quiero[T_CCIN] && capucha != 2 && escTarda()) return; /* down when it begins; after that the scene decides */
  /* A scene, or the story has his hands: he looks as the story says. Only the hood the mod had put on goes down; one that the game itself put on is left alone. What he chose is kept, and comes back when he can really be played again */
  if (proV[PV_ROPA] && esc && !quiero[T_CCIN] && capucha != 2) { if (gesto.t && gesto.si) { gesto.t = 0; capMia = h; } if (!capMia) return; }
  else if (!esc && (proNo[PR_CAPA] || (!mano && proV[PV_ROPA] && proV[PV_MISION] && proF.sabe > 0 && !(proF.deja & PP_ARMAS) && !puesta(h) /* wounded, or among people without his weapons: nothing is put on him */))) return;
  q = esc ? quiero[T_CCIN] || capucha == 2 : capucha == 4 ? mano == 1 : capucha != 1 ? capucha == 2 : ((Q (*)(Q))D(92))(objeto) ? quiero[T_CTIM] : trig; q = q != 0;
  if (mano == 2 && q && !antesQ) mano = 0; if (mano && capucha == 1 && manoS && manoT && t - manoT > (ULONGLONG)manoS * 1000) { mano = 0; nota("Hood: what was done by hand ends after %ld s, the rules go on", manoS); } antesQ = q; if (mano && !esc) q = mano == 1; /* in a scene only its own switch counts */ if (gesto.t || puesta(h) == q) { tMal = 0; return; }
  /* Seen in the game: he ran, stopped to aim, and in the middle of it his hands went to the hood; and with short runs, up and down every second. While he aims, and a moment after, his hands stay on the weapon;
     and it never goes down right after going up. Crouching always puts it on at once, and so does whatever is done by hand */
  if (!mano && !esc && !(q && agachado) && (HACE(tApunta, 1500) || (!q && HACE(tGesto, 4000)))) return; tGesto = t;
  /* If the game keeps taking it down, it has a reason: three times in two seconds and it is left alone for ten */
  if (!mano && capucha == 2) { static ULONGLONG t1, calla; static int nv; if (t < calla) return; if (t - t1 > 2000) { t1 = t; nv = 0; } if (++nv > 3) { calla = t + 10000; nv = 0; nota("Hood: the game wants it down here, left alone for a while"); return; } }
  { static int nn, uq = -1; if (nn < 80 && uq != q * 2 + esc) { uq = q * 2 + esc; nn++; nota("hood %s: reasons %d, scene %d, hand %d", q ? "up" : "down", trig, esc, mano); } } if (ponCap(h, q, esc || (capucha == 2 && !mano))) tMal = 0; else if (!tMal) tMal = t; else if (t - tMal > 250) { ponCap(h, q, 1); tMal = 0; } } /* hanging from a wall he has no free hands */

static int escondido(Q c) { unsigned v[16]; return estados(c, v) && v[0] >> 7 & 1; } /* in a bush, a haystack...: seen in game, on when going in and off when coming out */
/* only with [Debug] States=1: which of his states change, to find new ones */
static wchar_t ini[MAX_PATH]; static volatile ULONGLONG tL1; /* the button that loads the pistols: what changes in him after it, to find how long loading takes */
static void verCarga(Q c) { static unsigned u[16]; static ULONGLONG t0, tl; static int van; unsigned v[16]; ULONGLONG t = GetTickCount64(), p = tL1; char z[500] = ""; int i, l = 0; if (!p || t - p > 9000 || van > 400 || t - tl < 25) return; tl = t; if (!estados(c, v)) return; if (p != t0) { t0 = p; van++; nota("L1 pressed"); memcpy(u, v, 64); return; }
  for (i = 0; i < 512 && l < 470; i++) if ((v[i / 32] ^ u[i / 32]) >> (i % 32) & 1) l += snprintf(z + l, 500 - l, "%c%d ", v[i / 32] >> (i % 32) & 1 ? '+' : '-', i); if (l) { van++; nota("  L1 +%d ms %s", (int)(t - p), z); } memcpy(u, v, 64); }
static int verSi(void) { static int si = -1; if (si < 0) si = GetPrivateProfileIntW(L"Debug", L"States", 0, ini); return si; }
static void verEstados(Q c) { static int van; if (!verSi()) return; verCarga(c); if (van > 600) return; static unsigned u[16]; unsigned v[16]; char z[600] = ""; int i, l = 0; static ULONGLONG t; if (GetTickCount64() - t < 150) return; t = GetTickCount64(); if (!estados(c, v)) return; for (i = 0; i < 512; i++) if ((v[i / 32] ^ u[i / 32]) >> (i % 32) & 1 && l < 560) l += snprintf(z + l, 600 - l, "%c%d ", v[i / 32] >> (i % 32) & 1 ? '+' : '-', i); { static V4 pa; V4 p = donde(c); float d = lejos(p, pa); if (l || d > .05f) van++, nota("st z%.2f v%.1f %s", p.z, d / .15f, z); pa = p; } memcpy(u, v, 64); }
/* The pause screen reads money and materials once, when it opens: this asks it to read them again */
static void trabaja(void); static void enPausa(void); static void (*oPausa)(Q, Q, Q, Q); static volatile LONG nPausa;
/* the first page of the pause menu fills in its own bar when it opens (D(58)): we keep that page to fill it in again */
#define VT_RAIZ D(111)
static Q (*oRaiz)(Q, Q, Q, Q); static volatile Q raiz, vRaiz; static volatile ULONGLONG tRaiz; static LONG nRaiz;
static Q hRaiz(Q u, Q a, Q b, Q c) { Q r = oRaiz(u, a, b, c), v = 0; leeq(u, &v); vRaiz = v; raiz = u; tRaiz = GetTickCount64(); nRaiz = nMat; return r; }
static void barraRaiz(void) { Q v, u = raiz; if (!u || nRaiz == nMat || dentro) return; nRaiz = nMat; if (!leeq(u, &v) || v != vRaiz || !v) return; if (__builtin_setjmp(salta)) { nota("Pause menu: fault at %llx", dondeF); raiz = 0; return; } dentro = 1; ((void (*)(Q))D(58))(u); dentro = 0; nota("Pause menu brought up to date"); }
/* 59 and 60 are instructions that carry an address with them: it is read from there, because in each version of the game it is another */
static void hPausa(Q s, Q a, Q b, Q c) { static struct { Q s; LONG n; } P[32]; static int nPag; int i; Q g, u; int e; oPausa(s, a, b, c); if (!nPausa++) nota("Pause screen seen"); lastPauseDraw=GetTickCount64(); crouchReady=0;
 // Do not run world updates or refresh cached inventory on a passive pause draw.
 if(dentro || ci==cf || !tViva || lastPauseDraw-tViva>2500 || !VALE(57) || !VALE(59) || !VALE(60)) return;
 enPausa(); barraRaiz(); /* the main loop doesn't get here while the game is paused */ for (i = 0; i < nPag && i < 32 && P[i].s != s; i++); if (i == nPag || i == 32) { i = nPag++ % 32; if (nPag > 32) nPag = 32; P[i].s = s; P[i].n = nMat; /* several pages take turns here */ } if (P[i].n == nMat || !leeq(s + 8, &g) || !g) return; e = *(int *)(g + 0x10); if (e == 2 || e == 3) return; P[i].n = nMat; if (dentro) return; if (__builtin_setjmp(salta)) { nota("Pause screen: fault at %llx", dondeF); return; } dentro = 1;
  ((void (*)(Q))D(57))(s); u = ((Q (*)(Q))D(38))(g); { int oro = ((int (*)(Q))D(63))(u), renta; Q r = 0, q; if (leeq(lee(D(59) + 3), &q) && q) r = ((Q (*)(Q, Q))D(25))(q, ((Q (*)(void))D(87))()); renta = r ? ((int (*)(Q))D(88))(r) : 0; ((void (*)(Q, Q, int, int))D(53))(g, lee(D(60) + 3), oro, renta); { Q z = 0; leeq(g + 0x38, &z); nota("Pause screen %d of %d: %d shown (%llx, %d, %llx)", i, nPag, oro, s, e, z); } } dentro = 0; }
