/* gcc -w civil_prueba.c && ./a.out   Who is innocent, when he is left alone and the button that comes down a wall. SIMULATED: the rules, without the game */
#include <assert.h>
#include <string.h>
#include <stdio.h>
#define CI_SOLO
#include "gen/civil.h"
static CiQuien Q_(int mio, int marca, int pelea, int tipo, int contra) { CiQuien q = { 1, mio, marca, pelea, tipo, contra }; return q; }
#define ES(a, b, c, d, e, r) { CiQuien q = Q_(a, b, c, d, e); assert(ciQuien(&q) == r); }
int main(void) { int i, n, k, m;
  ES(0, 0, 0, -1, 0, 1) ES(0, 3, 0, -1, 0, 1) ES(0, -1, 0, -1, 0, 1) ES(0, 0, 0, 0, 0, 1) puts("ok a passer-by, a merchant, a worker: innocent");
  ES(0, 1, 0, -1, 1, 0) ES(0, 5, 0, -1, 0, 0) ES(0, 4, 0, -1, 0, 0) puts("ok marked as an enemy or a target: the original, whatever he wears");
  for (i = 2; i < 12; i++) ES(0, 0, 0, i, 0, 0) puts("ok a soldier's card, also in disguise and not marked yet: the original");
  ES(0, 0, 1, -1, 0, 0) puts("ok whoever fights him: the original"); ES(2, 0, 0, -1, 0, 0) ES(1, 0, 0, 4, 1, 1) puts("ok brought from the menu: enemies can be attacked, friends are left alone"); ES(0, 0, 0, -1, 1, 2) { CiQuien q = { 0 }; assert(!ciQuien(&q)); } puts("ok not sure; and nobody, or somebody dead, is nobody");
  for (k = 0; k < 3; k++) for (m = 0; m < 8; m++) assert(!ciDecide(CI_JUEGO, k, m & 1, m >> 1 & 1, m >> 2)); for (n = 0; n < CI_N; n++) for (m = 0; m < 8; m++) assert(!ciDecide(n, 0, m & 1, m >> 1 & 1, m >> 2)); puts("ok as in the game nothing is stopped, and nobody else is at any level");
  assert(ciDecide(CI_TREPA, 1, 1, 0, 0) && !ciDecide(CI_TREPA, 1, 0, 0, 0)); assert(ciDecide(CI_LISTA, 1, 0, 0, 0) && ciDecide(CI_LISTA, 1, 1, 0, 1) && !ciDecide(CI_LISTA, 1, 0, 1, 0)); assert(ciDecide(CI_TODO, 1, 0, 1, 1)); puts("ok each level does what it says");
  assert(!ciDecide(CI_LISTA, 2, 1, 0, 0) && ciDecide(CI_TODO, 2, 0, 0, 0) && !ciDecide(CI_TODO, 2, 0, 0, 1)); puts("ok not sure: only with everything on, and never with the goal of a mission close");
#define B(b, t, s, c) ciBoton(&x, CI_LISTA, b, t, s, c)
  { CiBoton x = { 0 }; for (i = 0; i < 50; i++) assert(!B(1, 1, 0, 0)); for (i = 0; i < 200; i++) assert(B(1, 0, 1, 0)); assert(!B(0, 0, 1, 0)); assert(!B(1, 0, 1, 0)); puts("ok held all the way down: the game sees it while he climbs down, not after landing; pressed again it is the game's"); }
  { CiBoton x = { 0 }; B(1, 0, 0, 0); B(1, 1, 0, 0); assert(!B(1, 1, 0, 0)); assert(B(1, 0, 1, 0)); assert(!B(1, 0, 1, 1)); puts("ok an enemy close, a fight or something to do there: it is given back at once"); }
  { CiBoton x = { 0 }; for (i = 0; i < 100; i++) assert(!B(1, 0, 1, 0)); puts("ok pressed on the ground: nothing is held back"); } { CiBoton x = { 0 }; for (i = 0; i < 100; i++) assert(!ciBoton(&x, 0, 1, i < 50, i >= 50, 0)); puts("ok as in the game: the button is not touched"); }
  { static const int SI[] = { 0xa, 0x268000a, 0x268800a, 0x12 }, NO[] = { 0, 2, 0x9a, 0x89a, 0x1a, 0x22, 0x43, 0xb, 0x13, 0x92 }; for (i = 0; i < 4; i++) assert(ciClase(SI[i])); for (i = 0; i < 10; i++) assert(!ciClase(NO[i])); puts("ok the kinds seen in his game: soldiers and the people of the town; ships and the rest are not ours"); }
  { CiQuien q = Q_(0, 3, ciPelea(0x12, 1), 0, 0); assert(ciQuien(&q) == 1); assert(ciDecide(CI_TODO, ciQuien(&q), 0, 0, 0) && ciDecide(CI_LISTA, ciQuien(&q), 0, 0, 0)); q = Q_(0, 1, ciPelea(0x12, 1), 0, 1); assert(!ciQuien(&q)); q = Q_(0, 0, ciPelea(0x268000a, 1), 0, 0); assert(!ciQuien(&q)); puts("ok what the log of 11:40 said of the people of the town (mark 3, soldier 0, against 0, fights 1): innocent; with a mark, the original"); }
  ES(1, 2, 1, 8, 0, 1) ES(2, 2, 1, 8, 0, 0) puts("ok his own people stay safe from him while they fight too (the log of 11:57)");
  ES(0, 4, 0, 0, 0, 2) ES(0, 4, 1, 2, 1, 0) ES(0, 5, 0, 0, 0, 0) puts("ok mark 4 on somebody of the town: not sure, so only Full leaves him alone; a soldier or a target with it, the original");
  return 0; }
