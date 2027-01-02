/* HaDezOG Studios, the core: who goes first. MIT License.
 * It knows nothing of any game: no address, no class, no button. The game goes first, always: what the story needs, its scenes, the fight, the thing it offers on the screen, and last of all what a mod adds.
 * A mod says what each of its things can't live with (nunca) and what the game must be allowing (pide), and once per turn gives a picture of what is going on (NuFoto). Back comes, for each thing, the one reason it has to wait, or 0.
 * Only the thing that gets in the way waits; the rest go on. When the picture can't be trusted (NU_DUDA) the original stays and only what asked for it waits.
 * Used by Rogue Overhaul (proteccion.h is its half). The same file can be copied as it is to another game: only the half that gives the picture has to be written again */
#ifndef HADEZOG_NUCLEO
#define HADEZOG_NUCLEO 1
typedef unsigned long long NuT; /* milliseconds, any clock that only goes forward */
/* What can be going on, from the first that rules to the last. The order of the bits is the order of the reasons */
enum { NU_CARGA = 1, NU_MUERTO = 2, NU_VIDEO = 4, NU_ESCENA = 8, NU_QUIETO = 16 /* the game has taken his hands: no actions, or no steps */, NU_MISION = 32 /* the mission doesn't allow this one */, NU_LENTO = 64 /* the mission makes him walk slower than this needs */, NU_PELEA = 128, NU_OFRECE = 256 /* the game has something for that button, here */, NU_TIMON = 512, NU_MENU = 1024, NU_VUELVE = 2048 /* his hands have just come back */, NU_DUDA = 4096, NU_MAR = 8192 /* his hands are on their way to the helm, or have just left it */, NU_SEGURO = 16384 /* the player asked for the original game */, NU_N = 15 };
typedef struct { unsigned hay; /* NU_ bits */ unsigned deja; /* what the game allows, one bit for each thing, as the mod numbers them */ int paso; /* the fastest he may go, -1 not known */ int sabe; /* 1: deja and paso were read; 0: this game can't be asked; -1: it could, and now it doesn't answer */ } NuFoto;
typedef struct { unsigned nunca; unsigned pide; int paso; unsigned tras; /* ms free before it comes back */ } NuRegla;
typedef struct { unsigned por; NuT t, libre; } NuEstado;
/* the first reason, or 0. cuales: the reasons that are switched on */
static unsigned nuMotivo(const NuRegla *r, const NuFoto *f, unsigned cuales) { unsigned m = f->hay & r->nunca; int i; if (r->pide || r->paso) { if (f->sabe > 0) { if (r->pide & ~f->deja) m |= NU_MISION; if (f->paso >= 0 && f->paso < r->paso) m |= NU_LENTO; } else if (f->sabe < 0) m |= NU_DUDA; } m &= cuales; for (i = 0; i < NU_N; i++) if (m >> i & 1) return 1u << i; return 0; }
/* the same, with its memory: it goes at once and comes back after a while free. 1: something changed */
static int nuSigue(NuEstado *e, unsigned m, unsigned tras, NuT t) { unsigned era = e->por; if (m) { e->por = m; e->libre = 0; } else if (e->por) { if (!e->libre) e->libre = t; if (t - e->libre >= tras) { e->por = 0; e->libre = 0; } } if (e->por != era) { if (!era || !e->por) e->t = t; return 1; } return 0; }
/* The last things that happened, in a ring: it never grows, and only holds numbers of ours, never what was typed */
#define NU_DIARIO 96
typedef struct { NuT t; unsigned char clase, que; unsigned por; int a; } NuApunte; enum { NU_A_PARA = 1, NU_A_SIGUE, NU_A_CONTEXTO, NU_A_BOTON, NU_A_ESCENA, NU_A_ARMA, NU_A_ROPA, NU_A_RECUPERA, NU_A_CAPTURA, NU_A_MAPA };
typedef struct { NuApunte a[NU_DIARIO]; unsigned n; } NuDiario;
static void nuApunta(NuDiario *d, int clase, int que, unsigned por, int a, NuT t) { NuApunte *p = &d->a[d->n % NU_DIARIO]; p->t = t; p->clase = (unsigned char)clase; p->que = (unsigned char)que; p->por = por; p->a = a; d->n++; }
/* k: 0 the last one. 0 when there are no more */
static const NuApunte *nuVe(const NuDiario *d, unsigned k) { return k < d->n && k < NU_DIARIO ? &d->a[(d->n - 1 - k) % NU_DIARIO] : 0; }
/* A button that the mod holds back for a moment to see what it was. Whatever it was, the game has to end up with a whole press: down and up. What is owed is one of these:
   nada, entrega (it is still down: from now on the game sees it) or repite (it is up already: a short press is given) */
enum { NU_NADA, NU_ENTREGA, NU_REPITE };
static int nuBoton(int tapado, int abajo, int manda) { return !tapado || !manda ? NU_NADA : abajo ? NU_ENTREGA : NU_REPITE; }
#endif
