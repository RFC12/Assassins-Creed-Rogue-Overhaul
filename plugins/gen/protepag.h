/* Two pages of the menu: what the protection looks at (proteccion.h) and how the map is seen. The map is drawn by the HUD plugin (fondo.c), which reads its ini every moment: here only the numbers are written */
#define PRINFO 42
static Op PROTE[] = { { N_PRA, D_PRA, PRINFO, SINJUEGO }, { N_PR0, D_PR0, CONF, SINJUEGO, 0, 0, 0, 2, 1 }, { N_PR1, D_PR1, CONF, SINJUEGO, 1, 0, 0, 2, 1 }, { N_PR2, D_PR2, CONF, SINJUEGO, 2, 0, 0, 2, 1 }, { N_PR3, D_PR3, CONF, SINJUEGO, 3, 0, 0, 2, 1 }, { N_PR4, D_PR4, CONF, SINJUEGO, 4, 0, 0, 2, 1 }, { N_PR5, D_PR5, CONF, SINJUEGO, 5, 0, 0, 2, 1 }, { N_PR6, D_PR6, CONF, SINJUEGO, 6, 0, 0, 2, 1 }, { N_PR7, D_PR7, CONF, SINJUEGO, 7, 0, 0, 2, 1 } };
/* who is left alone (civil.h), and how to go back to the game as it came */
static Op JUGA[] = { { N_CIV, D_CIV, CONF, SINJUEGO, 0, 0, 0, CI_N, CI_LISTA }, { N_CIA, D_CIA, CONF, SINJUEGO, 1, 0, 0, 2, 0 }, { N_AGPA, D_AGPA, TOMA, SINJUEGO, 10 }, { N_AGKE, D_AGKE, TOMA, SINJUEGO, 9 }, { N_AGMA, D_AGMA, CONF, SINJUEGO, 0, 0, 0, 2, 0 } };
#define ESJUGA(o) ((o) == JUGA || (o) == JUGA + 1)
static Op COMPA[] = { { N_REC, D_REC, ACC, SINJUEGO, 0, "@recupera" }, { N_SEG, D_SEG, CONF, SINJUEGO, 0, 0, 0, 2, 0 } };
#define OPSEG (&COMPA[1])
static const wchar_t *jugaV(const Op *o, int mi) { return o == JUGA ? (o->val == 0 ? V_CI0 : o->val == 1 ? V_CI1 : o->val == 2 ? V_CI2 : V_CI3)[mi] : (o->val ? U_ON : U_OFF)[mi]; }
static int jugaPon(const Op *o, const wchar_t *f) { wchar_t z[8]; wsprintfW(z, L"%d", o->val); if (o == JUGA) InterlockedExchange(&ciV, o->val); else if (o == OPSEG) InterlockedExchange(&proSeguro, o->val); else InterlockedExchange(&ciAviso, o->val); return WritePrivateProfileStringW(L"Protection", o == JUGA ? L"Civilians" : o == OPSEG ? L"CampaignSafe" : L"CiviliansNotice", z, f) != 0; }
#define ESPROTE(o) ((o) > PROTE && (o) < PROTE + sizeof PROTE / sizeof *PROTE)
static const wchar_t *const PV_K[PV_N] = { L"Missions", L"Scenes", L"Fights", L"GiveBack", L"Offers", L"Weapons", L"Clothes", L"Diary" };
static void proLeeIni(const wchar_t *f) { int i; for (i = 0; i < PV_N; i++) { int v = GetPrivateProfileIntW(L"Protection", PV_K[i], 1, f) != 0; PROTE[i + 1].val = v; InterlockedExchange(&proV[i], v); } ciLee(f); JUGA[0].val = ciV; JUGA[1].val = ciAviso; OPSEG->val = proSeguro = GetPrivateProfileIntW(L"Protection", L"CampaignSafe", 0, f) != 0; }
static int protePon(const Op *o, const wchar_t *f) { InterlockedExchange(&proV[o->t], o->val); return WritePrivateProfileStringW(L"Protection", PV_K[o->t], o->val ? L"1" : L"0", f) != 0; }
/* what is going on, in a few words */
static const wchar_t *proAhora(int mi) { unsigned h = proF.hay, m = 0; int i; if (proOriginal()) return N_SEG[mi]; if (!proT || GetTickCount64() - proT > 2000) return L"-"; for (i = 0; i < PR_N; i++) m |= (unsigned)proNo[i]; if (h & (NU_ESCENA | NU_VIDEO)) return U_PRAE[mi]; if (h & NU_PELEA) return U_PRAP[mi]; if (m & (NU_QUIETO | NU_MISION | NU_LENTO | NU_DUDA)) return U_PRAM[mi]; if (h & (NU_VUELVE | NU_CARGA | NU_MUERTO)) return U_PRAV[mi]; return U_PRA0[mi]; }

static const int MP_V[5] = { 0, 25, 50, 75, 100 };
static Op MAPAP[] = { { N_MPF, D_MPF, CONF, SINJUEGO, 0, 0, 0, 5, 2 }, { N_MPZ, D_AGSU, CONF, SINJUEGO, 0, 0, AG_PC, 5, 4 }, { N_MPO, D_AGSU, CONF, SINJUEGO, 0, 0, AG_PC, 5, 3 }, { N_MPD, D_AGSU, CONF, SINJUEGO, 0, 0, AG_PC, 5, 1 } };
#define ESMAPAP(o) ((o) >= MAPAP && (o) < MAPAP + sizeof MAPAP / sizeof *MAPAP)
static const wchar_t *const MP_K[4] = { L"MapProfile", L"MapZones", L"MapOutlines", L"MapDarken" };
static const wchar_t *mapaV(const Op *o, int mi) { static const wchar_t *const *const P[5] = { V_MP0, V_MP1, V_MP2, V_MP3, V_AG4 }; return o == MAPAP ? P[o->val % 5][mi] : o->lista[o->val % 5]; }
static void mapaLee(const wchar_t *f) { int i, j, v, m, de[4] = { 2, 4, 3, 1 }; v = GetPrivateProfileIntW(L"HUD", MP_K[0], 2, f); MAPAP[0].val = !(GetPrivateProfileIntW(L"HUD", L"ChartMinimap", 2, f) & 3) ? 0 : v < 1 || v > 4 ? 2 : v; for (i = 1; i < 4; i++) { v = GetPrivateProfileIntW(L"HUD", MP_K[i], MP_V[de[i]], f); for (m = 1000, j = 0; j < 5; j++) if (abs(v - MP_V[j]) < m) { m = abs(v - MP_V[j]); MAPAP[i].val = j; } } }
/* the game's own map is ChartMinimap = 0, as it always was; which of the three it had before is kept, to come back to it */
static int mapaPon(const Op *o, const wchar_t *f) { int i = (int)(o - MAPAP), r, e = GetPrivateProfileIntW(L"HUD", L"ChartMinimap", 2, f) & 3; wchar_t z[16]; if (i) { wsprintfW(z, L" %d", MP_V[o->val]); r = WritePrivateProfileStringW(L"HUD", MP_K[i], z, f) != 0; if (MAPAP[0].val == 4) return r; MAPAP[0].val = 4; } else r = 1;
  if (!MAPAP[0].val) { if (e) { wsprintfW(z, L" %d", e); r &= WritePrivateProfileStringW(L"HUD", L"MapStyle", z, f) != 0; } return r & (WritePrivateProfileStringW(L"HUD", L"ChartMinimap", L" 0", f) != 0); }
  if (!e) { e = GetPrivateProfileIntW(L"HUD", L"MapStyle", 2, f); if (e < 1 || e > 3) e = 2; wsprintfW(z, L" %d", e); r &= WritePrivateProfileStringW(L"HUD", L"ChartMinimap", z, f) != 0; } wsprintfW(z, L" %d", MAPAP[0].val); return r & (WritePrivateProfileStringW(L"HUD", MP_K[0], z, f) != 0); }
