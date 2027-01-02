static int campaignMode; static int tarde=1, falta_, tardando, tardeN; static unsigned menuW, menuH; /* the menu picture again, on top of what the game does to its own image */
/* Animated menu background for Assassin's Creed Rogue, PC (MIT, RFC12).
 * Replaces the backdrop of the menus with your own picture, animated live: camera sway with depth, waving cloth, fog and snow.
 * Also: red emblem on the title screen, white outlines instead of blue, solid tiles and a new Story tile. Never touches gameplay.
 * Memory only. The picture is AC-Rogue-Menu-Background.png or .jpg, next to this file; without a picture nothing changes. */
#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <d3d11.h>
#include <stdio.h>
#include <share.h>
#include <stdint.h>
#include <math.h>
#ifndef VERSION_RO
#define VERSION_RO "2.12.1-r38"
#endif
#include "sombra.h"
#include "iconos.h"
static const GUID HUELLA = {0x7c1f0d52, 0x3a11, 0x4b7e, {0x9a, 0x44, 0x12, 0x52, 0x46, 0x43, 0x31, 0x32}};
typedef ID3D11DeviceContext C; typedef uint32_t u32; typedef uint8_t u8;
typedef HRESULT (STDMETHODCALLTYPE *FPS)(ID3D11Device *, const void *, SIZE_T, ID3D11ClassLinkage *, ID3D11PixelShader **);
typedef void (STDMETHODCALLTYPE *FSET)(C *, ID3D11PixelShader *, ID3D11ClassInstance *const *, UINT);
typedef void (STDMETHODCALLTYPE *FDI)(C *, UINT, UINT, INT); typedef void (STDMETHODCALLTYPE *FD)(C *, UINT, UINT);
typedef void (STDMETHODCALLTYPE *FDII)(C *, UINT, UINT, UINT, INT, UINT); typedef void (STDMETHODCALLTYPE *FDN)(C *, UINT, UINT, UINT, UINT);
typedef HRESULT (WINAPI *Dev)(IDXGIAdapter *, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL *, UINT, UINT, ID3D11Device **, D3D_FEATURE_LEVEL *, ID3D11DeviceContext **);
typedef HRESULT (WINAPI *Comp)(LPCVOID, SIZE_T, LPCSTR, const void *, void *, LPCSTR, LPCSTR, UINT, UINT, ID3D10Blob **, ID3D10Blob **);
/* What the game calls on a drawing channel goes through a table. Windows keeps that table inside each channel and writes it again while the game draws, so changing it there does not last (it only
 * did with something like ReShade in between). A table of our own goes in front: five calls are looked at, and all of them end in whatever the original table says at that moment */
#define NSL 200
#define NUESTRA ((void *)0x524f7461626c6132ull)
extern char pasa_[]; __asm__(".text\n.set pasa_i, 0\n.balign 16\n.globl pasa_\npasa_:\n.rept 200\n.balign 16\nmov (%rcx), %rax\nmov -8(%rax), %rax\njmp *(pasa_i * 8)(%rax)\n.set pasa_i, pasa_i + 1\n.endr\n.balign 16\n");
#define TAB(c) (*(void ***)(c))
#define ES(c) (TAB(c)[-2] == NUESTRA)
#define ORI(c, m) ((__typeof__(((ID3D11DeviceContextVtbl *)0)->m))((void **)TAB(c)[-1])[offsetof(ID3D11DeviceContextVtbl, m) / sizeof(void *)])
static volatile LONG nT; static __thread int dentro; static C *delante_;
static void **gameTable;
/* Recover only the exact original context. Leave foreign overlays alone.
   The game context is retained while the worker is running. */
static int restoreTable(C *ctx, void **ours) {
  if (!ctx || !ours || ours[-2] != NUESTRA || !ours[-1]) return 0;
  return InterlockedCompareExchangePointer((void *volatile *)ctx, ours, ours[-1]) == ours[-1];
}
 static int porIAT;
static struct { void **v; FPS ps; int vale; } DV[4]; static int nDV; typedef HRESULT (STDMETHODCALLTYPE *FDC)(ID3D11Device *, UINT, C **); static FDC vDC[4]; static volatile LONG creados, delJuego, sabidas, vistoMapa; static Dev oCrea; static const char *porque = ""; static wchar_t base[MAX_PATH], ini[MAX_PATH]; static CRITICAL_SECTION cs;
static int medir; static u32 cambia[8], quita[16]; static int nC, nQ, activo = 1, volcado, estado; static LONG quedan, total; static float P[8] = {.62f, 1, 1, 1, 1, .18f, 0, 0}; static DWORD leido; static LARGE_INTEGER f0, fq;
static __thread struct { C *c; u32 h; ID3D11PixelShader *p; } act;
enum { COMPONE = 0x5d4e56a2, FONDO = 0x25c38352, NUBES = 0x5a5c8e8a, EMBLEMA = 0xcb4db5b4, MALLA = 0xbe3a929f, PIEZA = 0xddbfae4e, TEXTO = 0xcaba7d5c, FACETA = 0x8aa43978, COMPONE2 = 0x8ffd59e5, REJILLA = 0x1893bccb, MAPA = 0xeb44f6e8, FORMAS = 0x82421735, TRAZOS = 0x15465ea2, LUZ = 0x3e56ae1b, HALO = 0xf69d99a1, SIMBOLO = 0x682eceec, PASEO = 0xc359eb8b, PASEO2 = 0x7baaccc3, AGUILA1 = 0xefa5746a /* Eagle Vision: takes the colour away from what is not marked */, AGUILA2 = 0xf3d7e98d /* and its tint and dark edges */ };
static volatile int pasea, cargando, mapaVe, mapaAntes; /* the big map was on screen in the last frame */
static struct { LONG n, ui, tarjeta; int vio, menu, escena, hay, cuerpo, luz, carga; } M; static float O[10] = {1, 1, 1, 1, 1, 1, 1, 1, .75f, .25f} /* 7..9: the zones of the map, their edge, and how much darker the rest */; static int granMapa, rojo; static int pausa; static float sinImagen, com; /* com: menus without the story tile (communicator, options, saves) get a calmer picture and solid panels */ static float Bot = 1, Pun = 1;
static void di(const char *f, ...) { static FILE *h; EnterCriticalSection(&cs); /* abierto */ int nuevo = !h; if (!h) { wchar_t p[MAX_PATH]; swprintf(p, MAX_PATH, L"%ls.log", base); h = _wfsopen(p, L"a", _SH_DENYNO); } if (h && nuevo) fprintf(h, "Rogue Overhaul " VERSION_RO ", map and menus\n"); if (h) { va_list a; va_start(a, f); vfprintf(h, f, a); va_end(a); fputc('\n', h); static DWORD u; DWORD t = GetTickCount(); if (quedan <= 0 || t != u) fflush(h); u = t; } LeaveCriticalSection(&cs); }
static float num2(const wchar_t *z, const wchar_t *k, float d) { wchar_t t[32]; GetPrivateProfileStringW(z, k, L"", t, 32, ini); return *t ? (float)_wtof(t) : d; }
#define num(k, d) num2(L"Background", k, d)
static float encaje;
/* Eagle Vision, the ways of seeing it. 0: as the game. least colour, dark edges, tint, bending, brightness, contrast, marks */
static volatile int agModo, agModoN; static float AG[28] = {0, 1, 1, 1, 0, 1, 1}, agN[28]; static const float AGM[4][7] = {{0, 1, 1, 1, 0, 1, 1}, {1, .35f, 0, 0, 0, 1, 1}, {1, 0, 0, 0, 0, 1, 1}, {0, .25f, .25f, 0, .03f, 1.35f, 1.5f}};
static void leeAguila(void) { int k = GetPrivateProfileIntW(L"EagleVision", L"Mode", 0, ini), i; if (k < 0 || k > 4) k = 0; if (k < 4) for (i = 0; i < 7; i++) agN[i] = AGM[k][i]; else { static const wchar_t *const K[7] = {L"Colour", L"DarkEdges", L"Tint", L"Bending", L"Brightness", L"Contrast", L"Marks"}; static const float D[7] = {1, .35f, 0, 0, 0, 1, 1}, a[7] = {0, 0, 0, 0, -.3f, .5f, .5f}, b[7] = {1, 1, 1, 1, .3f, 2, 2}; for (i = 0; i < 7; i++) { float v = num2(L"EagleVision", K[i], D[i]); agN[i] = v >= a[i] && v <= b[i] ? v : D[i]; } }
  { static const float K[9][3] = {{0}, {1, .10f, .07f}, {1, .42f, .04f}, {1, .85f, .10f}, {.15f, 1, .25f}, {.10f, .95f, 1}, {.12f, .30f, 1}, {.72f, .20f, 1}, {1, 1, 1}}; static const wchar_t *const Q[3] = {L"Enemies", L"Allies", L"Targets"}; int c; for (i = 0; i < 3; i++) { c = GetPrivateProfileIntW(L"EagleVision", Q[i], 0, ini); if (c < 1 || c > 8) c = 0; memcpy(agN + 8 + i * 4, K[c], 12); agN[11 + i * 4] = c != 0; if (c) k |= 8; } }
  /* clearer marks: redness, strength, inside, glow, width of the edge. 0 as the game, 1 balanced, 2 little, 3 as a film, 4 strong, 5 yours */
  { static const float C[5][5] = {{1, 1, 1, 1, 3}, {.65f, .80f, .50f, .45f, 3}, {.55f, .65f, .18f, .25f, 2}, {.45f, .70f, .55f, .35f, 4}, {1, 1, .30f, .60f, 4}}; static const wchar_t *const Q[5] = {L"ClarityRed", L"ClarityStrength", L"ClarityInside", L"ClarityGlow", L"ClarityEdge"}; static const float a[5] = {0, .2f, 0, 0, 1}, b[5] = {1, 1, 1, 1, 8}; int c = GetPrivateProfileIntW(L"EagleVision", L"Clarity", 0, ini); if (c < 0 || c > 5) c = 0; for (i = 0; i < 5; i++) { float v = c < 5 ? C[c][i] : num2(L"EagleVision", Q[i], C[1][i]); agN[20 + i] = v >= a[i] && v <= b[i] ? v : C[1][i]; } agN[25] = agN[26] = 0; agN[27] = c != 0; if (c) k |= 16; }
  agModoN = k; }
static int lista(const wchar_t *k, u32 *o, int m) { wchar_t t[256]; int n = 0; GetPrivateProfileStringW(L"Game", k, L"", t, 256, ini); for (wchar_t *p = t; *p && n < m;) { wchar_t *e; u32 v = wcstoul(p, &e, 16); if (e == p) { p++; continue; } o[n++] = v; p = e; } return n; }
/* [HUD] MapProfile: 1 as it was up to dev.005, 2 improved, 3 high contrast, 4 his own (MapZones, MapOutlines, MapDarken, in hundredths). The game's own map is ChartMinimap = 0 */
static void leeMapa(void) { static const float T[4][3] = {{0, 0, 0}, {1, .75f, .25f}, {2, 1, .6f}, {0}}; static int un = -1; int k = GetPrivateProfileIntW(L"HUD", L"MapProfile", 2, ini), i; float v[3]; if (k < 1 || k > 4) k = 2; if (k < 4) memcpy(v, T[k - 1], 12); else { v[0] = num2(L"HUD", L"MapZones", 100) / 100; v[1] = num2(L"HUD", L"MapOutlines", 75) / 100; v[2] = num2(L"HUD", L"MapDarken", 25) / 100; for (i = 0; i < 3; i++) if (!(v[i] >= 0 && v[i] <= 1)) v[i] = T[1][i]; } memcpy(O + 7, v, 12); if (k != un) { un = k; di("map: profile %d, zones %.2f, edges %.2f, rest darker %.2f", k, v[0], v[1], v[2]); } }
static void lee(void) {
  DWORD t = GetTickCount(); if (t - leido < 700) return; leido = t; activo = GetPrivateProfileIntW(L"Background", L"Enabled", 1, ini); P[0] = num(L"Brightness", .62f); P[1] = num(L"Motion", 1); P[2] = num(L"Snow", 1); P[3] = num(L"Fog", 1); P[4] = num(L"Cloth", 1); P[5] = num(L"FocusY", .18f); P[6] = num(L"Gamma", 1); encaje = num(L"Fit", 0); encaje = encaje > 1.5f ? 2 : encaje > .5f ? 1 : 0; O[0] = num2(L"Menu", L"SolidTiles", 1); O[1] = num2(L"Menu", L"WhiteOutlines", 1); O[2] = num2(L"Menu", L"StoryPicture", 1); O[3] = num2(L"Menu", L"RedEmblem", 1); O[4] = num2(L"Menu", L"PauseMenu", 1); O[5] = num2(L"HUD", L"ChartMinimap", 2); O[6] = num2(L"HUD", L"Colours", 1); leeMapa(); tarde = num2(L"Menu", L"CleanBackground", 1) > 0; Bot = num2(L"Menu", L"Buttons", 1); Pun = num2(L"Menu", L"TemplarPointer", 1); leeAguila(); if (agModoN != agModo || memcmp(AG, agN, sizeof AG)) { memcpy(AG, agN, sizeof AG); if (agModo != agModoN) di("Eagle Vision: way %d", agModoN); agModo = agModoN; }
  medir = GetPrivateProfileIntW(L"Game", L"Stats", 0, ini); nQ = lista(L"Hide", quita, 16); nC = lista(L"Replace", cambia, 8); int v = GetPrivateProfileIntW(L"Game", L"Dump", 0, ini); if (v != volcado) { volcado = v; if (v) { total = 0; quedan = 2600; } }
}
/* ---- recursos propios ---- */
static ID3D11ShaderResourceView *img; static ID3D11VertexShader *vs; static ID3D11PixelShader *ps; static ID3D11SamplerState *mu; static ID3D11Buffer *cb; static ID3D11BlendState *bl; static ID3D11DepthStencilState *ds; static ID3D11RasterizerState *ra; static float ia = 1.7778f; static ID3D11Texture2D *tx; static int mips; static ID3D11Texture2D *tx2; static ID3D11ShaderResourceView *img2; static ID3D11PixelShader *uP, *uQ, *uR, *uX, *uN, *uE, *uK, *uY, *uA, *uM, *uH, *uJ, *uC, *uD, *uL, *uB; static ID3D11ShaderResourceView *ico, *icoB; static ID3D11GeometryShader *uO, *uW, *uCo, *uCd; static ID3D11PixelShader *uDs; static ULONGLONG tMapa; static ID3D11Buffer *cu, *cu2, *cp;
typedef struct { UINT v; void *a, *b; BOOL c, d; } GSI; typedef struct { UINT w, h; INT s, f; void *p; UINT_PTR r; } BD;
static u32 *abre(const wchar_t *suf, int *w, int *h) {
  HMODULE g = LoadLibraryW(L"gdiplus.dll"); if (!g) return NULL;
#define F(n, ...) int (WINAPI *n)(__VA_ARGS__) = (void *)GetProcAddress(g, #n)
  F(GdiplusStartup, ULONG_PTR *, GSI *, void *); F(GdipCreateBitmapFromFile, const wchar_t *, void **); F(GdipGetImageWidth, void *, UINT *); F(GdipGetImageHeight, void *, UINT *); F(GdipBitmapLockBits, void *, const INT *, UINT, INT, BD *); F(GdipBitmapUnlockBits, void *, BD *); F(GdipDisposeImage, void *);
  ULONG_PTR k; GSI s = {1, 0, 0, 0, 0}; if (GdiplusStartup(&k, &s, NULL)) return NULL; void *b = NULL; const wchar_t *E[] = {L"png", L"jpg", L"jpeg", L"bmp"}; wchar_t p[MAX_PATH];
  { wchar_t q[200], *e; GetPrivateProfileStringW(L"Background", *suf ? L"Story" : L"Picture", L"", q, 200, ini); /* the one chosen in the launcher, always inside this folder */
    if (*q) { swprintf(p, MAX_PATH, L"%ls", base); e = wcsrchr(p, L'\\'); if (e && !wcsstr(q, L"..") && !wcschr(q, L':') && wcslen(q) + (e - p) + 2 < MAX_PATH) { wcscpy(e + 1, q); if (GdipCreateBitmapFromFile(p, &b)) b = NULL; } if (b) { UINT X = 0, Y = 0; GdipGetImageWidth(b, &X); GdipGetImageHeight(b, &Y); if (!X || !Y || X > 8192 || Y > 8192) { GdipDisposeImage(b); b = NULL; } } if (!b) di("the chosen picture could not be opened, the usual one instead: %ls", q); } }
  for (int i = 0; i < 4 && !b; i++) { swprintf(p, MAX_PATH, L"%ls%ls.%ls", base, suf, E[i]); if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES && GdipCreateBitmapFromFile(p, &b)) b = NULL; } if (!b) return NULL;
  UINT W, H; GdipGetImageWidth(b, &W); GdipGetImageHeight(b, &H); BD d; INT r[4] = {0, 0, (INT)W, (INT)H}; u32 *o = NULL; if (W <= 8192 && H <= 8192 && !GdipBitmapLockBits(b, r, 1, 0x26200A, &d)) { o = malloc((size_t)W * H * 4); for (UINT y = 0; o && y < H; y++) memcpy(o + (size_t)y * W, (u8 *)d.p + (ptrdiff_t)y * d.s, W * 4); GdipBitmapUnlockBits(b, &d); } GdipDisposeImage(b); *w = W; *h = H; if (o) { wchar_t *e_ = wcsstr(p, L"\\plugins\\"); di("%s file: %ls, %ux%u", *suf ? "story" : "menu", e_ ? e_ + 9 : p, W, H); } return o;
}
static ID3D10Blob *compila(const char *z, SIZE_T zn, const char *e, const char *t) { static Comp c; if (!c) { HMODULE m = LoadLibraryW(L"d3dcompiler_47.dll"); if (!m) m = LoadLibraryW(L"D3DCOMPILER_43.dll"); /* the game itself needs this one */ c = m ? (Comp)(void *)GetProcAddress(m, "D3DCompile") : NULL; } if (!c) { porque = "d3dcompiler_47.dll is missing"; di("d3dcompiler_47.dll missing"); return NULL; } ID3D10Blob *b = NULL, *x = NULL; if (FAILED(c(z, zn, "f", NULL, NULL, e, t, 1 << 15, 0, &b, &x))) { di("shader %s: %s", e, x ? (char *)ID3D10Blob_GetBufferPointer(x) : "?"); return NULL; } return b; }
static ID3D10Blob *bAg[2]; static ID3D11PixelShader *uAg[2]; static ID3D11Buffer *cAg;
static u8 *fuente, *fuente2; static int iw, ih, iw2, ih2; static ID3D10Blob *bv, *bp, *bu[21];
static int textura(ID3D11Device *d, int w, int h, ID3D11Texture2D **o, ID3D11ShaderResourceView **v) { D3D11_TEXTURE2D_DESC t = {w, h, 0, 1, DXGI_FORMAT_B8G8R8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, D3D11_RESOURCE_MISC_GENERATE_MIPS}; return SUCCEEDED(ID3D11Device_CreateTexture2D(d, &t, NULL, o)) && SUCCEEDED(ID3D11Device_CreateShaderResourceView(d, (ID3D11Resource *)*o, NULL, v)); }
static int prepara(ID3D11Device *d) {
  if (!textura(d, iw, ih, &tx, &img)) return 0; if (fuente2 && !textura(d, iw2, ih2, &tx2, &img2)) img2 = NULL;
  ID3D11PixelShader **U[18] = {&uP, &uQ, &uR, &uX, &uN, &uE, &uK, &uY, NULL, &uA, NULL, &uM, &uH, &uJ, &uC, &uD, &uL, &uB}; for (int i = 0; i < 18; i++) if (U[i] && bu[i]) ID3D11Device_CreatePixelShader(d, ID3D10Blob_GetBufferPointer(bu[i]), ID3D10Blob_GetBufferSize(bu[i]), NULL, U[i]); if (bu[8]) ID3D11Device_CreateGeometryShader(d, ID3D10Blob_GetBufferPointer(bu[8]), ID3D10Blob_GetBufferSize(bu[8]), NULL, &uO); if (bu[10]) ID3D11Device_CreateGeometryShader(d, ID3D10Blob_GetBufferPointer(bu[10]), ID3D10Blob_GetBufferSize(bu[10]), NULL, &uW); if (bu[18]) ID3D11Device_CreateGeometryShader(d, ID3D10Blob_GetBufferPointer(bu[18]), ID3D10Blob_GetBufferSize(bu[18]), NULL, &uCo); if (bu[19]) ID3D11Device_CreateGeometryShader(d, ID3D10Blob_GetBufferPointer(bu[19]), ID3D10Blob_GetBufferSize(bu[19]), NULL, &uCd); if (bu[20]) ID3D11Device_CreatePixelShader(d, ID3D10Blob_GetBufferPointer(bu[20]), ID3D10Blob_GetBufferSize(bu[20]), NULL, &uDs);
  ID3D11Device_CreateVertexShader(d, ID3D10Blob_GetBufferPointer(bv), ID3D10Blob_GetBufferSize(bv), NULL, &vs); ID3D11Device_CreatePixelShader(d, ID3D10Blob_GetBufferPointer(bp), ID3D10Blob_GetBufferSize(bp), NULL, &ps);
  for (int v = 0; v < 2; v++) { /* which colour each picture of the icon sheets gets */ const u8 *I = v ? ICO2 : ICO; unsigned nI = v ? sizeof ICO2 : sizeof ICO; u8 *z = calloc(1, 65536); int p = 0; for (unsigned i = 0; z && i + 1 < nI; i += 2) for (int j = 0; j < I[i + 1] && p < 65536; j++) z[p++] = I[i]; D3D11_TEXTURE2D_DESC t = {256, 256, 1, 1, DXGI_FORMAT_R8_UNORM, {1, 0}, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, 0}; D3D11_SUBRESOURCE_DATA q = {z, 256, 0}; ID3D11Texture2D *o = NULL; if (z && SUCCEEDED(ID3D11Device_CreateTexture2D(d, &t, &q, &o))) { ID3D11Device_CreateShaderResourceView(d, (ID3D11Resource *)o, NULL, v ? &icoB : &ico); ID3D11Texture2D_Release(o); } free(z); }
  D3D11_SAMPLER_DESC s = {D3D11_FILTER_ANISOTROPIC, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP, 0, 8, D3D11_COMPARISON_NEVER, {0}, 0, D3D11_FLOAT32_MAX}; ID3D11Device_CreateSamplerState(d, &s, &mu);
  D3D11_BUFFER_DESC b = {64, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; b.ByteWidth = 80; ID3D11Device_CreateBuffer(d, &b, NULL, &cb); b.ByteWidth = 64; ID3D11Device_CreateBuffer(d, &b, NULL, &cu); ID3D11Device_CreateBuffer(d, &b, NULL, &cu2); ID3D11Device_CreateBuffer(d, &b, NULL, &cp); D3D11_BLEND_DESC l = {0}; l.RenderTarget[0].RenderTargetWriteMask = 15; ID3D11Device_CreateBlendState(d, &l, &bl);
  D3D11_DEPTH_STENCIL_DESC z = {0}; ID3D11Device_CreateDepthStencilState(d, &z, &ds); D3D11_RASTERIZER_DESC r = {D3D11_FILL_SOLID, D3D11_CULL_NONE}; r.DepthClipEnable = FALSE; ID3D11Device_CreateRasterizerState(d, &r, &ra); ia = (float)iw / ih; return vs && ps && mu && cb && bl && ds && ra;
}
static void fijos(C *c, float W, float H) { LARGE_INTEGER n; D3D11_MAPPED_SUBRESOURCE mp; QueryPerformanceCounter(&n); if (H < 1) { W = 1920; H = 1080; }
  for (int i = 0; i < 2; i++) if (cu2 && SUCCEEDED(ID3D11DeviceContext_Map(c, (ID3D11Resource *)(i ? cu2 : cu), 0, D3D11_MAP_WRITE_DISCARD, 0, &mp))) { float v[16] = {(float)((double)(n.QuadPart - f0.QuadPart) / fq.QuadPart), pausa || M.menu == 2 ? O[0] * .6f : O[0] * (1 + 1.3f * com), O[1], O[2], H, W / H, Bot, (float)i, O[5], O[7], O[8], O[9], i ? 0 : (float)granMapa}; memcpy(mp.pData, v, 64); ID3D11DeviceContext_Unmap(c, (ID3D11Resource *)(i ? cu2 : cu), 0); } }
static int asegura(C *c) { if (!estado) { ID3D11Device *d; ID3D11DeviceContext_GetDevice(c, &d); EnterCriticalSection(&cs); int e = estado; LeaveCriticalSection(&cs); if (!e) { e = prepara(d) ? 1 : -1; estado = e; if (e > 0) { FILETIME c_, x_, n_; char z_[16]; if (GetProcessTimes(GetCurrentProcess(), &c_, &x_, &x_, &x_)) { GetSystemTimeAsFileTime(&n_); wsprintfA(z_, "%d", (int)((*(ULONGLONG *)&n_ - *(ULONGLONG *)&c_) / 10000)); SetEnvironmentVariableA("ROGUE_OVERHAUL_VISUAL", z_); } } di(e > 0 ? "picture %dx%d ready" : "could not create the picture", iw, ih); } if (!e || e == 1) { D3D11_VIEWPORT vp[16]; UINT nv = 16; ID3D11DeviceContext_RSGetViewports(c, &nv, vp); fijos(c, nv ? vp[0].Width : 0, nv ? vp[0].Height : 0); } ID3D11Device_Release(d); } return estado > 0; }
static int pinta(C *c) {
  if (!asegura(c)) return 0;
  if (!mips) { mips = 1; ID3D11DeviceContext_UpdateSubresource(c, (ID3D11Resource *)tx, 0, NULL, fuente, iw * 4, 0); ID3D11DeviceContext_GenerateMips(c, img); if (img2) { ID3D11DeviceContext_UpdateSubresource(c, (ID3D11Resource *)tx2, 0, NULL, fuente2, iw2 * 4, 0); ID3D11DeviceContext_GenerateMips(c, img2); } }
  D3D11_VIEWPORT vp[16]; UINT nv = 16; ID3D11DeviceContext_RSGetViewports(c, &nv, vp); ID3D11RenderTargetView *rt = NULL; ID3D11DeviceContext_OMGetRenderTargets(c, 1, &rt, NULL); if (!rt) return 0; D3D11_RENDER_TARGET_VIEW_DESC rd; ID3D11RenderTargetView_GetDesc(rt, &rd); int srgb = rd.Format == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB || rd.Format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB; ID3D11Resource *re; ID3D11RenderTargetView_GetResource(rt, &re); D3D11_TEXTURE2D_DESC td = {0}; ID3D11Texture2D *t2 = NULL; ID3D11Resource_QueryInterface(re, &IID_ID3D11Texture2D, (void **)&t2); if (t2) { ID3D11Texture2D_GetDesc(t2, &td); ID3D11Texture2D_Release(t2); } ID3D11Resource_Release(re); ID3D11RenderTargetView_Release(rt); if (!td.Width) return 0;
  if (tardando) { if (td.Width != menuW || td.Height != menuH || td.SampleDesc.Count != 1) return 0; if (!tardeN++) di("menu picture: over the effects of the game, %ux%u, format %u", td.Width, td.Height, rd.Format); } else if (!pausa) { menuW = td.Width; menuH = td.Height; }
  ID3D11VertexShader *ov; ID3D11PixelShader *op; ID3D11GeometryShader *og; ID3D11HullShader *oh; ID3D11DomainShader *od; ID3D11ShaderResourceView *os[3], *brillo; ID3D11SamplerState *om; ID3D11Buffer *oc; ID3D11BlendState *ob; float bf[4]; UINT sm, sr; ID3D11DepthStencilState *oz; ID3D11RasterizerState *orr; ID3D11InputLayout *ol; D3D11_PRIMITIVE_TOPOLOGY to; ID3D11ClassInstance *ci[1]; UINT q;
  q = 0; ID3D11DeviceContext_VSGetShader(c, &ov, NULL, &q); q = 0; ID3D11DeviceContext_PSGetShader(c, &op, NULL, &q); q = 0; ID3D11DeviceContext_GSGetShader(c, &og, NULL, &q); q = 0; ID3D11DeviceContext_HSGetShader(c, &oh, NULL, &q); q = 0; ID3D11DeviceContext_DSGetShader(c, &od, NULL, &q); (void)ci;
  ID3D11DeviceContext_PSGetShaderResources(c, 0, 3, os); ID3D11DeviceContext_PSGetShaderResources(c, 4, 1, &brillo); ID3D11DeviceContext_PSGetSamplers(c, 0, 1, &om); ID3D11DeviceContext_PSGetConstantBuffers(c, 0, 1, &oc); ID3D11DeviceContext_OMGetBlendState(c, &ob, bf, &sm); ID3D11DeviceContext_OMGetDepthStencilState(c, &oz, &sr); ID3D11DeviceContext_RSGetState(c, &orr); ID3D11DeviceContext_IAGetInputLayout(c, &ol); ID3D11DeviceContext_IAGetPrimitiveTopology(c, &to);
  LARGE_INTEGER n; QueryPerformanceCounter(&n); D3D11_MAPPED_SUBRESOURCE mp; if (SUCCEEDED(ID3D11DeviceContext_Map(c, (ID3D11Resource *)cb, 0, D3D11_MAP_WRITE_DISCARD, 0, &mp))) { float v[20] = {(float)((double)(n.QuadPart - f0.QuadPart) / fq.QuadPart), (float)td.Width / td.Height, ia, (float)td.Height, tardando ? min(1.f, P[0] * 1.3f) : P[0], P[1], P[2], P[3], P[4], P[5], tardando && srgb ? P[6] * 2.2f : P[6], pausa ? 0 : rojo, pausa ? 1.f : 0.f, sinImagen, pausa ? 0 : com, pausa == 2 ? O[5] : 0, encaje, (float)ih}; memcpy(mp.pData, v, 80); ID3D11DeviceContext_Unmap(c, (ID3D11Resource *)cb, 0); }
  fijos(c, (float)td.Width, (float)td.Height);
  ID3D11ShaderResourceView *mios[3] = {img, os[0], brillo}; D3D11_VIEWPORT w = {0, 0, (float)td.Width, (float)td.Height, 0, 1}; ID3D11DeviceContext_RSSetViewports(c, 1, &w); ID3D11DeviceContext_VSSetShader(c, vs, NULL, 0); ORI(c, PSSetShader)(c, ps, NULL, 0); ID3D11DeviceContext_GSSetShader(c, NULL, NULL, 0); ID3D11DeviceContext_HSSetShader(c, NULL, NULL, 0); ID3D11DeviceContext_DSSetShader(c, NULL, NULL, 0); ID3D11DeviceContext_PSSetShaderResources(c, 0, 3, mios); ID3D11DeviceContext_PSSetSamplers(c, 0, 1, &mu); ID3D11DeviceContext_PSSetConstantBuffers(c, 0, 1, &cb); ID3D11DeviceContext_OMSetBlendState(c, bl, bf, ~0u); ID3D11DeviceContext_OMSetDepthStencilState(c, ds, 0); ID3D11DeviceContext_RSSetState(c, ra); ID3D11DeviceContext_IASetInputLayout(c, NULL); ID3D11DeviceContext_IASetPrimitiveTopology(c, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); ORI(c, Draw)(c, 3, 0);
  ID3D11DeviceContext_RSSetViewports(c, nv, vp); ID3D11DeviceContext_VSSetShader(c, ov, NULL, 0); ORI(c, PSSetShader)(c, op, NULL, 0); ID3D11DeviceContext_GSSetShader(c, og, NULL, 0); ID3D11DeviceContext_HSSetShader(c, oh, NULL, 0); ID3D11DeviceContext_DSSetShader(c, od, NULL, 0); ID3D11DeviceContext_PSSetShaderResources(c, 0, 3, os); ID3D11DeviceContext_PSSetSamplers(c, 0, 1, &om); ID3D11DeviceContext_PSSetConstantBuffers(c, 0, 1, &oc); ID3D11DeviceContext_OMSetBlendState(c, ob, bf, sm); ID3D11DeviceContext_OMSetDepthStencilState(c, oz, sr); ID3D11DeviceContext_RSSetState(c, orr); ID3D11DeviceContext_IASetInputLayout(c, ol); ID3D11DeviceContext_IASetPrimitiveTopology(c, to);
  IUnknown *S[] = {(IUnknown *)ov, (IUnknown *)op, (IUnknown *)og, (IUnknown *)oh, (IUnknown *)od, (IUnknown *)os[0], (IUnknown *)os[1], (IUnknown *)os[2], (IUnknown *)brillo, (IUnknown *)om, (IUnknown *)oc, (IUnknown *)ob, (IUnknown *)oz, (IUnknown *)orr, (IUnknown *)ol}; for (int i = 0; i < 15; i++) if (S[i]) IUnknown_Release(S[i]);
  return 1;
}
static void anota(C *c, char k, UINT n, u32 h) {
  ID3D11RenderTargetView *rt = NULL; ID3D11DepthStencilView *dv = NULL; ID3D11DeviceContext_OMGetRenderTargets(c, 1, &rt, &dv); D3D11_TEXTURE2D_DESC a = {0}, b = {0}; ID3D11Resource *r; ID3D11Texture2D *t; void *rp = NULL;
  if (rt) { ID3D11RenderTargetView_GetResource(rt, &r); rp = r; if (SUCCEEDED(ID3D11Resource_QueryInterface(r, &IID_ID3D11Texture2D, (void **)&t))) { ID3D11Texture2D_GetDesc(t, &a); ID3D11Texture2D_Release(t); } ID3D11Resource_Release(r); ID3D11RenderTargetView_Release(rt); }
  ID3D11ShaderResourceView *s = NULL; ID3D11DeviceContext_PSGetShaderResources(c, 0, 1, &s); if (s) { ID3D11ShaderResourceView_GetResource(s, &r); if (SUCCEEDED(ID3D11Resource_QueryInterface(r, &IID_ID3D11Texture2D, (void **)&t))) { ID3D11Texture2D_GetDesc(t, &b); ID3D11Texture2D_Release(t); } ID3D11Resource_Release(r); ID3D11ShaderResourceView_Release(s); }
  ID3D11BlendState *bs = NULL; float f[4]; UINT m; ID3D11DeviceContext_OMGetBlendState(c, &bs, f, &m); int be = 0; if (bs) { D3D11_BLEND_DESC d; ID3D11BlendState_GetDesc(bs, &d); be = d.RenderTarget[0].BlendEnable ? 1 + d.RenderTarget[0].DestBlend : 0; ID3D11BlendState_Release(bs); } D3D11_VIEWPORT v[16]; UINT nv = 16; ID3D11DeviceContext_RSGetViewports(c, &nv, v);
  di("%4ld t%04lx %c%u ps=%08x rt=%p %ux%u f%u z%d vp=%.0f,%.0f,%.0f,%.0f tex=%ux%u f%u mezcla=%d", InterlockedIncrement(&total), GetCurrentThreadId() & 0xffff, k, n, h, rp, a.Width, a.Height, a.Format, dv != NULL, nv ? v[0].TopLeftX : 0, nv ? v[0].TopLeftY : 0, nv ? v[0].Width : 0, nv ? v[0].Height : 0, b.Width, b.Height, b.Format, be); if (dv) ID3D11DepthStencilView_Release(dv);
}
static void mide(C *c, UINT *w, UINT *h) { ID3D11ShaderResourceView *s = NULL; ID3D11Resource *r; ID3D11Texture2D *t; *w = *h = 0; ID3D11DeviceContext_PSGetShaderResources(c, 0, 1, &s); if (!s) return; ID3D11ShaderResourceView_GetResource(s, &r); if (SUCCEEDED(ID3D11Resource_QueryInterface(r, &IID_ID3D11Texture2D, (void **)&t))) { D3D11_TEXTURE2D_DESC d; ID3D11Texture2D_GetDesc(t, &d); *w = d.Width; *h = d.Height; ID3D11Texture2D_Release(t); } ID3D11Resource_Release(r); ID3D11ShaderResourceView_Release(s); }
static int suma(C *c) { ID3D11BlendState *b = NULL; float f[4]; UINT m; int r = 0; ID3D11DeviceContext_OMGetBlendState(c, &b, f, &m); if (b) { D3D11_BLEND_DESC d; ID3D11BlendState_GetDesc(b, &d); r = d.RenderTarget[0].DestBlend == D3D11_BLEND_ONE; ID3D11BlendState_Release(b); } return r; }
static __thread ID3D11ShaderResourceView *guarda; static __thread int guardada, geo; static __thread ID3D11GeometryShader *geoA;
/* Retain the original bindings until the draw completes. */
static __thread ID3D11Buffer *oldPS13, *oldGS;
static __thread UINT gsSlot;
static void saveGS(C *c, UINT slot) {
  gsSlot = slot;
  ID3D11DeviceContext_GSGetConstantBuffers(c, slot, 1, &oldGS);
}
static int pon(C *c, ID3D11PixelShader *p) { if (!p) return 0; { static volatile float ue = -1, ub = -1;  if (p == uM || O[5] != ue || Bot != ub) { D3D11_VIEWPORT w[16]; UINT nv = 16; ID3D11DeviceContext_RSGetViewports(c, &nv, w); if (nv && w[0].Width > 600 && w[0].Height > 0) { ue = O[5]; ub = Bot; fijos(c, w[0].Width, w[0].Height); } } } ID3D11DeviceContext_PSGetConstantBuffers(c, 13, 1, &oldPS13); ORI(c, PSSetShader)(c, p, NULL, 0); ID3D11DeviceContext_PSSetConstantBuffers(c, 13, 1, M.menu ? &cu : &cu2); return 2; }
/* Eagle Vision with our own two steps. They read the same numbers the game gives to its own, and the marks are never touched */
static int aguila(C *c, int k) { if (!uAg[k] || !cAg) { ID3D11Device *d; if (!bAg[k]) return 0; ID3D11DeviceContext_GetDevice(c, &d); if (!cAg) { D3D11_BUFFER_DESC b = {sizeof AG, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER}; if (FAILED(ID3D11Device_CreateBuffer(d, &b, NULL, &cAg))) cAg = NULL; } if (!uAg[k] && FAILED(ID3D11Device_CreatePixelShader(d, ID3D10Blob_GetBufferPointer(bAg[k]), ID3D10Blob_GetBufferSize(bAg[k]), NULL, &uAg[k]))) uAg[k] = NULL; ID3D11Device_Release(d); if (!uAg[k] || !cAg) return 0; { static int dicho; if (!dicho++) di("Eagle Vision: drawn our way"); } }
  ID3D11DeviceContext_UpdateSubresource(c, (ID3D11Resource *)cAg, 0, NULL, AG, sizeof AG, 0); /* 80 bytes, and only while he is using it */ ID3D11DeviceContext_PSGetConstantBuffers(c, 13, 1, &oldPS13); ORI(c, PSSetShader)(c, uAg[k], NULL, 0); ID3D11DeviceContext_PSSetConstantBuffers(c, 13, 1, &cAg); return 2; }
static const GUID CLASE = {0x7c1f0d54, 0x3a11, 0x4b7e, {0x9a, 0x44, 0x12, 0x52, 0x46, 0x43, 0x31, 0x34}};
/* When the game last drew its own minimap while playing: other plugins read it to know that its screen signs are there. In a menu, the pause, a scene or while loading, it does not move */
__declspec(dllexport) volatile ULONGLONG RO_Hud; __declspec(dllexport) volatile double RO_Coste; /* microseconds spent looking at what the game draws: one of each 64 is timed, and counts for the 64 */ static LARGE_INTEGER cosF; static __thread unsigned cosN;
/* 6: icons, 7: minimap pieces. Compared by shape, so it works in every language */
static int lamina(u8 *z, UINT p, int w) {
#define PX(x, y) (z + (size_t)(w - 1 - (y)) * p + (x) * 4)
  if (w == 256) return PX(75, 59)[3] < 8 && PX(176, 150)[3] > 150 && PX(75, 4)[3] > 120 && PX(242, 30)[3] > 200 && PX(220, 230)[3] < 8 && PX(100, 210)[3] > 150 ? 7 : 1;
  int q = 0, si = 0, to = 0; for (unsigned i = 0; i + 1 < sizeof ICO; i += 2) for (int j = 0; j < ICO[i + 1]; j++, q++) if (ICO[i]) { to++; si += PX(q % 256 * 2, q / 256 * 2)[3] > 0; } for (int y = 230; y < 500; y += 9) for (int x = 230; x < 500; x += 9) if (PX(x, y)[3] > 8) return 1; return si > to * 0.5 ? 6 : 1; }
/* 2: the sheet with the key and button pictures, 3: the pointer. Each texture is looked at once */
static int clase(C *c) {
  ID3D11ShaderResourceView *s = NULL; ID3D11Resource *r; ID3D11Texture2D *t = NULL; ID3D11DeviceContext_PSGetShaderResources(c, 0, 1, &s); if (!s) return 1; ID3D11ShaderResourceView_GetResource(s, &r); ID3D11ShaderResourceView_Release(s); u32 v = 0; UINT z = 4; ID3D11Resource_GetPrivateData(r, &CLASE, &z, &v);
  if (!v) { int cacheable = 1; v = 1; if (SUCCEEDED(ID3D11Resource_QueryInterface(r, &IID_ID3D11Texture2D, (void **)&t))) { D3D11_TEXTURE2D_DESC d, e; ID3D11Texture2D_GetDesc(t, &d); int a = d.Width == 512 && d.Height == 1024 && (d.Format == 76 || d.Format == 77), p = d.Width == 64 && d.Height == 64 && (d.Format == 73 || d.Format == 74), o = !a && M.menu && d.Width >= 128 && d.Height >= 64 && d.Format >= 70 && d.Format <= 78, B = d.Format <= 72 ? 8 : 16, y32 = d.Format >= 87 && d.Format <= 91 && d.Width == d.Height && (d.Width == 512 || d.Width == 256);
      /* A game texture first seen outside a menu may be menu art later.
         Cache non-menu results only for scene-independent classes. */
      if (!M.menu && !a && !p && !y32 && d.Format >= 70 && d.Format <= 78 && d.Width >= 128 && d.Height >= 64) cacheable = 0;
      if ((a || p || o || y32) && d.SampleDesc.Count == 1) { cacheable = 0; e = d; e.MipLevels = e.ArraySize = 1; e.Usage = D3D11_USAGE_STAGING; e.BindFlags = e.MiscFlags = 0; e.CPUAccessFlags = D3D11_CPU_ACCESS_READ; ID3D11Device *g; ID3D11DeviceContext_GetDevice(c, &g); ID3D11Texture2D *q = NULL; D3D11_MAPPED_SUBRESOURCE m; if (SUCCEEDED(ID3D11Device_CreateTexture2D(g, &e, NULL, &q))) { ID3D11DeviceContext_CopySubresourceRegion(c, (ID3D11Resource *)q, 0, 0, 0, 0, r, 0, NULL); if (SUCCEEDED(ID3D11DeviceContext_Map(c, (ID3D11Resource *)q, 0, D3D11_MAP_READ, 0, &m))) { u32 h = 2166136261u; UINT w = (d.Width + 3) / 4 * B; if (y32) v = lamina((u8 *)m.pData, m.RowPitch, d.Width); if (y32) { di("sheet %u: %u", d.Width, v); goto fuera; } if (o) { UINT ca = 0, to = 0; for (UINT y = 0; y < (d.Height + 3) / 4; y++) for (UINT x = 0; x < w; x += B) { u8 *q8 = (u8 *)m.pData + y * m.RowPitch + x; if (B == 16 && d.Format >= 75 && q8[0] < 24 && q8[1] < 24) continue; u32 c0 = *(uint16_t *)(q8 + B - 8); int R = (c0 >> 11) * 8, Gg = ((c0 >> 5) & 63) * 4, Bb = (c0 & 31) * 8; to++; if (R > Gg + 14 && R > Bb + 14) ca++; } if (to && ca * 100 > to * 3) v = 4; } for (UINT y = 0; y < (d.Height + 3) / 4; y++) for (UINT x = 0; x < w; x++) h = (h ^ ((u8 *)m.pData)[y * m.RowPitch + x]) * 16777619u; if (h == 0x24d79293) v = 2; if (h == 0xb2115812) v = 3; if (!o) di("sheet %ux%u %08x: %u", d.Width, d.Height, h, v); fuera: cacheable = 1; ID3D11DeviceContext_Unmap(c, (ID3D11Resource *)q, 0); } ID3D11Texture2D_Release(q); } ID3D11Device_Release(g); }
      ID3D11Texture2D_Release(t); } if (cacheable) ID3D11Resource_SetPrivateData(r, &CLASE, 4, &v); } ID3D11Resource_Release(r); return v;
}
/* frames, weapons and faces come from one 512x512 sheet with a single channel */
static int formas(C *c) { UINT w, a; mide(c, &w, &a); if (w != 512 || a != 512 || !icoB || !uL) return 0; ID3D11DeviceContext_PSGetShaderResources(c, 1, 1, &guarda); guardada = 1; ID3D11DeviceContext_PSSetShaderResources(c, 1, 1, &icoB); return pon(c, uL); }
static int botones(C *c) { if (!uO || !uE) return 0; UINT n = 0; ID3D11DeviceContext_GSGetShader(c, &geoA, NULL, &n); saveGS(c, 13); geo = 1; ID3D11DeviceContext_GSSetShader(c, uO, NULL, 0); ID3D11DeviceContext_GSSetConstantBuffers(c, 13, 1, &cu); return pon(c, uE); }
/* the compass on a rectangle of its own, that always covers the whole circle */
static int conGeo(C *c, ID3D11GeometryShader *x) { ID3D11GeometryShader *g = NULL; UINT n = 0; if (!x) return 0; ID3D11DeviceContext_GSGetShader(c, &g, NULL, &n); if (g) { ID3D11GeometryShader_Release(g); return 0; } /* never over one of the game */ geoA = NULL; saveGS(c, 13); geo = 1; ID3D11DeviceContext_GSSetShader(c, x, NULL, 0); ID3D11DeviceContext_GSSetConstantBuffers(c, 13, 1, &cu2); return 1; }
/* What the game says about each region of the big map, for the log: its colour, its light and what it adds. Only when it is asked for, forty times at most and only with that map open: each one makes the picture wait for a moment */
static void mapaDatos(C *c) { static int si = -1, van, n; static ULONGLONG u; static float ya[48][9]; static ID3D11Buffer *lee_; static UINT tam; ULONGLONG t = GetTickCount64(); ID3D11Buffer *b = NULL; ID3D11Device *d; D3D11_BUFFER_DESC q; D3D11_MAPPED_SUBRESOURCE m; if (si < 0) { char z[4]; si = GetEnvironmentVariableA("ROGUE_OVERHAUL_MAPLOG", z, 4) > 0; } if (!si || van >= 40) return; n++; if (t - u < 350 || n % 7) return; u = t;
  ID3D11DeviceContext_PSGetConstantBuffers(c, 0, 1, &b); if (!b) return; ID3D11Buffer_GetDesc(b, &q); if (q.ByteWidth >= 134 * 16 && (!lee_ || tam != q.ByteWidth)) { if (lee_) ID3D11Buffer_Release(lee_); lee_ = NULL; tam = q.ByteWidth; q.Usage = D3D11_USAGE_STAGING; q.BindFlags = q.MiscFlags = 0; q.CPUAccessFlags = D3D11_CPU_ACCESS_READ; ID3D11DeviceContext_GetDevice(c, &d); if (FAILED(ID3D11Device_CreateBuffer(d, &q, NULL, &lee_))) lee_ = NULL; ID3D11Device_Release(d); }
  if (q.ByteWidth >= 134 * 16 && lee_) { ID3D11DeviceContext_CopyResource(c, (ID3D11Resource *)lee_, (ID3D11Resource *)b); if (SUCCEEDED(ID3D11DeviceContext_Map(c, (ID3D11Resource *)lee_, 0, D3D11_MAP_READ, 0, &m))) { const float *g = m.pData; float v[9] = {g[512], g[513], g[514], g[524], g[528], g[532], g[196], g[197], g[198]}; int i, j; ID3D11DeviceContext_Unmap(c, (ID3D11Resource *)lee_, 0); for (i = 0; i < van; i++) { for (j = 0; j < 9 && fabsf(ya[i][j] - v[j]) < .04f; j++); if (j == 9) break; } if (i == van) { memcpy(ya[van++], v, sizeof v); di("big map, region: colour %.2f %.2f %.2f, mask %.2f, seen %.2f, light %.2f, adds %.2f %.2f %.2f", v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]); } } else van = 40; } ID3D11Buffer_Release(b); }
static int brujula(C *c) { if (M.menu == 2) mapaDatos(c); if (!M.menu) { tMapa = GetTickCount64(); if (uM) conGeo(c, uCo); } return pon(c, uM); }
/* the pieces of the minimap: with the whole compass under them when the game has no map of the place */
static int piezasMapa(C *c) { static int dicho; if (GetTickCount64() - tMapa > 400 && uDs && conGeo(c, uCd)) { if (!dicho) { dicho = 1; di("map: none in this place, compass alone"); } return pon(c, uDs); } return pon(c, uD); }
static int flecha(C *c) {
  if (!uK) return 0;
  if (uW && cp) { float v[16] = {0}; static HWND w; static DWORD u; DWORD t = GetTickCount(); if (t - u > 500) { u = t; HWND f = GetForegroundWindow(); DWORD id = 0; GetWindowThreadProcessId(f, &id); w = id == GetCurrentProcessId() ? f : NULL; } POINT p; RECT q; if (w && GetCursorPos(&p) && ScreenToClient(w, &p) && GetClientRect(w, &q) && q.right > 0 && q.bottom > 0) { v[0] = p.x * 2.f / q.right - 1; v[1] = 1 - p.y * 2.f / q.bottom; v[2] = 1; }
    D3D11_MAPPED_SUBRESOURCE m; if (SUCCEEDED(ID3D11DeviceContext_Map(c, (ID3D11Resource *)cp, 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) { memcpy(m.pData, v, 64); ID3D11DeviceContext_Unmap(c, (ID3D11Resource *)cp, 0); UINT n = 0; ID3D11DeviceContext_GSGetShader(c, &geoA, NULL, &n); saveGS(c, 12); geo = 1; ID3D11DeviceContext_GSSetShader(c, uW, NULL, 0); ID3D11DeviceContext_GSSetConstantBuffers(c, 12, 1, &cp); } }
  return pon(c, uK);
}
static void tras(C *c) {
  ID3D11DeviceContext_PSSetConstantBuffers(c, 13, 1, &oldPS13);
  if (oldPS13) ID3D11Buffer_Release(oldPS13);
  oldPS13 = NULL;
  if (geo) {
    ID3D11DeviceContext_GSSetConstantBuffers(c, gsSlot, 1, &oldGS);
    if (oldGS) ID3D11Buffer_Release(oldGS);
    oldGS = NULL;
  }
  ORI(c, PSSetShader)(c, act.p, NULL, 0); if (geo) { ID3D11DeviceContext_GSSetShader(c, geoA, NULL, 0); if (geoA) ID3D11GeometryShader_Release(geoA); geoA = NULL; geo = 0; } if (guardada) { ID3D11DeviceContext_PSSetShaderResources(c, 1, 1, &guarda); if (guarda) ID3D11ShaderResourceView_Release(guarda); guarda = NULL; guardada = 0; } }
#ifdef LAB
static const GUID VISTA_ = {0x7c1f0d53, 0x3a11, 0x4b7e, {0x9a, 0x44, 0x12, 0x52, 0x46, 0x43, 0x31, 0x33}};
static void saca(C *c, UINT n) { static int k; ID3D11ShaderResourceView *s = NULL; ID3D11Resource *r; ID3D11Texture2D *t = NULL; ID3D11DeviceContext_PSGetShaderResources(c, 0, 1, &s); if (!s) return; ID3D11ShaderResourceView_GetResource(s, &r); ID3D11ShaderResourceView_Release(s); u32 v = 0; UINT z = 4; ID3D11Resource_GetPrivateData(r, &VISTA_, &z, &v);
  if (!v && k < 600 && SUCCEEDED(ID3D11Resource_QueryInterface(r, &IID_ID3D11Texture2D, (void **)&t))) { v = ++k; ID3D11Resource_SetPrivateData(r, &VISTA_, 4, &v); D3D11_TEXTURE2D_DESC d, e; ID3D11Texture2D_GetDesc(t, &d); e = d; e.MipLevels = 1; e.ArraySize = 1; e.Usage = D3D11_USAGE_STAGING; e.BindFlags = 0; e.CPUAccessFlags = D3D11_CPU_ACCESS_READ; e.MiscFlags = 0; ID3D11Device *g; ID3D11DeviceContext_GetDevice(c, &g); ID3D11Texture2D *q = NULL; D3D11_MAPPED_SUBRESOURCE m; if (d.SampleDesc.Count == 1 && SUCCEEDED(ID3D11Device_CreateTexture2D(g, &e, NULL, &q))) { ID3D11DeviceContext_CopySubresourceRegion(c, (ID3D11Resource *)q, 0, 0, 0, 0, r, 0, NULL); if (SUCCEEDED(ID3D11DeviceContext_Map(c, (ID3D11Resource *)q, 0, D3D11_MAP_READ, 0, &m))) { wchar_t p[MAX_PATH]; GetTempPathW(MAX_PATH, p); wcscat(p, L"acrtex"); CreateDirectoryW(p, NULL); wchar_t f[MAX_PATH]; swprintf(f, MAX_PATH, L"%ls\\%03d_%ux%u_f%u_n%u_p%u.bin", p, v, d.Width, d.Height, d.Format, n, m.RowPitch); FILE *h = _wfopen(f, L"wb"); int bc = d.Format >= 70 && d.Format <= 99 && !(d.Format >= 85 && d.Format <= 93); if (h) { fwrite(m.pData, m.RowPitch, bc ? (d.Height + 3) / 4 : d.Height, h); fclose(h); } ID3D11DeviceContext_Unmap(c, (ID3D11Resource *)q, 0); } ID3D11Texture2D_Release(q); } ID3D11Device_Release(g); ID3D11Texture2D_Release(t); } ID3D11Resource_Release(r); }
static void recarga(C *c) { static FILETIME u[2]; static DWORD t0; DWORD t = GetTickCount(); if (t - t0 < 800) return; t0 = t; for (int k = 0; k < 2; k++) { wchar_t p[MAX_PATH]; swprintf(p, MAX_PATH, L"%ls%ls.hlsl", base, k ? L"-ui" : L""); WIN32_FILE_ATTRIBUTE_DATA a; if (!GetFileAttributesExW(p, GetFileExInfoStandard, &a) || !CompareFileTime(&a.ftLastWriteTime, &u[k])) continue; u[k] = a.ftLastWriteTime; FILE *f = _wfopen(p, L"rb"); if (!f) continue; char *z = malloc(65536); int n = fread(z, 1, 65535, f); fclose(f); ID3D11Device *d; ID3D11DeviceContext_GetDevice(c, &d);
  ID3D11PixelShader **U[] = {&uP, &uQ, &uR, &uX, &uN, &uE, &uK, &uY, &uA, &uM, &uH, &uJ, &uC, &uD, &uL, &uB, &ps}; const char *E[] = {"P", "Q", "R", "X", "N", "E", "K", "Y", "A", "M", "H", "J", "C", "D", "L", "I", "F"}; for (int i = k ? 0 : 16; i < (k ? 16 : 17); i++) { ID3D10Blob *b = compila(z, n, E[i], "ps_5_0"); ID3D11PixelShader *x = NULL; if (b && SUCCEEDED(ID3D11Device_CreatePixelShader(d, ID3D10Blob_GetBufferPointer(b), ID3D10Blob_GetBufferSize(b), NULL, &x))) *U[i] = x; if (b) ID3D10Blob_Release(b); } free(z); ID3D11Device_Release(d); di("reloaded %d", k); } }
#endif
/* Optional meter: [Game] Stats = 1 writes the frame rate every 5 seconds */
static int medir; static void mide1(void) { static LARGE_INTEGER a; static float T5[2048]; static int n; static float suma5; LARGE_INTEGER t; if (!medir) { n = 0; suma5 = 0; a.QuadPart = 0; return; } QueryPerformanceCounter(&t); float ms = a.QuadPart ? (t.QuadPart - a.QuadPart) * 1000.f / fq.QuadPart : 0; a = t; if (ms < .3f || ms > 1000) return; if (n < 2048) T5[n++] = ms; suma5 += ms; if (suma5 < 5000) return; int k = n / 100 + 1; float peor = 0; for (int j = 0; j < k; j++) { int m = 0; for (int i = 1; i < n; i++) if (T5[i] > T5[m]) m = i; peor = T5[m]; T5[m] = 0; } di("fps %.1f, 1%% low %.1f, menu %d", n * 1000.f / suma5, 1000 / peor, M.menu); n = 0; suma5 = 0; }
/* The menus are the only frames with the plain backdrop (1584) and the emblem mesh (12096) and just a few draws. 0: draw as is, 1: skip, 2: drawn with our shader */
static int antes(C *c, char k, UINT n) {
  u32 h = act.c == c ? act.h : 0;
  /* ClearState and context-state swaps can bypass PSSetShader. Do not
     restore a stale pointer over a cinematic or a third party overlay. */
  if ((h == PIEZA || h == FACETA || h == TEXTO || h == MAPA || h == TRAZOS || h == FORMAS || h == FONDO || h == COMPONE || h == COMPONE2 || h == NUBES || h == HALO || h == REJILLA || h == EMBLEMA || h == AGUILA1 || h == AGUILA2) && ID3D11DeviceContext_GetType(c) == D3D11_DEVICE_CONTEXT_IMMEDIATE) {
    ID3D11PixelShader *bound = NULL;
    ID3D11DeviceContext_PSGetShader(c, &bound, NULL, NULL);
    if (bound != act.p) {
      UINT bytes = sizeof h;
      h = 0;
      if (bound) ID3D11PixelShader_GetPrivateData(bound, &HUELLA, &bytes, &h);
      act.p = bound;
      act.h = h;
    }
    if (bound) ID3D11PixelShader_Release(bound);
  }
  if (h == COMPONE || h == COMPONE2 || h == LUZ || !leido) { lee(); if (h != LUZ) mide1(); } if (quedan > 0) { InterlockedDecrement(&quedan); anota(c, k, n, h); } if (agModo && (h == AGUILA1 || h == AGUILA2)) return aguila(c, h == AGUILA2); if (!h || !fuente) return 0; if (!activo && h != MAPA && h != PIEZA && h != FACETA && h != TEXTO && h != TRAZOS && h != FORMAS && h != COMPONE && h != COMPONE2) return 0;
  for (int i = 0; i < nC; i++) if (cambia[i] == h) { return pinta(c); } for (int i = 0; i < nQ; i++) if (quita[i] == h) return 1;
  LONG v = InterlockedIncrement(&M.n);
  if (h == COMPONE) {
    static int antesMenu = -1, antesUI; LONG uiAntes = M.ui; (void)uiAntes; static LARGE_INTEGER u; LARGE_INTEGER t; int ti = v < 120 && (M.vio & 3) == 1, m = ti || (v < 400 && (M.vio & 3) == 3); M.menu = m; if (ti || M.ui >= 8) M.carga = 0; if (m && !ti && M.hay) M.carga = 1; M.cuerpo = m && !ti && (M.hay || M.carga); M.hay = M.luz = 0; if (M.cuerpo) M.menu = O[4] > 0 ? 2 : 0; if (m != antesMenu || (m && M.ui != antesUI && total < 12)) { antesMenu = m; antesUI = M.ui; InterlockedIncrement(&total); di("%s: %ld draws, %ld ui, story %ld", m ? "menu" : "game", v, M.ui, M.tarjeta); }
#ifdef LAB
    { static int nf; if (m && !ti && !M.tarjeta) { if (++nf == 40) { di("--- compose, body %d ui %ld", M.cuerpo, uiAntes); quedan = 160; } } else nf = 0; }
    { static int ya; if (ti && M.ui > 2 && ya < 1) { ya++; quedan = 120; } }
#endif
    if (m && activo) { QueryPerformanceCounter(&t); float s = (float)(t.QuadPart - u.QuadPart) / fq.QuadPart, q = ti ? O[3] : 0; u = t; if (s > .1f) s = .1f; com += ((ti || M.tarjeta ? 0.f : 1.f) - com) * (1 - expf(-s * 7)); if (com < .004f) com = 0; if (ti) { static int primera; if (!primera) { primera = 1; rojo = q; di("title: %s", q > 0 ? "red cross" : "picture"); } } rojo += (q - rojo) * (1 - expf(-s * 5)); if (rojo < .004f) rojo = 0; falta_ = 0; if (!M.cuerpo) { if (!pinta(c)) m = 0; else falta_ = tarde && rojo <= 0; }
#ifdef LAB
      if (estado > 0) recarga(c);
#endif
      }
    int cu0 = M.cuerpo; M.n = M.ui = M.tarjeta = 0; M.vio = M.escena = 0; return m && activo && estado > 0 && !cu0;
  }
  if (h == COMPONE2) falta_ = 0;
  if (falta_ && M.menu == 1 && (h == PIEZA || h == TEXTO || h == FACETA || h == FORMAS || h == TRAZOS)) { falta_ = 0; if (!M.escena && !M.cuerpo) { tardando = 1; pinta(c); tardando = 0; } }
  if (h == COMPONE2) { mapaAntes = mapaVe; mapaVe = 0; if (!mapaAntes) granMapa = 0; int m = v < 900 && (M.vio & 3) == 3; static int am = -1; if (m != am) { am = m; if (InterlockedIncrement(&total) < 60) di("%s: %ld draws, %ld ui", m ? "pause" : "play", v, M.ui); } cargando = m && (cargando || pasea); pasea = 0; M.menu = m && !cargando && O[4] > 0 ? 2 : 0;
    int replaced=0;
    static int lastPauseBackground;
    /* the big map: only sea behind it, as it was designed. Changing between the world and a region leaves some frames without a map: the sea stays */
    static ULONGLONG tGrande; ULONGLONG ah=GetTickCount64(); if(mapaAntes&&m) tGrande=ah; int grande=m&&O[5]>0&&tGrande&&ah-tGrande<1500;
    { static int g_=-1; if(grande!=g_){ g_=grande; if(InterlockedIncrement(&total)<90) di("big map: %s",grande?"sea behind":"closed"); } }
    if(M.menu==2 && activo && (grande || (!mapaAntes && !M.hay))){
      pausa=grande?2:1; replaced=pinta(c); pausa=0;
    }
    if(lastPauseBackground!=replaced){di("Pause background: %s",replaced?"ON":"native");lastPauseBackground=replaced;}
     M.cuerpo = m && M.hay; M.hay = M.luz = 0; M.n = M.ui = M.tarjeta = 0; M.vio = M.escena = 0;
#ifdef LAB
    { static int nf, ep; if (!m) { if (nf) ep++; nf = 0; } else if (++nf == 45 && ep < 3) { di("--- episode %d, body %d", ep, M.cuerpo); quedan = 160; } }
    if (estado > 0) recarga(c);
#endif
    return replaced; }
  if (h == PASEO || h == PASEO2) pasea = 1; /* only drawn while loading, where you can walk around: never the picture on top of that */
  if (k == 'i' && n > 600 && !M.luz && h != MALLA && h != SIMBOLO) M.hay = 1; if (h == LUZ) M.luz = 1;
  if (h == FONDO && n == 1584) M.vio |= 1; else if (h == EMBLEMA && n == 12096) M.vio |= 2; else if (h == MALLA || h == LUZ) M.escena = 1; if (!activo && M.menu && h != MAPA) return 0; if (estado < 0) return 0; if (h == MAPA) { if (M.menu) { mapaVe = 1; granMapa = 1; } else RO_Hud = GetTickCount64(); if (O[5] <= 0) { if (!vistoMapa) { vistoMapa = 1; di("map: original (ChartMinimap = 0 in the ini)"); } return 0; } if (!asegura(c)) return 0; int q = brujula(c); if (!vistoMapa) { vistoMapa = 1; if(q) di("map: nautical chart ON, style %.0f, colours %.0f",O[5],O[6]); else di("map: could not be made: %s", porque); } return q; } if (!estado && !M.menu) { if (h != PIEZA || !asegura(c)) return 0; } /* Scene detection can lag one frame when unpausing. Never discard
     PIEZA draws: the same shader also carries the HUD and button hints. */
  int k3 = h == PIEZA ? clase(c) : 1; if (k3 == 7 && !M.menu) RO_Hud = GetTickCount64(); if (k3 == 2 && Bot > 0) { M.ui++; return botones(c); } if (k3 == 3 && Pun > 0) { M.ui++; return flecha(c); } if (k3 == 6 && O[6] > 0 && ico && uH) { M.ui++; ID3D11DeviceContext_PSGetShaderResources(c, 1, 1, &guarda); guardada = 1; ID3D11DeviceContext_PSSetShaderResources(c, 1, 1, &ico); return pon(c, uH); }
  if (M.menu && M.escena && h == PIEZA) {
    M.ui++;
    if (k3 == 7 && O[6] > 0 && O[5] > 0) return pon(c, uD);
    return 0;
  }
  if (!M.menu) { if (O[6] <= 0) return 0; if (k3 == 7 && O[5] > 0) return piezasMapa(c); return h == PIEZA ? pon(c, uJ) : h == FACETA ? pon(c, uC) : h == TEXTO ? pon(c, uX) : h == TRAZOS ? pon(c, uB) : h == FORMAS ? formas(c) : 0; }
  if (M.escena && M.menu == 2) return 0; /* Keep the game pause scene and loading pass intact. */
  if (M.escena) return h == FONDO ? pon(c, uN) : h == NUBES || h == HALO;
  if (h == TEXTO) { M.ui++; return O[1] > 0 ? pon(c, uX) : 0; } if (h == FACETA) return pon(c, uY); if (h != PIEZA) return 0; M.ui++;
#ifdef LAB
  saca(c, n);
#endif
  UINT w, a; mide(c, &w, &a);
  if (M.menu == 1 && w == 512 && (a == 512 || a == 256)) { M.tarjeta++; if (img2 && O[2] > 0 && uR) { ID3D11DeviceContext_PSGetShaderResources(c, 1, 1, &guarda); guardada = 1; ID3D11DeviceContext_PSSetShaderResources(c, 1, 1, &img2); return pon(c, uR); } }
  return pon(c, suma(c) ? uP : k3 == 4 ? uA : uQ);
}
#define SLOT(T, m) (int)(offsetof(T##Vtbl, m) / sizeof(void *))
static const u32 CONOCE[] = { MAPA, PIEZA, TEXTO, FACETA, FORMAS, TRAZOS, FONDO, COMPONE, COMPONE2, EMBLEMA };
static void tabla(C *k); static ID3D11Device *propio; static HRESULT STDMETHODCALLTYPE hPS(ID3D11Device *d, const void *b, SIZE_T n, ID3D11ClassLinkage *l, ID3D11PixelShader **o) { void **v = (void **)d->lpVtbl; int k; for (k = 0; k < nDV - 1 && DV[k].v != v; k++); HRESULT r = DV[k].ps(d, b, n, l, o); if (!delJuego && DV[k].vale && d != propio) { C *q = NULL; ID3D11Device_GetImmediateContext(d, &q); if (q) { if (!ES(q)) { tabla(q); di("the game's graphics device found later"); } ID3D11DeviceContext_Release(q); } } if (DV[k].vale && SUCCEEDED(r) && o && *o) { u32 h = 2166136261u; for (SIZE_T i = 0; i < n; i++) h = (h ^ ((const u8 *)b)[i]) * 16777619u; ID3D11PixelShader_SetPrivateData(*o, &HUELLA, 4, &h); for (k = 0; k < (int)(sizeof CONOCE / 4); k++) if (h == CONOCE[k]) InterlockedOr(&sabidas, 1 << k); InterlockedIncrement(&creados); } return r; }
static void STDMETHODCALLTYPE hSet(C *c, ID3D11PixelShader *p, ID3D11ClassInstance *const *i, UINT n) { if (!dentro) { u32 h = 0; UINT z = 4; if (p) ID3D11PixelShader_GetPrivateData(p, &HUELLA, &z, &h); act.c = c; act.h = h; act.p = p; } dentro++; ORI(c, PSSetShader)(c, p, i, n); dentro--; }
static int mira_(C *c, char k, UINT n) { LARGE_INTEGER a, b; int r; if (++cosN & 63) return antes(c, k, n); if (!cosF.QuadPart) QueryPerformanceFrequency(&cosF); QueryPerformanceCounter(&a); r = antes(c, k, n); QueryPerformanceCounter(&b); RO_Coste += (b.QuadPart - a.QuadPart) * 64e6 / cosF.QuadPart; return r; }
#define MIRA(k, n, ...) { int r = 0; if (!dentro) { dentro = 1; r = mira_(c, k, n); dentro = 0; } dentro++; if (r != 1) __VA_ARGS__; if (r == 2) tras(c); dentro--; }
static void STDMETHODCALLTYPE hDI(C *c, UINT n, UINT a, INT b) MIRA('i', n, ORI(c, DrawIndexed)(c, n, a, b))
static void STDMETHODCALLTYPE hD(C *c, UINT n, UINT a) MIRA('d', n, ORI(c, Draw)(c, n, a))
static void STDMETHODCALLTYPE hDII(C *c, UINT n, UINT i, UINT a, INT b, UINT e) MIRA('I', n * i, ORI(c, DrawIndexedInstanced)(c, n, i, a, b, e))
static void STDMETHODCALLTYPE hDN(C *c, UINT n, UINT i, UINT a, UINT e) MIRA('D', n * i, ORI(c, DrawInstanced)(c, n, i, a, e))
static void *cambiaV(void **v, int s, void *n) { DWORD o; void *a = v[s]; if (VirtualProtect(v + s, 8, PAGE_READWRITE, &o)) { InterlockedExchangePointer(v + s, n); VirtualProtect(v + s, 8, o, &o); } return a; }
static void tabla(C *k) { void **m; int i; if (!k || ES(k)) return; if (!(m = calloc(NSL + 2, sizeof *m))) return; m[0] = NUESTRA; m[1] = TAB(k); m += 2; for (i = 0; i < NSL; i++) m[i] = pasa_ + i * 16;
  m[SLOT(ID3D11DeviceContext, PSSetShader)] = (void *)hSet; m[SLOT(ID3D11DeviceContext, DrawIndexed)] = (void *)hDI; m[SLOT(ID3D11DeviceContext, Draw)] = (void *)hD; m[SLOT(ID3D11DeviceContext, DrawIndexedInstanced)] = (void *)hDII; m[SLOT(ID3D11DeviceContext, DrawInstanced)] = (void *)hDN; MemoryBarrier();
  if (InterlockedCompareExchangePointer((void *volatile *)k, m, m[-1]) != m[-1]) {
    free(m - 2); return;
  }
  InterlockedIncrement(&nT); }
static HRESULT STDMETHODCALLTYPE hDC(ID3D11Device *d, UINT f, C **c) { void **v = (void **)d->lpVtbl; int k; for (k = 0; k < nDV - 1 && DV[k].v != v; k++); HRESULT r = vDC[k](d, f, c); if (SUCCEEDED(r) && c && *c && DV[k].vale) tabla(*c); return r; }
/* The graphics device to work on. The one the game really uses always wins: if another mod gives it a different one, whatever was prepared before is left out so nothing is done twice */
/* red blades: the game keeps every sword and dagger on two sheets; when it makes them, the parts that are blades are dyed. Memory only */
typedef HRESULT (STDMETHODCALLTYPE *FT2)(ID3D11Device *, const D3D11_TEXTURE2D_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **); static FT2 vT2[4]; static int hojas, panuelo;
static const short HOJ[3][8][4] = { { {0, 224, 1024, 278}, {470, 278, 1024, 286}, {640, 286, 1024, 291}, {415, 753, 1024, 776}, {760, 803, 1024, 849}, {795, 850, 1024, 870}, {288, 432, 614, 474}, {372, 997, 730, 1021} }, { {0, 0, 617, 55}, {580, 122, 780, 146} }, { {0, 0, 512, 512} } };
static u32 tine(u32 c, int brillo) { float r = (c >> 11) / 31.f, g = (c >> 5 & 63) / 63.f, b = (c & 31) / 31.f, l = r * .3f + g * .59f + b * .11f; if (brillo == 2) { r = l * .34f; g = l * .33f; b = l * .34f; } else if (brillo) { r = l; g = l * .16f; b = l * .15f; } else { r = .16f + l * .95f; g = l * l * .22f; b = l * l * .20f; } if (r > 1) r = 1; return (u32)(r * 31 + .5f) << 11 | (u32)(g * 63 + .5f) << 5 | (u32)(b * 31 + .5f); }
static HRESULT STDMETHODCALLTYPE hT2(ID3D11Device *d, const D3D11_TEXTURE2D_DESC *t, const D3D11_SUBRESOURCE_DATA *s, ID3D11Texture2D **o) {
  void **v = (void **)d->lpVtbl; int k; for (k = 0; k < nDV - 1 && DV[k].v != v; k++); if ((!hojas && !panuelo) || !t || !s || !s->pSysMem || t->Format < 70 || t->Format > 72 || (t->Width != 1024 && (t->Width != 512 || t->Height != 512)) || (t->Height != 1024 && t->Height != 256 && t->Height != 512) || t->ArraySize != 1 || t->MipLevels < 1 || t->MipLevels > 12 || t->SampleDesc.Count != 1 || s->SysMemPitch < 1024) return vT2[k](d, t, s, o);
  u32 h = 2166136261u; for (int i = 0; i < 1024; i++) h = (h ^ ((const u8 *)s->pSysMem)[i]) * 16777619u; int cual = h == 0x8162b964 || h == 0x63b75c00 ? 0 : h == 0x47ae0a98 || h == 0x37b87ec7 ? 1 : -1, esp = h == 0x63b75c00 || h == 0x37b87ec7; if (cual >= 0 && !hojas) cual = -1; if (h == 0x5101aa08 && panuelo) { cual = 2; esp = 2; } if (cual < 0 || (cual == 2 ? t->Width != 512 : t->Width != 1024)) return vT2[k](d, t, s, o);
  D3D11_SUBRESOURCE_DATA n[12]; u8 *m[12] = {0}; UINT z; for (z = 0; z < t->MipLevels; z++) { UINT w = t->Width >> z, a = t->Height >> z; if (!w) w = 1; if (!a) a = 1; UINT bw = (w + 3) / 4, bh = (a + 3) / 4, x, y, p = s[z].SysMemPitch < bw * 8 ? bw * 8 : s[z].SysMemPitch; n[z] = s[z];
    if (!s[z].pSysMem || s[z].SysMemPitch < bw * 8 || !(m[z] = malloc((size_t)p * bh))) {
      while (z) free(m[--z]);
      return vT2[k](d, t, s, o);
    } memcpy(m[z], s[z].pSysMem, (size_t)p * (bh - 1) + bw * 8); n[z].pSysMem = m[z];
    for (y = 0; y < bh; y++) for (x = 0; x < bw; x++) { float X = (x * 4 + 2) * (1 << z), Y = (y * 4 + 2) * (1 << z); int q, si = 0; for (q = 0; q < 8; q++) si |= X >= HOJ[cual][q][0] && X < HOJ[cual][q][2] && Y >= HOJ[cual][q][1] && Y < HOJ[cual][q][3]; if (!si) continue; u8 *e = m[z] + y * p + x * 8; uint16_t *c = (uint16_t *)e; u32 *I = (u32 *)(e + 4), c0 = tine(c[0], esp), c1 = tine(c[1], esp); int cuatro = c[0] > c[1]; if (cuatro) { if (c0 == c1) { if (c1) c1--; else c0++; } if (c0 < c1) { u32 w2 = c0; c0 = c1; c1 = w2; *I ^= 0x55555555u; } } else if (c0 > c1) { if (c[0] == c[1]) c0 = c1; else c1 = c0; } c[0] = (uint16_t)c0; c[1] = (uint16_t)c1; } }
  HRESULT r = vT2[k](d, t, n, o); for (z = 0; z < t->MipLevels; z++) free(m[z]); if (FAILED(r)) { di("Texture replacement failed; using original"); return vT2[k](d,t,s,o); } if (cual == 2) di("neckerchief: black"); else di("blades: sheet %d%s dyed", cual + 1, esp ? " (shine)" : ""); return r; }
static void engancha(ID3D11Device *d, C *k, int juego) { void **v = (void **)d->lpVtbl; int i, j, cambia_ = 0; EnterCriticalSection(&cs); for (i = 0; i < nDV && DV[i].v != v; i++); if (i == nDV && nDV < 4) { if (juego) { cambia_ = nDV; for (j = 0; j < nDV; j++) DV[j].vale = 0; } DV[i].v = v; DV[i].ps = v[SLOT(ID3D11Device, CreatePixelShader)]; vDC[i] = v[SLOT(ID3D11Device, CreateDeferredContext)]; DV[i].vale = juego || !delJuego; if (hojas || panuelo) vT2[i] = v[SLOT(ID3D11Device, CreateTexture2D)]; MemoryBarrier(); nDV = i + 1; MemoryBarrier(); if (DV[i].vale) { cambiaV(v, SLOT(ID3D11Device, CreatePixelShader), (void *)hPS); cambiaV(v, SLOT(ID3D11Device, CreateDeferredContext), (void *)hDC); } if (hojas || panuelo) cambiaV(v, SLOT(ID3D11Device, CreateTexture2D), (void *)hT2); }
  if (juego) delJuego = 1; if (juego && k && i < 4 && DV[i].vale) {
    tabla(k);
    if (ES(k)) {
      if (delante_ != k) ID3D11DeviceContext_AddRef(k);
      delante_ = k;
      gameTable = TAB(k);
    }
  } LeaveCriticalSection(&cs); if (juego) di("the game's graphics device found%s", cambia_ ? " (another mod is in between)" : ""); }
static HRESULT WINAPI hCrea(IDXGIAdapter *a, D3D_DRIVER_TYPE t, HMODULE m, UINT f, const D3D_FEATURE_LEVEL *l, UINT n, UINT s, ID3D11Device **d, D3D_FEATURE_LEVEL *o, C **c) { HRESULT r = oCrea(a, t, m, f, l, n, s, d, o, c); if (SUCCEEDED(r) && d && *d) { C *k = c ? *c : NULL; if (!k) ID3D11Device_GetImmediateContext(*d, &k); engancha(*d, k, 1); } return r; }
/* the game asks Windows for its device through a table of its own: ours goes first, so not a single shader is missed however fast or slow the PC is */
static void porTabla(void) { u8 *b = (u8 *)GetModuleHandleW(NULL); IMAGE_NT_HEADERS *n = (void *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew); IMAGE_DATA_DIRECTORY *q = &n->OptionalHeader.DataDirectory[1]; HMODULE m = GetModuleHandleW(L"d3d11.dll"); void *f = m ? (void *)GetProcAddress(m, "D3D11CreateDevice") : NULL; if (!q->VirtualAddress) return; for (IMAGE_IMPORT_DESCRIPTOR *i = (void *)(b + q->VirtualAddress); i->Name; i++) if (!lstrcmpiA((char *)b + i->Name, "d3d11.dll")) { void **p = (void **)(b + i->FirstThunk); IMAGE_THUNK_DATA *z = (void *)(b + (i->OriginalFirstThunk ? i->OriginalFirstThunk : i->FirstThunk)); for (; *p; p++, z++) if (*p == f || (i->OriginalFirstThunk && !(z->u1.Ordinal >> 63) && !strcmp((char *)b + z->u1.AddressOfData + 2, "D3D11CreateDevice"))) { DWORD o; oCrea = (Dev)*p; if (VirtualProtect(p, 8, PAGE_READWRITE, &o)) { InterlockedExchangePointer(p, (void *)hCrea); porIAT = 1; VirtualProtect(p, 8, o, &o); } return; } } }
static DWORD WINAPI hilo(void *x) {
  (void)x; HMODULE m = NULL; for (int i = 0; i < 1200 && !(m = GetModuleHandleW(L"d3d11.dll")); i++) Sleep(10); if (!m) { di("the game is not using DirectX 11"); return 0; } Dev c = (Dev)(void *)GetProcAddress(m, "D3D11CreateDevice"); ID3D11Device *d = NULL; C *k = NULL; D3D_FEATURE_LEVEL l; for (int i = 0; i < 2000 && porIAT && !delJuego; i++) Sleep(10); /* the game asks for its device through us: nothing else to do. This is for when it does not */ if (!delJuego) { if (!c || FAILED(c(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &d, &l, &k))) di("no device of our own"); else { propio = d; engancha(d, k, 0); } }
  bAg[0] = compila(AGUILA, sizeof AGUILA - 1, "G1", "ps_5_0"); bAg[1] = compila(AGUILA, sizeof AGUILA - 1, "G2", "ps_5_0"); bv = compila(SOMBRA, sizeof SOMBRA - 1, "V", "vs_5_0"); bp = compila(SOMBRA, sizeof SOMBRA - 1, "F", "ps_5_0"); for (int i = 0; i < 21; i++) bu[i] = compila(UI, sizeof UI - 1, ((const char *[]){"P", "Q", "R", "X", "N", "E", "K", "Y", "O", "A", "W", "M", "H", "J", "C", "D", "L", "I", "Co", "Cd", "Ds"})[i], i == 8 || i == 10 || i == 18 || i == 19 ? "gs_5_0" : "ps_5_0"); fuente2 = (u8 *)abre(L"-Story", &iw2, &ih2); if (bv && bp) fuente = (u8 *)abre(L"", &iw, &ih); if (bv && bp && !fuente) { sinImagen = 1; iw = ih = 4; fuente = calloc(64, 1); } di("ready: %s, %ld channels", sinImagen ? "no picture of your own" : fuente ? "picture found" : "picture not found", nT);
  /* Loading screens and minimized windows can last longer than five minutes. */
  unsigned repairs = 0, elapsed = 0;
  for (;;) {
    Sleep(500);
    EnterCriticalSection(&cs);
    int repaired = delante_ && TAB(delante_) != gameTable && restoreTable(delante_, gameTable);
    LeaveCriticalSection(&cs);
    if (repaired && ++repairs <= 5) di("HUD context restored (%u)", repairs);
    if (++elapsed == 600 && !vistoMapa) {
      if (!fuente) di("map: graphics resources unavailable (%s)", porque);
      else di("map: waiting for first draw (%ld shaders, known %lx)", creados, sabidas);
    }
  }
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID x) { (void)x; if (r != DLL_PROCESS_ATTACH) return TRUE; InitializeCriticalSection(&cs); QueryPerformanceFrequency(&fq); QueryPerformanceCounter(&f0); GetModuleFileNameW(h, base, MAX_PATH); wchar_t *e = wcsrchr(base, L'.'); if (e) *e = 0; swprintf(ini, MAX_PATH, L"%ls.ini", base); wchar_t g[MAX_PATH]; swprintf(g, MAX_PATH, L"%ls.log", base); DeleteFileW(g); hojas = GetPrivateProfileIntW(L"Weapons", L"RedBlades", 0, ini); { /* the debug menu, when it is here, does it only on Shay's own */ wchar_t o[MAX_PATH]; lstrcpyW(o, ini); if ((e = wcsrchr(o, L'\\'))) { lstrcpyW(e + 1, L"AC-Rogue-Cheats.asi"); if (GetFileAttributesW(o) != INVALID_FILE_ATTRIBUTES && hojas < 2) hojas = 0; /* 2: everybody's, also with the debug menu */ } } panuelo = GetPrivateProfileIntW(L"Outfit", L"BlackNeckerchief", 1, ini); campaignMode = GetEnvironmentVariableW(L"RO_CAMPAIGN", NULL, 0) > 0; if (campaignMode) hojas = panuelo = 0; di("red blades: %s", hojas ? "everybody's" : "not here"); porTabla(); CloseHandle(CreateThread(NULL, 0, hilo, NULL, 0, NULL)); return TRUE; }
