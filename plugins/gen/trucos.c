// AC Rogue Trucos: trucos para un jugador hechos con las funciones del propio juego. Codigo original (MIT).
// Compilar: x86_64-w64-mingw32-gcc -O2 -s -shared -static trucos.c -o AC-Rogue-Cheats.asi -lgdi32
// Habla con el launcher por \\.\pipe\RogueOverhaul (una linea por orden) y se puede usar con teclas dentro del juego.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* the 64 bit clock: other mods change the speed of the old one */
#define GetTickCount() ((DWORD)GetTickCount64())
#include "textos.h"
#ifndef SALTA
#define SALTA 0
#endif
#ifndef TUBO
#define TUBO "\\\\.\\pipe\\RogueOverhaul"
#endif
typedef unsigned long long Q; typedef unsigned char B;
static HMODULE yo; static char dir[MAX_PATH]; static FILE*lg;
static void (*notaVa)(const char*); static volatile LONG64 notaTic; /* time spent writing the log: rendi.h */ static void nota(const char*f,...){ LARGE_INTEGER q0_,q1_; QueryPerformanceCounter(&q0_); char p[MAX_PATH]; if(!lg){ { int i; char q[MAX_PATH],z[MAX_PATH]; /* the ones before are kept: after a game that ends badly the player starts again, and that used to erase what it said. Ubisoft Connect opens the game twice: while the first one still holds its log, nothing is moved */ snprintf(q,sizeof q,"%sAC-Rogue-Cheats.log",dir); snprintf(z,sizeof z,"%sAC-Rogue-Cheats-0.log",dir); if(MoveFileExA(q,z,MOVEFILE_REPLACE_EXISTING)) for(i=3;i>=0;i--){ snprintf(q,sizeof q,"%sAC-Rogue-Cheats-%d.log",dir,i); snprintf(p,sizeof p,"%sAC-Rogue-Cheats-%d.log",dir,i+1); MoveFileExA(q,p,MOVEFILE_REPLACE_EXISTING); } } snprintf(p,sizeof p,"%sAC-Rogue-Cheats.log",dir); lg=fopen(p,"w"); if(!lg)return; } SYSTEMTIME t; GetLocalTime(&t); fprintf(lg,"%02d:%02d:%02d ",t.wHour,t.wMinute,t.wSecond); va_list a; va_start(a,f); vfprintf(lg,f,a); va_end(a); fputc('\n',lg); fflush(lg); if(notaVa){ char z[420]; va_start(a,f); vsnprintf(z,sizeof z,f,a); va_end(a); notaVa(z); } QueryPerformanceCounter(&q1_); InterlockedAdd64(&notaTic,q1_.QuadPart-q0_.QuadPart); }
/* What has to be loaded is loaded at the very start, not in the middle of the first pictures */
static HMODULE trae_(const char*n){ static struct{ char n[24]; HMODULE m; } T_[5]; int i; char p[MAX_PATH]; for(i=0;i<5&&T_[i].n[0];i++) if(!strcmp(T_[i].n,n)) return T_[i].m; if(i==5) return 0; GetSystemDirectoryA(p,MAX_PATH-30); strcat(p,"\\"); strcat(p,n); T_[i].m=GetModuleHandleA(p); if(!T_[i].m) T_[i].m=LoadLibraryA(p); strcpy(T_[i].n,n); return T_[i].m; }
static void traeTodo(void){ trae_("d3d11.dll"); trae_("dinput8.dll"); if(!trae_("d3dcompiler_47.dll")) trae_("d3dcompiler_43.dll"); }
static int leeq(Q a,Q*v){ SIZE_T r=0; return a>0x10000&&ReadProcessMemory(GetCurrentProcess(),(void*)a,v,8,&r)&&r==8; }

/* ---- el juego: funciones de ACC.exe (version comprobada por firma) ---- */
#define VT D(116)
#define JUG D(122)
typedef void(*Man)(int,Q,void*); typedef int(*EvB)(Q*,B); typedef int(*EvI)(Q*,int); typedef B(*Es)(Q);
typedef int(*Mete)(Q*,int,int,B,B,B); typedef int(*Eq)(Q*,int,int); typedef int(*Cu)(Q*,int,int*);
#define F_INV ((EvB)D(66)) 
#define F_CURA ((EvI)D(67))
#define F_AIRE ((EvB)D(68))
#define E_INV ((Es)D(72))
#define E_AIRE ((Es)D(73))
#define F_METE ((Mete)D(69))
#define F_CUENTA ((Cu)D(70))
#define F_TOPE ((Cu)D(71))
static volatile int telaAhora,esperaMov;
#define VERSION_MENU "2.12.1-r38"
#include "busca.h"
#include "perfil.h"
static volatile ULONGLONG crouchReady, tViva, lastPauseDraw; static volatile LONG nCuadro; /* pictures drawn, menu.h */
#include "puerta.h"
static int agaPuede(int entero,int escena,int timon){ return entero&&!escena&&!timon; }
 static volatile Q objeto; static volatile LONG ticks; static DWORD tidP; static volatile LONG nP;

/* proteccion: si una llamada nuestra falla, se anota y el juego sigue */
static int culpa=-1; static B roto[64]; /* what was being done when something failed: only that is turned off */
static __thread void*salta[5]; static __thread int dentro; static volatile LONG fallos; static Q dondeF,pilaF[24],regF[4]; static int nPila; /* where it came from, for the log */
#ifdef LAB
static const char*clase(Q ob); static void nota2(EXCEPTION_POINTERS*e);
#endif
#if defined(LAB)||defined(DIAG)
static void pilaLlena(EXCEPTION_POINTERS*e){ static volatile LONG ya; static char sb[60000],nm[MAX_PATH],ant[MAX_PATH]; static Q v[6000]; static HMODULE m; static int l,i,n; static DWORD w; static SIZE_T r; static HANDLE f; static Q base; if(InterlockedExchange(&ya,1)) return; base=__readgsqword(8); f=CreateFileA(LABDIR "\\pila.txt",GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); l=wsprintfA(sb,"rip %I64x hilo %d base-rsp %I64x\r\n",e->ContextRecord->Rip,GetCurrentThreadId(),base-e->ContextRecord->Rsp); ReadProcessMemory(GetCurrentProcess(),(void*)(base-sizeof v),v,sizeof v,&r); for(i=0;i<6000&&l<59000;i++){ m=0; if(v[i]<0x10000||!GetModuleHandleExA(6,(LPCSTR)v[i],&m)||!m) continue; nm[0]=0; GetModuleFileNameA(m,nm,MAX_PATH); l+=wsprintfA(sb+l,"%d %s+%x\r\n",i,strrchr(nm,'\\')?strrchr(nm,'\\')+1:nm,(unsigned)(v[i]-(Q)m)); } WriteFile(f,sb,l,&w,0); CloseHandle(f); }
#endif
/* A hole of the game's own: it keeps a list of what the graphics card has finished with, and now and then it counts one more than there are; it reads through nothing and closes (report of 28 December, ACC.exe+808f5a).
   There, and only there, that turn of its loop is skipped: it is what the game does itself with an entry that has nothing in it */
static Q hueco_; static volatile LONG huecos;
static void buscaHueco(void){ static const B P[]={0x48,0x83,0x3a,0,0x74,0x31,0x48,0x39,0x42,0x10,0x75,0x2b,0x0f,0x0d,0x4a,0x0c}; const B*m=(const B*)GetModuleHandleA(0); const IMAGE_NT_HEADERS*n=(const void*)(m+((const IMAGE_DOS_HEADER*)m)->e_lfanew); const IMAGE_SECTION_HEADER*s=IMAGE_FIRST_SECTION(n); const B*p=m+s->VirtualAddress,*f=p+s->Misc.VirtualSize-64; Q r=0; int k=0;
 while(p<f&&(p=memchr(p,0x48,f-p))){ if(!memcmp(p,P,sizeof P)){ k++; r=(Q)p; } p++; } if(k==1&&((const B*)r)[0x37]==0xff&&((const B*)r)[0x38]==0xcf) hueco_=r; }
#include "caja.h"
#include "arranque.h"
static LONG CALLBACK veh(EXCEPTION_POINTERS*e){ if(e->ExceptionRecord->ExceptionCode==0x40010006u||e->ExceptionRecord->ExceptionCode==0x4001000Au){ cajaVoz(e); return EXCEPTION_CONTINUE_SEARCH; }
 if(hueco_&&e->ExceptionRecord->ExceptionCode==EXCEPTION_ACCESS_VIOLATION&&e->ContextRecord->Rip==hueco_&&!e->ContextRecord->Rdx){ e->ContextRecord->Rip=hueco_+0x37; InterlockedIncrement(&huecos); return EXCEPTION_CONTINUE_EXECUTION; }
#if defined(LAB)||defined(DIAG)
 if(e->ExceptionRecord->ExceptionCode==0xC00000FDu) { pilaLlena(e); return EXCEPTION_CONTINUE_SEARCH; }
#endif
#ifdef LAB
 if(!dentro&&e->ExceptionRecord->ExceptionCode>=0xC0000000u){ static volatile LONG n; if(InterlockedIncrement(&n)<=14){ char z[900]; int l=0,i; Q*p=(Q*)e->ContextRecord->Rsp; HMODULE m=0; char f[MAX_PATH]="?"; Q r=e->ContextRecord->Rip; if(GetModuleHandleExA(6,(LPCSTR)r,&m)) GetModuleFileNameA(m,f,MAX_PATH);  nota("EXC %x at %llx (%s+%llx) thread %x info %llx %llx",(unsigned)e->ExceptionRecord->ExceptionCode,r,strrchr(f,'\\')?strrchr(f,'\\')+1:f,r-(Q)m,(unsigned)GetCurrentThreadId(),(Q)e->ExceptionRecord->ExceptionInformation[0],(Q)e->ExceptionRecord->ExceptionInformation[1]); for(i=0;i<160&&l<780;i++){ Q v; HMODULE k=0; if(!leeq((Q)(p+i),&v)||v<0x10000||!GetModuleHandleExA(6,(LPCSTR)v,&k)) continue; GetModuleFileNameA(k,f,MAX_PATH); l+=snprintf(z+l,900-l," %.14s+%llx",strrchr(f,'\\')?strrchr(f,'\\')+1:f,v-(Q)k); } nota("   stack%s",l?z:""); } }
 if(!dentro&&e->ExceptionRecord->ExceptionCode==EXCEPTION_ACCESS_VIOLATION&&e->ContextRecord->Rip-BASE<0x2350000ull){ static int n; if(n<6){ n++; nota2(e); } if(e->ContextRecord->Rip==0x1421b1900ull){ e->ContextRecord->Rcx=D(129); return EXCEPTION_CONTINUE_EXECUTION; } }
#endif
  if(dentro&&(e->ExceptionRecord->ExceptionCode==EXCEPTION_ACCESS_VIOLATION||e->ExceptionRecord->ExceptionCode==EXCEPTION_ILLEGAL_INSTRUCTION||e->ExceptionRecord->ExceptionCode==EXCEPTION_PRIV_INSTRUCTION||e->ExceptionRecord->ExceptionCode==EXCEPTION_INT_DIVIDE_BY_ZERO)){ dentro=0; dondeF=e->ContextRecord->Rip; { Q*p=(Q*)e->ContextRecord->Rsp; int i; nPila=0; for(i=0;i<400&&nPila<24;i++) if(p[i]>=BASE+0x1000&&p[i]<BASE+0x2350000&&(*(B*)(p[i]-5)==0xe8||*(B*)(p[i]-2)==0xff||*(B*)(p[i]-3)==0xff||*(B*)(p[i]-6)==0xff)) pilaF[nPila++]=p[i]; regF[0]=e->ContextRecord->Rcx; regF[1]=e->ContextRecord->Rdx; regF[2]=e->ContextRecord->Rsi; regF[3]=e->ContextRecord->Rdi; }  fallos++; e->ContextRecord->Rip=(Q)salta[1]; e->ContextRecord->Rsp=(Q)salta[2]; e->ContextRecord->Rbp=(Q)salta[0]; return EXCEPTION_CONTINUE_EXECUTION; } if(!dentro) cajaFalla(e); return EXCEPTION_CONTINUE_SEARCH; }

static Q persona(void){ // personaje del jugador, o 0 si no hay partida
 Q o=objeto,v,c,b,g,j; if(!o||!leeq(o,&v)||v!=VT||!leeq(o+0x18,&c)||!c||!leeq(c+0x70,&b)||!b) return 0; if(!leeq(JUG,&g)||!g||!leeq(g+0x88,&j)||j!=b) return 0; return c; }
static Q ente(Q c){ Q a,b; return leeq(c+0x130,&a)&&a&&leeq(a+0x30,&b)?b:0; }
/* What he carries and what he may do. The game's function takes a person, and remembers where it found it in two bytes of whatever it is given: given anything else it writes over it (the closing of 1 January 2027, when it was given his health).
   So it is only asked with somebody who has the health of a person in its place, and that is the only way of calling it in all this code (proteccion_prueba.c, etapas_prueba.c) */
static Q suCosa(Q per){ Q s=per>0x10000?ente(per):0,v=0; if(!s||s==per||!leeq(s,&v)||v-BASE>=0x8000000ull) return 0; return ((Q(*)(Q))D(13))(per); }

/* ---- ordenes ---- */
enum{ T_VIDA,T_AIRE,T_INVIS,T_BINV,T_MUNI,T_VIENTO,T_BVIDA,T_CINE,T_CPEL,T_CCOR,T_CESC,T_CCIN,T_CTIM,T_CTOD,T_SINR,T_ABRI,T_PANU,T_ROJA,T_SOCIO,T_CAGA,T_ROT,T_SES,T_TREPA,T_CVIS,T_CCER,T_CHUM,T_PSIN,T_PPEL,T_PCOR,T_PESC,T_PAGA,T_PVIS,T_PCER,T_TRAJE,NT }; static const char*NOM[NT]={"vida","aire","invisible","barcoinvisible","municion","viento","barcovida","cinematicas","capcombate","capcorrer","capescondido","capcinematica","captimon","captodas","sinmarcas","abrigo","panuelo","rojas","socios","capagachado","rotulo","sesion","climb anything","capvisto","capcerca","caphumo","pansinc","panpelea","pancorre","panesconde","panagacha","panvisto","pancerca","templar outfit"}; static volatile LONG quiero[NT];
static int edicion = 3; /* see opciones.h */ static double sesVel(void);
/* in the Developer edition what is experimental is always at hand */
#define EXPERI (edicion > 2)
#include <math.h>
#include "sesion.h"
#include "etapas.h"

typedef struct{char q[24];int n;}Orden; static Orden cola[32]; static volatile LONG ci,cf; static CRITICAL_SECTION cs; static char ult[128]="";
static void pide(const char*q,int n){ EnterCriticalSection(&cs); if(ci-cf<32){ Orden*o=&cola[ci%32]; snprintf(o->q,24,"%s",q); o->n=n; ci++; } LeaveCriticalSection(&cs); }
static char tx[64]; static void man(Q f,int m){ ((Man)f)(m,objeto,0); }
/* barco del jugador, si esta al timon */
static Q barco(Q c){ Q b,n; if(!leeq(c+0x70,&b)||!leeq(b+0xea8,&n)||!n) return 0; return ((Q(*)(Q))D(82))(n); }
static void barcoVida(Q c,int si){ Q a=((Q(*)(Q))D(92))(objeto); if(!a) a=barco(c); if(!a) return; Q s=((Q(*)(Q,int))D(56))(a,0); if(!s) return; Q*v=*(Q**)s; if((((B(*)(Q))v[0x338/8])(s)!=0)!=si) ((void(*)(Q,B))v[0x1d0/8])(s,si); }
static void barcoInvis(Q c,int si){ Q a=barco(c); if(!a) return; Q s=((Q(*)(Q,int))D(55))(a,0); if(s) *(B*)(s+0x7e4)=!si; }
static void sinViento(Q c,int si){ Q a=barco(c); if(!a) return; Q s=((Q(*)(Q,Q))D(8))(a,((Q(*)(void))D(61))()); if(!s) return; Q*v=*(Q**)s; if((((B(*)(Q))v[0x3b0/8])(s)!=0)!=si) ((void(*)(Q,B))v[0x3b8/8])(s,si); }
static void invisible(int si){ Q a=((Q(*)(Q))D(93))(objeto); if(a) *(B*)(a+0x48)=si; }
#ifdef LAB
static char labo[1500];
#endif
static const B MUN[]={5,8,10,11,12,13,14,15,16,17,18,19,40,42,43,44,55,56,57,59,66,75}; // bombas, cuchillos, balas, dardos y municion y tripulacion del barco
static const B MAT[]={1,50,51,52,53,54}; static volatile LONG hayMat[6],topeMat[6];
static int rellena(Q e){ int t=0; for(unsigned i=0;i<sizeof MUN;i++){ int n=0,m=0; Q a=e; if(F_CUENTA(&a,MUN[i],&n)==3) continue; a=e; if(F_TOPE(&a,MUN[i],&m)==3) continue; if(m>0&&m<5000&&n<m){ a=e; F_METE(&a,m-n,MUN[i],0,0,1); t+=m-n; } } return t; }
static ULONGLONG tM; 
static int calma(void), enEscena(void); /* see below: scenes and fights */
#include "proteccion.h"
#include "viaje.h"
#include "sigilo.h"
#include "recarga.h"
#include "postura.h"
#ifdef LAB
static void volcado(const char *w, Q a, int n);
#endif
static const char*clase(Q ob);
#include "reparto.h"
#include "gente.h"
#include "civil.h"
#include "reclamo.h"
#include "trepa.h"
#include "extra.h"
#include "una.h"
#include "sola.h"
#include "cuchillos.h"
static volatile LONG abierto;
#include "tacto.h"
#include "modelos.h"
static volatile ULONGLONG tRapido;
#include "escena.h"
static volatile LONG nRegion; /* places loaded so far */
#include "contexto.h"
static volatile LONG cxAhora = CX_CARGA, cxBaja, cxCruz;
#include "rendi.h"
#include "descanso.h"
static volatile Q mundoIA; static Q pideCf; static int pideCfN,pideVen,pideFuera,pideCasa; static int leei(Q a);
#ifdef LAB
static const char*clase(Q ob){ static char nm[8][64]; static int g; char*n=nm[g++&7]; Q v=0,f=0,t=0,p=0; SIZE_T r; *n=0; if(!leeq(ob,&v)||v<0x142351000ull||v>0x142d00000ull||!leeq(v+0x28,&f)||f<0x140001000ull||f>0x142350000ull) return n; if(*(B*)f==0x48&&((B*)f)[1]==0x8b&&((B*)f)[2]==5){ leeq(lee(f+3),&t); if(t) leeq(t+0x18,&p); if(p&&ReadProcessMemory(GetCurrentProcess(),(void*)p,n,60,&r)) n[60]=0; for(char*q=n;*q;q++) if(*q<32||*q>126){ *q=0; break; } } return n; }
static void retrato(const char*w,Q ob,int t){ char z[1200]; int i,l=0; for(i=0;i<t&&l<1100;i+=8){ Q x=0,d=0,id=0; const char*n; if(!leeq(ob+i,&x)||x<0x10000) { if(x) l+=snprintf(z+l,1200-l," %x=%llx",i,x); continue; } n=clase(x); if(*n){ l+=snprintf(z+l,1200-l," %x:%s",i,n); continue; } if(x==VACIO) continue; if(leeq(x+0x10,&id)&&id>1000&&id<400000000000ull&&(leeq(x,&d),1)&&(!d||*clase(d))){ l+=snprintf(z+l,1200-l," %x:#%llu%s%s",i,id,d?" ":"",d?clase(d):""); continue; } if(leeq(x,&d)&&*(n=clase(d))) { l+=snprintf(z+l,1200-l," %x:[%s..",i,n); continue; } l+=snprintf(z+l,1200-l," %x=%llx",i,x); } nota("%s %llx %s:%s",w,ob,clase(ob),z); }
#endif
#ifdef LAB
static void nota2(EXCEPTION_POINTERS*e){ CONTEXT*x=e->ContextRecord; Q r[12]={x->Rax,x->Rbx,x->Rcx,x->Rdx,x->Rsi,x->Rdi,x->Rbp,x->R8,x->R9,x->R12,x->R13,x->R14}; int i; nota("CRASH at %llx",x->Rip-BASE); for(i=0;i<12;i++){ Q h=0; leeq(r[i],&h); nota("  %.3s %llx %s [%llx %s]","raxrbxrcxrdxrsirdirbpr8 r9 r12r13r14"+i*3,r[i],clase(r[i]),h,clase(h)); } }
#endif
static void recupera(Q c); static void hazlo(Orden*o,Q c,Q e){
 int r=-1; Q ee=e; if(!strcmp(o->q,"recupera")){ recupera(c); return; } if(proNo[PR_VIAJE]&&(!strcmp(o->q,"meta")||!strcmp(o->q,"marca")||!strcmp(o->q,"alabarco")||!strcmp(o->q,"vuelve"))){ nota("Travel: not now (%s)",NU_Q[nuCual((unsigned)proNo[PR_VIAJE])]); snprintf(ult,sizeof ult,"%s %d -> -9",o->q,o->n); return; } if(!strcmp(o->q,"curar")){ man(D(94),1); r=1; }
 else if(!strncmp(o->q,"obj",3)){ r=F_METE(&ee,o->n,atoi(o->q+3),1,0,1); nMat++; }
 else if(!strcmp(o->q,"meta")){ if(hayObj&&esPuerta&&!((Q(*)(Q))D(92))(objeto)) metaNo=2; else if(hayObj){ viaja(c,pObj,0); r=1; metaNo=3; } } else if(!strcmp(o->q,"marca")){ buscaMarca(); if(hayMarca){ viaja(c,pMarca,1); r=1; } } else if(!strcmp(o->q,"alabarco")){ if(hayBarco&&!((Q(*)(Q))D(92))(objeto)){ viaja(c,pBarco,2); r=1; } } else if(!strcmp(o->q,"vuelve")){ if(hayVuelta){ V4 z=pVuelta; viaja(c,z,0); r=1; } }
 else if(!strcmp(o->q,"pano")) r=panAhora(c,o->n); else if(!strcmp(o->q,"capucha")||!strcmp(o->q,"capu")||!strcmp(o->q,"ambas")){ Q h=sinCapucha()?0:cap(c); int dos=*o->q=='a',sola=!o->q[4]; if(h) { int esta=gesto.t?gesto.si:puesta(h), si=o->n?o->n==1:dos?!(esta&&conMasc(h)):!esta; mano=si?1:2; manoT=GetTickCount64(); if(proMar()){ nota("Hood: kept for after the helm"); r=-9; } else { InterlockedOr(&boAviso,si?1:2); if(si!=esta) r=ponCap(h,si,0); else r=1; } if(dos) panAhora(c,si?1:2); else if(quiero[T_PSIN]&&panModo==1){ if(!sola) panMano=0; else if(!panMano) panMano=conMasc(h)?1:2; } /* its own button moves only the hood: the neckerchief stays as it is */ } else if(dos) r=panAhora(c,o->n); }
 else if(!strcmp(o->q,"rejilla")){ int i,j,l; char z[400]; V4 g,q=donde(c); for(j=0;j<36;j++){ for(i=l=0;i<36;i++){ V4 a=q; a.x+=(i-18)*2.5f; a.y+=(j-18)*2.5f; a.z+=14; l+=snprintf(z+l,400-l," %d",suelo(c,a,0,40,&g)?(int)g.z:0); } nota("G %d%s",(int)(q.y+(j-18)*2.5f),z); } r=1; }
 else if(!strcmp(o->q,"techo")){ V4 z=labV,g; z.x=labV.x; if(suelo(c,z,0,40,&g)){ g.z+=.1f; g.w=1; pon4(c,g); nota("roof at %.1f",g.z); r=1; } }
 else if(!strcmp(o->q,"vete")){ V4 z=labV; viaja(c,z,0); r=1; }
 else if(!strcmp(o->q,"pj")) r=ponPj(o->n);
 else if(!strcmp(o->q,"viste")) { r=calma()?viste(o->n):-5; if(r<0&&r!=-5) ropaMal=1; if(r>0) nota("Outfit: a new Shay was made%s",hayObj?", with a mission goal on the map":""); }
 else if(!strncmp(o->q,"tr",2)) { Como co_={0x6318359c}; r=enEscena()?-5:trae(strtoull(o->q+3,0,10),o->q[2]-'0',&co_); }
 else if(!strncmp(o->q,"adios",5)) { adios=o->q[5]=='e'?2:o->q[5]=='u'?3:1; r=1; }

#ifdef LAB
 else if(!strncmp(o->q,"cli",3)){ static const Q CAJ[3]={69101786004ull,68176394749ull,70542737306ull}; static Q hc_; Q id=strtoull(o->q+3,0,10); int k=o->n/10; if(!id){ ((void(*)(Q))D(27))(D(118)); r=1; } else { Q cj=modelo(CAJ[k%3]); hc_=F_FUERTE(TABLA,id,0); nota("weather %llu: box %llx, %llx data %llx",id,cj,hc_,datosDe(hc_)); if(cj&&datosDe(hc_)){ InterlockedIncrement((LONG*)(hc_+0xc)); *(B*)0x142d3c57c=0; *(B*)0x142d3c55d=0; ((void(*)(Q,Q*,int,int))D(26))(D(118),&hc_,o->n&1,o->n>>1&1); r=1; } } volcado("clock",D(118),0x80); }
 else if(!strncmp(o->q,"hace",4)){ Q id=strtoull(o->q+4,0,10),h=modelo(id); if(h){ { Q z=0,co=0; if(leeq(c+0x130,&z)&&leeq(z+0x40,&z)&&z){ co=((Q(*)(Q,int))(*(Q**)z)[0x90/8])(z,0x5c); nota("layer %llx vt %llx f %llx",co,co?*(Q*)co:0,co?(*(Q**)co)[1]:0); if(co) volcado("layer",co,0x100); } } prioG=o->n/10%10; tipoG=o->n/100-1; r=hazGesto(c,h,o->n%10); nota("gesture %llu: %d (%s)",id,r,clase(datosDe(h))); } else nota("gesture %llu loading",id); }
 else if(!strcmp(o->q,"vidas")){ Q bu[64],w=0; Ar r2; int i,k; memset(&r2,0,sizeof r2); r2.p=(Q)bu; r2.cap=0x8040; leeq(objeto+0x10,&w); k=((int(*)(Q,float,Ar*,int,B))D(84))(w,(float)o->n,&r2,64,1); for(i=0;i<k&&i<64;i++){ Q en=datosDe(bu[i]),x; int mx=0,v; if(!en||!(x=actor(en))) continue; v=vidaDe(x,&mx); if(v<0) continue; { Q s=salud(x),vt=0; leeq(s,&vt); nota("LIFE mine %d hostile %d: %d of %d at %.1f obj %llx vt %llx %llx %llx",gMia(en),((B(*)(Q))D(77))(en)&1,v,mx,lejos(donde(en),donde(c)),s,vt,*(Q*)vt,*(Q*)(vt+8)); if(gMia(en)||i<3) volcado("life",s-0xd0,0x180); } } { int mx=0,v=vidaDe(actor(c),&mx); nota("LIFE Shay %d of %d",v,mx); } r=1; }
 else if(!strcmp(o->q,"lados")){ int i; buscaBandos(); for(i=0;i<nBandos;i++){ Q h=F_ASIDE(TABLA,0,bandos[i]),id=0,k=0; if(h) leeq(h+0x10,&id); leeq(bandos[i]+8,&k); nota("LADO %d key %x id %llu vs Shay %d mine %d",i,(unsigned)k,id,rivales(bandos[i],F_BANDO(c)),bandos[i]==F_BANDO(c)); } r=1; }
 else if(!strcmp(o->q,"pega")){ int i; for(i=0;i<16;i++){ Q en=mioVivo(i); if(en&&MIO[i].bando==1){ V4 z=donde(c); float*f=(float*)(c+0x30); z.x+=f[0]*.65f; z.y+=f[1]*.65f; z.z+=.05f; pon4(en,z); r=1; break; } } }
 else if(!strcmp(o->q,"otroya")){ climaQueda=0; r=1; }
 else if(!strcmp(o->q,"ponel")){ static const Q CC[2]={69101786004ull,68176394749ull}; Q id=CLIMA[1][o->n/10%10]; if(modelo(CC[1])){ static Q hh; hh=F_FUERTE(TABLA,id,0); InterlockedIncrement((LONG*)(hh+0xc)); ((void(*)(Q,Q*,int,int))D(26))(CIELO,&hh,o->n/100,o->n%10); r=1; } }
 else if(!strcmp(o->q,"barcos")){ Q s=0,a,h,x,id; int i,k,n; leeq(D(133),&s); nota("SHIPS %llx",s); if(s) for(i=0;i<0x900;i+=8){ if(!leeq(s+i,&a)||!a) continue; if(leeq(a+0x10,&id)&&id>1000000&&id<300000000000ull) nota("  +%x %llx id %llu data %llx",i,a,id,datosDe(a)); else { n=*(unsigned short*)(s+i+0xa); if(leeq(s+i+8,&x)&&(x&0x3fff)>=(Q)n&&n>0&&n<60&&!(x>>32)) for(k=0;k<n;k++) if(leeq(a+k*8,&h)&&h&&leeq(h+0x10,&id)&&id>1000000&&id<300000000000ull) nota("  +%x[%d] %llx id %llu data %llx",i,k,h,id,datosDe(h)); } } { Q b=barco(c),v=0; if(b) leeq(b,&v); nota("  my ship %llx vt %llx",b,v); if(b){ Q hh=0; leeq(b+0x108,&hh); if(hh) leeq(hh+0x10,&id); nota("  handle %llx id %llu pieces %d",hh,id,piezas(b,(Q[MAXV]){0},MAXV)); } } r=1; }
 else if(!strncmp(o->q,"barco:",6)){ static Q lis[1]; static B ac[0x80]; Q id=strtoull(o->q+6,0,10); if(id&&!existe(id)) r=-8; else { memset(ac,0,sizeof ac); lis[0]=id?F_FUERTE(TABLA,id,0):0; if(lis[0]) InterlockedIncrement((LONG*)(lis[0]+0xc)); *(Q*)(ac+0x40)=(Q)lis; *(int*)(ac+0x48)=id?0x8001|1<<16:0x8001; ac[0x50]=1; ac[0x51]=(B)o->n; nota("Ship %llu: handle %llx",id,lis[0]); ((void(*)(void*))0x141cf4e70)(ac); r=1; } }
 else if(!strcmp(o->q,"binds")){ int i; labBinds("me",c); for(i=0;i<16;i++) if(mioVivo(i)&&actor(mioVivo(i))) labBinds("live",mioVivo(i)); r=1; }
 else if(!strcmp(o->q,"partes")){ int i; labComp("me",c); for(i=0;i<16;i++) if(mioVivo(i)&&actor(mioVivo(i))) labComp("live",mioVivo(i)); r=1; }
 else if(!strncmp(o->q,"dump",4)){ int i; Q id=strtoull(o->q+4,0,10); nota("DUMP me %llu",id); dumpPieza(c,id); for(i=0;i<16;i++) if(mioVivo(i)&&actor(mioVivo(i))){ nota("DUMP live %llu",id); dumpPieza(mioVivo(i),id); } r=1; }
 else if(!strcmp(o->q,"sinhu")){ labSinHu=(int)o->n; r=1; }
 else if(!strcmp(o->q,"matde")){ labMat("now",0,0); r=1; }
 else if(!strcmp(o->q,"buscah")){ labBusca(); r=1; } else if(!strcmp(o->q,"telasde")){ int i; labTelas("me",c); for(i=0;i<16;i++) if(mioVivo(i)&&actor(mioVivo(i))) labTelas("live",mioVivo(i)); r=1; }
 else if(!strncmp(o->q,"cara",4)){ if(o->n==2) r=trae(strtoull(o->q+4,0,10),8,0); else { lookId=strtoull(o->q+4,0,10); r=1; } }
 else if(!strcmp(o->q,"telas")){ telas(c); r=1; }
 else if(!strcmp(o->q,"conj")){ labConj=o->n; r=1; }
 else if(!strncmp(o->q,"hay",3)){ Q id=strtoull(o->q+3,0,10); nota("exists %llu: %d",id,existe(id)); r=1; }
 else if(!strncmp(o->q,"soy",3)) r=ponId(strtoull(o->q+3,0,10));
 else if(!strcmp(o->q,"lio")){ lio=o->n; r=1; }
 else if(!strncmp(o->q,"arma",4)){ if(!preparada()) r=-7; else { int i; laRanura=o->n; r=nace(strtoull(o->q+4,0,10),0); for(i=0;i<8;i++) if(NA[i].fase==1&&!NA[i].bando) NA[i].bando=9; } }
 else if(!strcmp(o->q,"inv")){ Q hu,inv=inventario(c,&hu); int i,j; nota("inventory %llx hu %llx (%s)",inv,hu,clase(inv)); if(inv){ retrato("inv",inv,0x300); for(i=8;i<0x300;i+=8){ Q l=0; int n; if(!leeq(inv+i,&l)||l<0x10000||l>0x7fffffffffffull) continue; n=leei(inv+i+8)>>16&0xffff; if(n<1||n>80) continue; nota(" list +%x n %d",i,n); for(j=0;j<n*0x10&&j<0x500;j+=8){ Q x=0,e2=0,id=0; if(!leeq(l+j,&x)||x<0x10000||x>0x7fffffffffffull) continue; const char*k=clase(x); if(*k) nota("   +%x %s %llx",j,k,x); else if(leeq(x,&e2)&&e2>0x10000&&leeq(x+0x10,&id)) { k=clase(e2); if(*k||id) nota("   +%x ->%s #%llu",j,k,id); } } } } r=1; }
 else if(!strcmp(o->q,"quesoy")){ Q g=0,l=0,m=0,j=0; int i,n; leeq(GESTOR,&g); leeq(g+0x570,&l); n=*(unsigned short*)(g+0x57a); nota("entries %d, story handle %llx",n,(Q)0); for(i=0;i<n&&i<20;i++){ Q k=0,b=0,a1=0,b1=0; leeq(l+i*0x48,&k); leeq(l+i*0x48+0x18,&b); leeq(k+0x10,&a1); leeq(b+0x10,&b1); nota("  %d: %llu -> %llu",i,a1,b1); } leeq(JUG,&m); leeq(m+0x88,&j); { Q B4[6]={g,j,c,e,objeto,m}; int z; for(z=0;z<6;z++) for(i=0;i<0xa00;i+=8){ Q x=0,d=0; if(!leeq(B4[z]+i,&x)||x<0x10000||x>0x7fffffffffffull) continue; if(!leeq(x+0x10,&d)) continue; for(int u=0;u<(int)(sizeof IDS/sizeof*IDS);u++) if(IDS[u]==d) nota("  obj %d +%x -> char %d",z,i,u); } } r=1; }
 else if(!strcmp(o->q,"cerca")){ Q bu[64]; Ar r2; Q w=0; int i,k; memset(&r2,0,sizeof r2); r2.p=(Q)bu; r2.cap=0x8040; leeq(objeto+0x10,&w); k=((int(*)(Q,float,Ar*,int,B))D(84))(w,(float)o->n,&r2,32,1); nota("%d near",k); for(i=0;i<k&&i<64;i++){ Q en=datosDe(bu[i]),x=0,f=0; V4 p; if(!en) continue; p=donde(en); leeq(en+0x130,&x); if(x) leeq(x+0x30,&x); if(x) f=((Q(*)(Q))D(74))(en); nota(" ent %llx kind %x at %.1f %.1f (%.1f) actor %llx own %d faction %llx hostile %d",en,leei(en+0xd0),p.x,p.y,lejos(p,donde(c)),x,x?((B(*)(Q))0x141204c20)(x):-1,f,((B(*)(Q))D(77))(en)); { Q ai=((Q(*)(Q))D(13))(en),ce=0; if(ai){ retrato("  AI",ai,0x130); leeq(ai+0x40,&ce); } retrato("  AC",x,0x170); for(int of=0x10;of<=0xc8;of+=8){ Q li=0,z8=0; int nn; if(!leeq(x+of,&li)||li<0x10000) continue; nn=leei(x+of+10)&0xffff; if(nn<1||nn>60||(leei(x+of+8)&0x3fff)<nn) continue; char z[900]; int l=0; for(int w=0;w<nn&&l<800;w++){ z8=0; leeq(li+w*8,&z8); l+=snprintf(z+l,900-l," %s",clase(z8)); } nota("   list %x (%d):%s",of,nn,z); } { Q a2=0; int nn=leei(en+0x82)&0xffff; char z[1500]; int l=0; leeq(en+0x78,&a2); for(int w=0;w<nn&&w<90&&l<1400;w++){ Q z8=0; leeq(a2+w*8,&z8); l+=snprintf(z+l,1500-l," %s",clase(z8)); } nota("   comps %d:%s",nn,z); } } } { Q f=((Q(*)(Q))D(74))(c); nota(" player %llx kind %x faction %llx",c,leei(c+0xd0),f); if(f) volcado("fac",f,0x48); } }
 else if(!strcmp(o->q,"bandos")){ int i,j; buscaBandos(); for(i=0;i<nBandos;i++){ char z[200]; int l=0; for(j=0;j<nBandos;j++) l+=snprintf(z+l,200-l,"%d",rivales(bandos[i],bandos[j])); nota(" side %d %llx %s mine %d",i,bandos[i],z,rivales(bandos[i],F_BANDO(c))); volcado("fac",bandos[i],0x48); } }
 else if(!strncmp(o->q,"ev",2)){ int i; Q g=strtoull(o->q+2,0,16); r=0; for(i=0;i<16;i++){ Q e=mioVivo(i); if(e&&actor(e)){ F_EVENTO(actor(e),leei(g),0); r++; } } }
 else if(!strcmp(o->q,"comp")){ Q bu[64]; Ar r2; Q w=0; int i,k,c2=0; memset(&r2,0,sizeof r2); r2.p=(Q)bu; r2.cap=0x8040; leeq(objeto+0x10,&w); k=((int(*)(Q,float,Ar*,int,B))D(84))(w,(float)o->n,&r2,64,1); for(i=0;i<k&&i<64&&c2<6;i++){ Q en=datosDe(bu[i]),x=0,p1=0; if(!en||(leei(en+0xd0)&0x1ff)!=0xa) continue; x=actor(en); if(!x) continue; c2++; nota("COMP %llx kind %x hostile %d",en,leei(en+0xd0),((B(*)(Q))D(77))(en)&1); retrato(" actor",x,0x200); retrato(" actor2",x+0x200,0x200); retrato(" ai",((Q(*)(Q))D(13))(en),0xa0); leeq(en+0x130,&p1); retrato(" p130",p1,0xa0); leeq(x+0xc0,&p1); if(p1) retrato(" cfg",p1,0x80); } }
 else if(!strcmp(o->q,"reac")){ Q bu[64]; Ar r2; Q w=0; int i,k,c2=0; memset(&r2,0,sizeof r2); r2.p=(Q)bu; r2.cap=0x8040; leeq(objeto+0x10,&w); k=((int(*)(Q,float,Ar*,int,B))D(84))(w,(float)o->n,&r2,64,1); for(i=0;i<k&&i<64&&c2<8;i++){ Q en=datosDe(bu[i]),x=0,p1=0,li=0; int j,nn; if(!en||(leei(en+0xd0)&0x1ff)!=0xa) continue; x=actor(en); if(!x) continue; c2++; { float*a1=(float*)(en+0x50),*b1=(float*)(objeto+0x50); nota("REAC %llx kind %x hostile %d at %.0f %.0f %.0f from %.0f %.0f %.0f",en,leei(en+0xd0),((B(*)(Q))D(77))(en)&1,a1[0],a1[1],a1[2],b1[0],b1[1],b1[2]); } leeq(x+0xe8,&p1); retrato(" reac",p1,0x140); leeq(x+0xf0,&p1); retrato(" perc",p1,0x140); leeq(x+8,&li); nn=*(unsigned short*)(x+0x12); for(j=9;j<11;j++){ Q st=0; leeq(li+j*8,&st); retrato(" st",st,0x40); } } }
 else if(!strncmp(o->q,"cf",2)){ pideCf=1; pideCfN=o->n; r=1; }
 else if(!strcmp(o->q,"ven")){ pideVen=o->n; r=1; }
 else if(!strcmp(o->q,"casa")){ pideCasa=o->n; r=1; }
 else if(!strcmp(o->q,"paz")) paz=o->n;
 else if(!strcmp(o->q,"nativo")){ Q bu[64]; Ar r2; Q w=0; int i,k,n=0; float*f=(float*)(c+0x30); memset(&r2,0,sizeof r2); r2.p=(Q)bu; r2.cap=0x8040; leeq(objeto+0x10,&w); k=((int(*)(Q,float,Ar*,int,B))D(84))(w,60.f,&r2,32,1); for(i=0;i<k&&i<64;i++){ Q en=datosDe(bu[i]); if(!en||en==c||(leei(en+0xd0)&0x1ff)!=0xa||!actor(en)) continue; { Q mm=marcaDe(en); nota("near %llx kind %x hostile %d mark %llx types %d %d tagged %d at %.0f",en,leei(en+0xd0),HOSTIL(en),mm,mm?leei(mm+0x98):-1,mm?leei(mm+0x1f8):-1,mm?*(B*)(mm+0x1e0):-1,lejos(donde(en),donde(c))); } if(!esRojo(en)||o->n>1) continue; { V4 z=donde(c); z.x+=f[0]*(5+n)-f[1]*(n?1.6f:-.8f); z.y+=f[1]*(5+n)+f[0]*(n?1.6f:-.8f); z.z+=.1f; if(n<2){ pon4(en,z); nota("native %llx kind %x brought",en,leei(en+0xd0)); } n++; } } r=n; }
 else if(!strcmp(o->q,"fuera")){ pideFuera=1; r=1; }
 else if(!strncmp(o->q,"quien",5)){ Q x=strtoull(o->q+5,0,16); static B b[1<<20]; MEMORY_BASIC_INFORMATION m; char*p=0; int k=0; while(VirtualQuery(p,&m,sizeof m)==sizeof m&&k<24){ if(m.State==MEM_COMMIT&&(m.Protect==PAGE_READWRITE||m.Protect==PAGE_WRITECOPY||m.Protect==PAGE_EXECUTE_READWRITE)) for(SIZE_T z=0;z<m.RegionSize&&k<24;z+=1<<20){ SIZE_T r9=0,kk=m.RegionSize-z,i; if(kk>1<<20) kk=1<<20; if((B*)m.BaseAddress+z<b+sizeof b&&(B*)m.BaseAddress+z+kk>b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+z,b,kk,&r9); for(i=0;i+8<=r9&&k<24;i+=8) if(*(Q*)(b+i)>=x&&*(Q*)(b+i)<x+(o->n>1?o->n:1)){ Q at=(Q)m.BaseAddress+z+i; nota("points at it: %llx = %llx",at,*(Q*)(b+i)); k++; } } p=(char*)m.BaseAddress+m.RegionSize; } r=k; }
 else if(!strcmp(o->q,"mios")){ int i; for(i=0;i<16;i++) if(MIO[i].h){ Q e=mioVivo(i),ac=e?actor(e):0,li=0; char z[600]; int l=0,j,nn; if(!ac||!leeq(ac+8,&li)) continue; nn=*(unsigned short*)(ac+0x12); for(j=0;j<nn&&j<30;j++){ Q st=0,ds=0; leeq(li+j*8,&st); leeq(st+8,&ds); l+=snprintf(z+l,600-l," %llx",ds&0xffff); } { int mx=0,v=vidaDe(ac,&mx); nota(" life %d of %d flags %x",v,mx,salud(ac)?*(B*)(salud(ac)-0x1a):-1); } nota("mine %d %llx down %d side %d reac %d hostile %d at %.1f %.1f:%s",i,e,((B(*)(Q))D(76))(e),MIO[i].bando,({ Q rh=0; leeq(ac+0xe8,&rh); rh?*(unsigned short*)(rh+0x12):-1; }),((B(*)(Q))D(77))(e)&1,*(float*)(e+0x50),*(float*)(e+0x54),z); } }
 else if(!strncmp(o->q,"cr",2)){ if(!preparada()) { r=-7; } else r=nace(strtoull(o->q+3,0,10),o->n); { int i; for(i=0;i<8;i++) if(NA[i].fase==1&&!NA[i].bando) NA[i].bando=o->q[2]-'0'; } }
 else if(!strncmp(o->q,"llama",5)){ man(strtoull(o->q+5,0,16)-BASE+BASE,o->n); r=1; }
 else if(!strcmp(o->q,"hora")){ Q k=D(118); if(o->n>=0) *(float*)k=o->n/100.f; volcado("clock",k,0x80); nota("hour %.2f speed %.3f stop %d",*(float*)k,*(float*)(k+0x14),*(int*)(k+8)); }
 else if(!strncmp(o->q,"vt",2)){ static B b[(1<<20)+0x400]; Q vt=strtoull(o->q+2,0,16),p=0; MEMORY_BASIC_INFORMATION m; char*x=0; int k=0; while(VirtualQuery(x,&m,sizeof m)==sizeof m){ if(m.State==MEM_COMMIT&&m.Type==MEM_PRIVATE&&m.Protect==PAGE_READWRITE) for(SIZE_T z=0;z<m.RegionSize;z+=1<<20){ SIZE_T rr=0,kk=m.RegionSize-z; if(kk>1<<20) kk=1<<20; if((B*)m.BaseAddress+z<b+sizeof b&&(B*)m.BaseAddress+z+kk>b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+z,b,kk,&rr); for(SIZE_T i=0;i+8<=rr;i+=16) if(*(Q*)(b+i)==vt){ p=(Q)m.BaseAddress+z+i; k++; if(k<=o->n) { char t[24]; snprintf(t,24,"%d@%llx",k,p); volcado(t,p,0x1c0); } } } x=(char*)m.BaseAddress+m.RegionSize; } nota("%d of them",k); }
 else if(!strcmp(o->q,"fichas")){ static B b[(1<<20)+0x400]; MEMORY_BASIC_INFORMATION m; char*x=0; int k=0; while(VirtualQuery(x,&m,sizeof m)==sizeof m){ if(m.State==MEM_COMMIT&&m.Type==MEM_PRIVATE&&m.Protect==PAGE_READWRITE) for(SIZE_T z=0;z<m.RegionSize;z+=1<<20){ SIZE_T rr=0,kk=m.RegionSize-z; if(kk>1<<20) kk=1<<20; if((B*)m.BaseAddress+z<b+sizeof b&&(B*)m.BaseAddress+z+kk>b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+z,b,kk,&rr); for(SIZE_T i=0;i+0x1c0<=rr;i+=16) if(*(Q*)(b+i)==0x1429ca0f0ull){ char t[400]; int l=0,j; Q h,id,own=*(Q*)(b+i+8); k++; for(j=0x18;j<0x1b8;j+=8){ h=*(Q*)(b+i+j); id=0; if(h>0x10000&&h!=VACIO&&leeq(h+0x10,&id)&&id>1000&&id<400000000000ull) { Q dd=0,vt=0; leeq(h,&dd); if(dd) leeq(dd,&vt); l+=snprintf(t+l,400-l," %x:%llu",j,id); } if(l>360) break; } for(j=0x58;j<0x1a0;j+=8) { unsigned v=*(unsigned*)(b+i+j+8); Q pp=*(Q*)(b+i+j); if(pp>0x10000&&pp<0x7fffffffffffull&&(v&0xffff)&&(v>>16)&&(v>>16)<=(v&0x3fff)&&l<380) l+=snprintf(t+l,400-l," [%x]%d",j,v>>16); } { char q9[500]; int l9=0; Q bl=0,ar=*(Q*)(b+i+0x58),t9,i9; unsigned n9=*(unsigned*)(b+i+0x60)>>16; if(*(Q*)(b+i+0x40)!=VACIO) leeq(*(Q*)(b+i+0x40)+0x10,&bl); for(unsigned w=0;w<n9&&w<12;w++){ t9=i9=0; leeq(ar+w*8,&t9); if(t9) i9=*(Q*)t9; l9+=snprintf(q9+l9,500-l9," %llx/%llx",t9&0xffffffff,i9); } nota("F builder %llu tags%s",bl,q9); if(k<=o->n&&n9){ leeq(ar,&t9); retrato("tag",t9,0x40); } } } } x=(char*)m.BaseAddress+m.RegionSize; } nota("%d cards",k); }
 else if(!strncmp(o->q,"ret",3)) retrato("ret",strtoull(o->q+3,0,16),o->n);
 else if(!strcmp(o->q,"estados")){ Q bu[64]; Ar r2; Q w=0; int i,k,j; memset(&r2,0,sizeof r2); r2.p=(Q)bu; r2.cap=0x8040; leeq(objeto+0x10,&w); k=((int(*)(Q,float,Ar*,int,B))D(84))(w,(float)o->n,&r2,32,1); for(i=0;i<k&&i<64;i++){ Q en=datosDe(bu[i]),x=0,li=0,st,ds; int nn; char z[1400]; int l=0; if(!en) continue; x=actor(en); if(!x||!leeq(x+8,&li)) continue; nn=leei(x+16)>>16&0xffff; if(nn>40) nn=40; { Q rh=0; leeq(x+0xe8,&rh); nota("STATES of %llx kind %x n %d host %d reac %d at %.0f %.0f",en,leei(en+0xd0),nn,((B(*)(Q))D(77))(en)&1,rh?*(unsigned short*)(rh+0x12):-1,*(float*)(en+0x50),*(float*)(en+0x54)); } for(j=0;j<nn;j++){ st=ds=0; leeq(li+j*8,&st); leeq(st+8,&ds); if(j<20) { l=snprintf(z,1400,"  %d %llx",j,st); for(int u=0;u<0x40;u+=8){ ds=0; leeq(st+u,&ds); l+=snprintf(z+l,1400-l," %llx",ds); } nota("%s",z); } } } }
 else if(!strcmp(o->q,"listas")){ int of; for(of=0;of<0x188;of+=8){ Q li=0,p=0,q1=0; int nn; if(!leeq(mundoIA+of,&li)||li<0x10000||!leeq(li,&p)||p<0x10000) continue; nn=leei(li+8)>>16&0xffff; if(!nn||nn>600||nn>(leei(li+8)&0x3fff)) continue; char z[500]; int l=0,w; leeq(p,&q1); for(w=0;w<nn;w++){ Q el=0,en=0; leeq(p+w*8,&el); for(int u=0;u<0x40;u+=8) { leeq(el+u,&en); if(en==NA[0].ent&&en) l+=snprintf(z+l,500-l," MINE at %d(+%x)",w,u); } if(el==NA[0].ent) l+=snprintf(z+l,500-l," MINE=%d",w); } z[l]=0; nota("list %x n %d first %s%s",of,nn,clase(q1),z); retrato("   el",q1,0x60); } }
 else if(!strncmp(o->q,"ver",3)){ Q p=strtoull(o->q+3,0,16); volcado("mem",p,o->n); }
 else if(!strcmp(o->q,"dude")){ Q m,t,d; if(leeq(c+0x70,&m)&&m){ t=((Q(*)(void))0x141607060)(); d=((Q(*)(Q,Q))0x140297690)(m,t); nota("debug settings %llx",d); if(d){ volcado("dude",d+0x1c0,0x40); volcado("dude3a0",d+0x3a0,0xb0); } } }
 else if(!strcmp(o->q,"arbol")) verArbol(c,o->n);
 else if(!strcmp(o->q,"vis")) verPiezas(c);
 else if(!strncmp(o->q,"cam",3)) cambiaA=strtoull(o->q+3,0,10);
 else if(!strcmp(o->q,"tel")) { nota("cloths of %d",(int)o->n); telas(c); }
 else if(!strcmp(o->q,"hue")) huesos(c);
 else if(!strncmp(o->q,"pelo",4)) pelo(c,atoi(o->q+4),(int)o->n);
 else if(!strcmp(o->q,"trae")) { nota("bundle %d: %llx",(int)o->n,modelo(IDS[o->n])); }
 else if(!strcmp(o->q,"mats")) { int i,j; for(i=0;i<5;i++) for(j=0;j<4;j++) { Q h=F_FUERTE(TABLA,CONJ[i][j],0); nota("mat %d.%d %llu: %llx",i,j,CONJ[i][j],h?datosDe(h):0); } }
 else if(!strcmp(o->q,"wa")) W1=o->n; else if(!strcmp(o->q,"wb")) W2=o->n;
 else if(!strcmp(o->q,"cuando")) CUANDO=o->n;
 else if(!strncmp(o->q,"dum",3)) dumpPieza(c,strtoull(o->q+3,0,10));
 else if(!strncmp(o->q,"mas",3)) { pideP=strtoull(o->q+3,0,10); }
 else if(!strncmp(o->q,"oc",2)){ Q v[MAXV]; int k=atoi(o->q+2); if(k<piezas(c,v,MAXV)) veVer(v[k],(int)o->n); }
#endif
#ifdef LAB
 else if(!strcmp(o->q,"busb")){ static B b[(1<<20)+8]; MEMORY_BASIC_INFORMATION m; char*x=0; int k=0; while(VirtualQuery(x,&m,sizeof m)==sizeof m){ if(m.State==MEM_COMMIT&&m.Type==MEM_PRIVATE&&m.Protect==PAGE_READWRITE) for(SIZE_T z=0;z<m.RegionSize;z+=1<<20){ SIZE_T rr=0,kk=m.RegionSize-z; if(kk>1<<20) kk=1<<20; if((B*)m.BaseAddress+z<b+sizeof b&&(B*)m.BaseAddress+z+kk>b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+z,b,kk,&rr); for(SIZE_T i=0;i+8<=rr;i+=16) if(*(Q*)(b+i)==VT_HUMO||*(Q*)(b+i)==0x142a3fbc0ull){ Q q=(Q)m.BaseAddress+z+i,w=0; int j; for(j=16;j<0x3000;j+=16) if(leeq(q-j,&w)&&w==D(101)) break; nota("model %s %llx mark %d entity %llx (-%x)",*(Q*)(b+i)==VT_HUMO?"smoke":"gas",q,*(Q*)(b+i)==VT_HUMO?*(B*)(q+0x164):*(B*)(q+0x2f0),j<0x3000?q-j:0,j); k++; } } x=(char*)m.BaseAddress+m.RegionSize; } r=k; }
 else if(!strncmp(o->q,"hierro",6)){ Q id=strtoull(o->q+6,0,10),E=modelo(id),e=0,hh=0; if(E) E=datosDe(E); nota("weapon %llu: %llx %s",id,E,E?clase(E):""); if(E&&*(Q*)E==D(101)){ volatile int*mh=miHilo(); int era=mh?*mh:0; if(mh)*mh=1; ((void(*)(B,int))D(48))(1,0); e=((Q(*)(Q,Q,int))(*(Q**)E)[3])(E,0,1); ((void(*)(void))D(51))(); if(e) leeq(e+0x108,&hh); nota("  copy %llx kind %x handle %llx",e,e?leei(e+0xd0):0,hh); if(hh){ InterlockedIncrement((LONG*)(hh+8)); laArma=hh; laRanura=(int)o->n; ponArma(c); } if(mh)*mh=era; r=1; } }
 else if(!strcmp(o->q,"ganchos")){ Q hu,inv=inventario(c,&hu); int s,i; if(inv) for(s=0;s<0x70;s++){ Q b=inv+0x160+s*0x20,l=0; leeq(b,&l); if(l<0x10000||leei(b+0x10)<1||leei(b+0x10)>40) continue; nota("hook %x: list %llx cap %x n %d max %d type %d",s,l,leei(b+8),leei(b+0x10),leei(b+0x14),leei(b+0x18)); if(l>0x10000&&leei(b+0x10)>0&&leei(b+0x10)<9) for(i=0;i<leei(b+0x10);i++){ char z[24]; Q hh=0,ee=0,pp[8]; int np=0; snprintf(z,24,"   %x.%d",s,i); retrato(z,l+i*0x20,0x20); if(leeq(l+i*0x20+0x10,&hh)&&hh>0x10000) ee=datosDe(hh); if(ee&&*(Q*)ee==D(101)){ np=piezas(ee,pp,8); nota("      entity %llx pieces %d first %llu",ee,np,np?idPieza(pp[0]):0); } } } r=1; }
 else if(!strncmp(o->q,"suelta",6)){ Q hu,inv=inventario(c,&hu),e; if(inv){ e=((Q(*)(Q,int,B,B,B))D(65))(hu+8,(int)o->n,1,0,0); nota("  let go of %x: %llx %s kind %x",(int)o->n,e,e?clase(e):"",e?leei(e+0xd0):0); r=1; } }
 else if(!strncmp(o->q,"malla",5)){ Q id=strtoull(o->q+5,0,10),E=modelo(id),hu,inv=inventario(c,&hu),l=0,h=0,A=0,a[64],b[64]; int i,na,nb; if(E) E=datosDe(E); if(inv&&leeq(inv+0x160+(int)o->n*0x20,&l)&&l&&leeq(l+0x10,&h)&&h) A=datosDe(h); nota("shape %llu: model %llx mine %llx %s",id,E,A,A?clase(A):""); if(E&&A){ na=piezas(A,a,MAXV); nb=piezas(E,b,MAXV); for(i=0;i<na;i++) nota("   mine %d %s %llu flags %x",i,clase(a[i]),idPieza(a[i]),*(unsigned short*)(a[i]+0x34)); for(i=0;i<nb;i++) nota("   new %d %s %llu flags %x",i,clase(b[i]),idPieza(b[i]),*(unsigned short*)(b[i]+0x34)); if(na&&nb){ volatile int*mh=miHilo(); int era=mh?*mh:0; if(mh)*mh=1; for(i=0;i<na&&i<nb;i++){ Q w=0; leeq(b[i]+0x18,&w); if(w){ ((void(*)(Q,Q*))D(41))(a[i],&w); veVer(a[i],0); veVer(a[i],1); } } if(mh)*mh=era; nota("   changed"); r=1; } } }
 else if(!strcmp(o->q,"cuelga")){ static B b[(1<<20)+8]; MEMORY_BASIC_INFORMATION m; char*x=0; int k=0; V4 pc=donde(c); while(VirtualQuery(x,&m,sizeof m)==sizeof m&&k<90){ if(m.State==MEM_COMMIT&&m.Type==MEM_PRIVATE&&m.Protect==PAGE_READWRITE) for(SIZE_T z=0;z<m.RegionSize&&k<90;z+=1<<20){ SIZE_T rr=0,kk=m.RegionSize-z; if(kk>1<<20) kk=1<<20; if((B*)m.BaseAddress+z<b+sizeof b&&(B*)m.BaseAddress+z+kk>b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+z,b,kk,&rr); for(SIZE_T i=0;i+8<=rr;i+=16) if(*(Q*)(b+i)==D(101)){ Q e=(Q)m.BaseAddress+z+i,pp[8],pa=0; V4 q=donde(e); int np; if((leei(e+0xd0)&0xfff)!=0x00b) continue; np=piezas(e,pp,8); leeq(e+0x18,&pa); if(np){ nota("near %llx kind %x at %.2f %.2f %.2f pieces %d first %llu parent %llx %s",e,leei(e+0xd0),q.x-pc.x,q.y-pc.y,q.z-pc.z,np,idPieza(pp[0]),pa,pa?clase(pa):""); if(pa) retrato("    parent",pa,0x60); k++; } } } x=(char*)m.BaseAddress+m.RegionSize; } r=k; }
 else if(!strncmp(o->q,"donde",5)){ Q id=strtoull(o->q+5,0,10),E=modelo(id),pp[8]; int np=0; if(E) E=datosDe(E); if(E) np=piezas(E,pp,8); nota("template %llu %llx pieces %d first %llu",id,E,np,np?idPieza(pp[0]):0); if(np){ Q quiero_=idPieza(pp[0]); static B b[(1<<20)+8]; MEMORY_BASIC_INFORMATION m; char*x=0; int k=0; V4 pc=donde(c); while(VirtualQuery(x,&m,sizeof m)==sizeof m&&k<40){ if(m.State==MEM_COMMIT&&m.Type==MEM_PRIVATE&&m.Protect==PAGE_READWRITE) for(SIZE_T z=0;z<m.RegionSize&&k<40;z+=1<<20){ SIZE_T rr=0,kk=m.RegionSize-z; if(kk>1<<20) kk=1<<20; if((B*)m.BaseAddress+z<b+sizeof b&&(B*)m.BaseAddress+z+kk>b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+z,b,kk,&rr); for(SIZE_T i=0;i+8<=rr;i+=16) if(*(Q*)(b+i)==VT_PIEZA){ Q q=(Q)m.BaseAddress+z+i; if(idPieza(q)!=quiero_) continue; nota("piece %llx flags %x",q,*(unsigned short*)(q+0x34)); retrato("    P",q,0x80); k++; } } x=(char*)m.BaseAddress+m.RegionSize; } nota("%d found",k); r=k; } }
 else if(!strncmp(o->q,"clon",4)){ Q E=strtoull(o->q+4,0,16),g,m=0,e; if(clase(E)[0]&&leeq(JUG,&g)&&leeq(g+0x88,&m)&&m){ volatile int*mh=miHilo(); int era=mh?*mh:0; V4 p=donde(c); float*f=(float*)(c+0x30); if(mh)*mh=1; ((void(*)(B,int))D(48))(1,0); e=((Q(*)(Q,Q,int))(*(Q**)E)[3])(E,0,1); ((void(*)(void))D(51))(); nota("copy %llx kind %x",e,e?leei(e+0xd0):0); if(e){ *(V4*)(e+0x50)=(V4){p.x+f[0]*1.2f,p.y+f[1]*1.2f,p.z+(float)o->n/10,1}; ((void(*)(Q,Q,B))D(17))(e,m,0); nota("  in the world"); } if(mh)*mh=era; r=1; } }
 else if(!strcmp(o->q,"humos")){ int i; for(i=0;i<32;i++) if(HUMOS[i].p) { Q e=0,v=0,h=0,x=0; leeq(HUMOS[i].p+0x110,&e); if(e) leeq(e,&v); leeq(HUMOS[i].p+0x188,&h); x=datosDe(h); nota("bomb %d %llx mark %d now %d | e %llx vt %llx %.1f | h %llx %llx %.1f",i,HUMOS[i].p,HUMOS[i].era,*(B*)(HUMOS[i].p+0x164),e,v,e?lejos(donde(e),donde(c)):-1,h,x,x?lejos(donde(x),donde(c)):-1); retrato("  bomb",HUMOS[i].p,0x190); } nota("bombs %ld masked %ld smoke %d",nHumo,conM,(int)enHumo(cap(c)-0x1f0)); r=1; }
 else if(!strcmp(o->q,"auto")){ labAuto=(int)o->n; r=1; }
 else if(!strcmp(o->q,"kreta")){ Q h=cap(c),y=h-0x1f0; if(h){ typedef B(*FB)(Q); typedef void(*FM)(Q,B,float); typedef void(*FQ)(Q,B); int k=(int)o->n; volatile int*mh=miHilo(); int era=mh?*mh:0; nota("mask: on %d has %d ready %d can %d state %d, hood %d",((FB)(*(Q**)h)[0x718/8])(h),((FB)(*(Q**)h)[0x720/8])(h),((FB)0x141710710)(y),((B(*)(Q,B,B))0x141723db0)(y,1,0),((B(*)(Q,B))0x14170ae00)(y,1),puesta(h)); if(k==1||k==3) ((FM)0x14174afa0)(y,k==1,__builtin_inff()); if(k==2||k==4) ((FQ)0x14174b0a0)(y,k==2); if(mh)*mh=era; r=1; } }
#endif
 else if(!strcmp(o->q,"hood")){ Q h=cap(c),v=0;
#ifdef LAB
  if(h){ Q y=h-0x1f0,vy=0,g=0,vg=0; leeq(y,&vy); if(vy) g=((Q(*)(Q,int))(*(Q**)y)[0x90/8])(y,0x4b); if(g) leeq(g,&vg); nota("gesture owner vt %llx obj %llx vt %llx",vy,g,vg); if(g) volcado("G",g,0x180); }
#endif
  if(h) leeq(h,&v); nota("hood %llx allowed %d state %d",h,h?*(B*)(h+0x155):-1,h?((int(*)(Q))(*(Q**)h)[0x6f8/8])(h):-1); if(h&&o->n) { r=ponCap(h,o->n==1||o->n==3,o->n>2); } if(h&&o->n) nota("  -> %d, state %d",r,((int(*)(Q))(*(Q**)h)[0x6f8/8])(h)); }

 else if(!strcmp(o->q,"equipo"))r=rellena(e);
 else if(!strcmp(o->q,"original")){ int k_; for(k_=0;k_<2;k_++){ armaK[k_]=0; armaDa[k_]=0; } InterlockedOr(&armaSuelta,3); InterlockedExchange(&unaV,0); InterlockedExchange(&unaYa,1); InterlockedExchange(&soV,0); nota("Weapons: back to the game's own, asked for in the menu"); r=1; }
 else if(!strcmp(o->q,"calma")){ man(D(89),1); r=1; }
 else if(!strcmp(o->q,"busca")){ man(D(91),1); man(D(90),1); r=1; }
 snprintf(ult,sizeof ult,"%s %d -> %d",o->q,o->n,r); nota("%s",ult);
}
/* ---- cutscenes: the game itself has a way of jumping to the end of a scene, with everything that happens in it ---- */
#define CINE D(126)
static int leei(Q a){ int v=0; SIZE_T r=0; ReadProcessMemory(GetCurrentProcess(),(void*)a,&v,4,&r); return v; }
static float leef(Q a){ int v=leei(a); float f; memcpy(&f,&v,4); return f; }
static int esCine(Q s){ Q v; if(!leeq(s,&v)||(v!=D(104)&&v!=D(103))||leei(s+0x21c)==2) return 0; float f=leef(s+0x16c),t=leef(s+0x234); return f-t>.3f&&f<100000; }
/* recorded videos: the game plays them with Bink, and ends them by itself on the last frame */
typedef struct{ unsigned w,h,total,n,ult,rate,div; } Video; static void (WINAPI*oNext)(Video*); static Video*volatile vVid; static volatile ULONGLONG vT; 
static int esVideo(Video*v){ return v->w>=640&&v->total>60&&v->rate&&(double)v->total*v->div/v->rate>3&&v->n+15<v->total; }
/* a recorded video is only noticed, never skipped: jumping to its end wrote where the game had already let go of the picture, and it closed. The game has its own way: hold the button */
static void WINAPI hNext(Video*v){ if(esVideo(v)){ vVid=v; vT=GetTickCount64(); } oNext(v); }
static double velPuesta(void); static volatile ULONGLONG tEscena,tPelea; static void normal(const char*w){ tRapido=0; velocidad(velPuesta()); nota("cutscene: %s, normal speed",w); }
static int cine(int salta){ /* 0: how many are playing. 1: hurry, by hand. 2: hurry, by itself. A scene of the game is never cut: it starts fights, moves people and hands
   the mission on, and all that was lost with it. It runs at three times the speed instead, and everything in it still happens */
 ULONGLONG t=GetTickCount64(); int vi=vT&&t-vT<400; Q m,l,s; int n,i,c=vi,van=0; float du=vi?99:0;
 if(salta==1&&tRapido){ normal("stopped by hand"); return 1; }
 if(!leeq(CINE,&m)||!m||!leeq(m+0x10,&l)||!l) return c; n=leei(m+0x18)>>16&0xffff;
 for(i=0;i<n&&i<512;i++) if(leeq(l+i*8,&s)&&s&&esCine(s)){ float d_=leef(s+0x16c); if(d_>du) du=d_; c++; if(salta&&!vi&&!tRapido&&t-tPelea>5000&&saltable(leef(s+0x234),leef(s+0x16c),salta==2)) van++; }
 cineDura=du; if(c) tEscena=puEsc=t;
 if(van&&!tRapido){ tRapido=t; velocidad(3); nota("cutscene: three times faster (%d playing)",c); }
 return salta==1&&!van?0:c; }
/* for the log: what is really moving in the list of scenes, whatever its kind, when that changes. That is how a kind not known yet is found */
static void apuntaCine(void){ static struct{ Q s; float p; } u[64]; static unsigned antes; static int lineas; Q m,l,s,v; int n,i,k,j=0,lz=0; unsigned h=0; char z[400]=""; if(lineas>=80||!leeq(CINE,&m)||!m||!leeq(m+0x10,&l)||!l) return; n=leei(m+0x18)>>16&0xffff;
 for(i=0;i<n&&i<512&&j<64;i++){ float p,d; int st; if(!leeq(l+i*8,&s)||!s||!leeq(s,&v)) continue; p=leef(s+0x234); d=leef(s+0x16c); if(!(d>1.5f&&d<100000)||!(p>=0&&p<=d+1)) continue; for(k=0;k<64&&u[k].s!=s;k++); if(k<64&&p!=u[k].p){ st=leei(s+0x21c); h=h*31+(unsigned)(s>>4)+(unsigned)(v-BASE); if(lz<330) lz+=snprintf(z+lz,400-lz," %llx:%.0f/%.0f(%d)",v-BASE,p,d,st); } if(k==64) k=j; u[k].s=s; u[k].p=p; j++; }
 if(h!=antes){ antes=h; lineas++; nota("scenes %d known %d:%s",n,cine(0),z); } }
/* back to the speed he had as soon as the scene is over, or if anything looks wrong */
static void cineAcaba(ULONGLONG t){ static ULONGLONG sin; if(!tRapido){ sin=0; return; } if(cine(0)>0&&t-tRapido<180000){ sin=0; return; } if(!sin) sin=t; if(t-sin<150&&t-tRapido<180000) return; sin=0; normal("over"); }
/* nobody changes clothes, appears or travels in the middle of a scene, and nobody changes clothes in a fight */
static int enEscena(void){ return tEscena&&GetTickCount64()-tEscena<4000; }
static volatile ULONGLONG baElegido; static volatile LONG baPide; /* naval.h */
/* "Recover the original controls": what was waiting is forgotten, what was held is let go, he stands up, and for half a minute nothing of ours plays. What he chose is all kept, and goes on after that when the game has his hands free */
static void recupera(Q c){ EnterCriticalSection(&cs); cf=ci; LeaveCriticalSection(&cs); gesto.t=0; mano=0; manoT=0; panMano=0; agaPide=agaSilba=0; reclama=0; agaPalanca=0; agaPor="the original controls"; if(agachado) agaAlza=1; baElegido=0; InterlockedExchange(&baPide,0); if(tRapido) normal("the original controls"); InterlockedExchange(&boLimpia,0x3f); proTregua=GetTickCount64()+PRO_TREGUA; proApunta(NU_A_CONTEXTO,0,NU_SEGURO,0); nota("Recover: everything of the mod let go, the original controls for %d s (helm %d, hands %x, pace %d, goal %ld)",PRO_TREGUA/1000,(proF.hay&NU_NAVAL)!=0,proF.deja,proF.paso,hayObj); (void)c; }
static int calma(void){ return proPuede(PR_CARA)&&!enEscena()&&!(tPelea&&GetTickCount64()-tPelea<5000); }
static Q eU,cU,vU,vC; /* the player as last seen while playing */
/* With the pause screen open the game doesn't hand out the player, but he is still there: only money, materials and equipment are handled */
static void enPausa(void){ Q v,e; ULONGLONG t=GetTickCount64(); static ULONGLONG tm; if(dentro||!eU||persona()) return; if((ci==cf&&t-tm<600)||!leeq(cU,&v)||v!=vC||!vC||ente(cU)!=eU||!leeq(eU,&v)||v!=vU) return;
 if(__builtin_setjmp(salta)){ if(hiloEs){ *hiloEs=hiloEra; hiloEs=0; } nota("fallo en pausa %llx",dondeF); if(cf<ci)cf++; return; } dentro=1; tm=t; if(fallos<8){ while(cf<ci){ Orden o=cola[cf%32]; if(strncmp(o.q,"obj",3)&&strcmp(o.q,"equipo")) break; cf++; hazlo(&o,cU,eU); } for(int i=0;i<6;i++){ int n=0; e=eU; F_CUENTA(&e,MAT[i],&n); hayMat[i]=n; } tViva=t; } dentro=0; }
enum{ P_VIAJA=NT,P_CAPUCHA,P_OBJETIVO,P_COSAS,P_TODAS,P_GENTE,P_CIELO,P_CUENTA,P_EMPUJA,P_SOCIO,P_CARA,P_SIGILO,P_RECLAMO,P_CENSO,P_TREPA,P_ESCENA,P_NAVAL,P_UNA,P_PROT,P_CIVIL }; static const char*PARTE[]={"travel","hood","goals on the map","resources","hood for every outfit","people","weather","statistics","friends that push","enemies that join","other looks","crouching","whistle while hanging","the count of people around","climbing anything","the scenes of the story","how the ship looks","the sword alone","what the game allows","the innocent people"};
/* once a minute, how much the game is using: what fills up little by little is seen in the last lines, also when nobody says why it closed */
static void memoria(ULONGLONG t){ static ULONGLONG tl; static B (WINAPI*f)(HANDLE,void*,DWORD); struct{ DWORD cb,pf; SIZE_T pico,ws,a,b,c,d,pag,picoPag,priv; } m; DWORD h=0; MEMORYSTATUSEX s; if(tl&&t-tl<60000) return; tl=t; if(!f&&!(f=(void*)GetProcAddress(GetModuleHandleA("kernel32"),"K32GetProcessMemoryInfo"))) return; memset(&m,0,sizeof m); m.cb=sizeof m; s.dwLength=sizeof s; if(!f(GetCurrentProcess(),&m,sizeof m)||!GlobalMemoryStatusEx(&s)) return; GetProcessHandleCount(GetCurrentProcess(),&h);
 sesDi("MEMORY",0,"%u MB of its own, %u MB in use, %u handles, %u windows objects; %u MB free in Windows",(unsigned)(m.priv>>20),(unsigned)(m.ws>>20),h,GetGuiResources(GetCurrentProcess(),0)+GetGuiResources(GetCurrentProcess(),1),(unsigned)(s.ullAvailPhys>>20)); }

static void zonaSigue(Q c,ULONGLONG t,int timon); static void censo(Q c,ULONGLONG t); static void ceCuenta(void);
static int baEsta; static void baMira(ULONGLONG t); static void crMira(ULONGLONG t); /* tripula.h */ static void baSigue(Q c,ULONGLONG t); /* naval.h */
/* What is going on, for proteccion.h. A fight is his when the game says so and there is somebody near, or nobody is found at all: in the attack on Shay wounded the ones who came for him were not among the enemies the game counts,
   so the mod took it for a fight of others, far away, and kept the button he blocks with (1 January 2027, 15:34). Only with every enemy far from him, none of them after him and he without hitting, it is somebody else's */
static int peleaSuya(Q c,ULONGLONG t){ Q v[32]; V4 y=donde(c); int i,n=hostiles(c,40,v,32); if(!n||t-proGolpe<2500) return 1; for(i=0;i<n;i++){ V4 p=donde(v[i]); float d=lejos(p,y); if((d<AGA_ALCANCE&&fabsf(p.z-y.z)<4)||(d<20&&combate(v[i]))) return 1; } return 0; }
static unsigned proHay(Q c,ULONGLONG t){ static ULONGLONG tq; static int suya=1,era; unsigned h=0; int n=cine(0),p=peleando(c); if(vT&&t-vT<400) h|=NU_VIDEO; else if(n>0) h|=NU_ESCENA; if(CAIDO(c)) h|=NU_MUERTO; { static ULONGLONG tt; if(((Q(*)(Q))D(92))(objeto)){ h|=NU_TIMON; tt=t; } else if((tt&&t-tt<2500)||poMar) h|=NU_MAR; } if(proOriginal()) h|=NU_SEGURO; if(juego_()&&GetAsyncKeyState(VK_LBUTTON)&0x8000) proGolpe=t;
 if(p){ if(!era||t-tq>250){ tq=t; n=peleaSuya(c,t); if(!era||n!=suya) nota("Protection: a fight, %s",n?"his":"of others, far away"); suya=n; } if(suya) agaPelea=t; } era=p; if(AGA_PELEA) h|=NU_PELEA;
 { static unsigned uh; if((h^uh)&(NU_ESCENA|NU_VIDEO)){ int si=(h&(NU_ESCENA|NU_VIDEO))!=0,es=(uh&(NU_ESCENA|NU_VIDEO))!=0; if(si!=es){ proApunta(NU_A_ESCENA,si,h,(int)cineDura); if(si){ proEscT=t; InterlockedIncrement(&proEscN); } } } uh=h; } return h; }
static void trabaja(void){
 if(dentro||etFin) return; ULONGLONG t=GetTickCount64(); static ULONGLONG t0,tc; { static ULONGLONG tr; if(t-tr>=50){ tr=t; cineAcaba(t); } } { static ULONGLONG te; if(t-te>=200&&!waitPause(t)){ te=t; cine(0); { static int k; if(!(++k%3)) apuntaCine(); } } } if(quiero[T_CINE]&&etAhora>=ET_MUNDO&&etAhora<=ET_CINE&&t-tc>250&&!waitPause(t)){ tc=t; cine(2); } { baMira(t); crMira(t); } if(t-t0<(vj.fase?15:agachado&&t-agaRapido<400?8:cargando?12:cabCorre?12:gesto.t?20:45)&&ci==cf&&!agaPide) return; t0=t;
 RM_DE(rq); /* first, what the game says of itself */ static Puerta pt; static EtDatos ed; static int etT_; etLee(&ed); if(ed.idx!=etIdx||ed.listo!=etReady){ static int van; etIdx=ed.idx; etReady=ed.listo; if(van++<300) nota("Game: shows %d, ready %d",etIdx,etReady); }
 if(!oCopiaE&&ed.sabe&&ed.idx>0&&VALE(101)&&!(etFuera>>EM_ARMAS&1)) armaHook(); /* it only listens: which model each weapon is a copy of */ int suelta=etSujeta(&ed),pausa=waitPause(t); Q c=pausa||suelta?0:persona(), e=c?ente(c):0; (void)etT_;
 V4 pos;SIZE_T got=0; int valid=c&&e&&ReadProcessMemory(GetCurrentProcess(),(void*)(c+0x50),&pos,16,&got)&&got==16;
 int r=0; if(suelta) puertaSuelta(&pt,ed.idx==1||ed.idx==3||!ed.listo); else r=puerta(&pt,t,pausa,c,e,valid,valid?pos.x:0,valid?pos.y:0,nRegion); esperaMov=pt.g.player!=0&&!pt.ready;
 if(pt.nuevo){ EnterCriticalSection(&cs); cf=ci; LeaveCriticalSection(&cs); nota(pt.g.player?"Campaign: player detected, waiting for movement; world edits OFF":"Campaign: player gone, world edits OFF"); if(!pt.g.player) agachado=0; else perfil(PF_JUGADOR); }
 if(pt.abre&&!pt.vuelve) etCae(); ed.dibuja=nCuadro>0||ed.sabe; ed.quien=pausa?pt.g.player!=0:c&&e; ed.abierta=r||(pausa&&pt.ready); ed.todo=etPlan.todo; ed.escena=r&&cine(0)>0; ed.fin=etFin; etDice(etCual(etAhora,&ed));
 if(!r){ if(suelta||!etPlan.todo) etCae(); proVacio(); crouchReady=0;tViva=0;eU=cU=vC=vU=0; return; }
 if(suelta) armaPausa=0; else if(pausa) armaPausa=t; if(pt.abre){ nota("Campaign: ready, world edits ON, one part at a time"); perfil(PF_TODO); if(!pt.vuelve) agaVuelve=1; /* another place, not back from the map */ }
 ticks++; tViva=t; if(raiz&&t-tRaiz>3000) raiz=0; eU=e; cU=c; vU=vC=0; leeq(e,&vU); leeq(c,&vC);
 if(__builtin_setjmp(salta)){ sigueDib(); if(hiloEs){ *hiloEs=hiloEra; hiloEs=0; } { char z[400]; int l=0,i; for(i=0;i<nPila;i++) l+=snprintf(z+l,400-l," %llx",pilaF[i]-BASE); nota("  from%s | %llx %llx %llx %llx",z,regF[0],regF[1],regF[2],regF[3]); } if(culpa>=0&&culpa<64&&(roto[culpa]+=nIgual?1:3)>=3){ /* in a version of the game that was not tried, the first failure is enough */ nota("Turned off by itself: %s (it failed, last at %llx)",culpa<NT?NOM[culpa]:PARTE[culpa-NT],dondeF-BASE); if(culpa<NT) quiero[culpa]=0; } else nota("Something failed at %llx doing %s, trying again",dondeF-BASE,culpa<0?"?":culpa<NT?NOM[culpa]:PARTE[culpa-NT]); culpa=-1; return; } dentro=1; Q ee=e;
 if(fallos<300){
  /* the next part, if it is its turn: each one with what it needs there. All of them but the ship, the sky, the options and the record work on his body */
  if(!etPlan.todo||etPlan.on!=(1u<<EM_N)-1){ static ULONGLONG tn; Q h_; culpa=-1; h_=cap(c); unsigned pu=1u<<EM_MUNDO|1u<<EM_TRUCOS|1u<<EM_CENSO|1u<<EM_GENTE; if(h_) pu|=(1u<<EM_MUNDO)-1; if(!(baEsta||!VALE(137))) pu&=~(1u<<EM_NAVAL); int k,era=etPlan.todo; if(!era||t-tn>500){ tn=t; long q=nCuadro; k=etToca(&etPlan,pu,q?q:ticks*ET_CUADROS); if(k>=0){ etMarca(k); nota("Stage: %s, %s",EM_Q[k],etFuera>>k&1?"stays off":"on"); } else if(etPlan.todo&&!era){ etMarca(-1); arrLlega(); nota("Stage: everything that can be on is on (%x)",etPlan.on&~etFuera); } else if(etPlan.todo) etMarca(-1); } }
  static B tuvo[NT]; if(ET(TRUCOS)) for(int i=0;i<NT;i++){ if(roto[i]>=3){ tuvo[i]=0; continue; } culpa=i; int q=(quiero[i]!=0&&!proOriginal())||((i==T_VIDA||i==T_INVIS||i==T_BVIDA)&&t<tSalvo); if(!q&&!tuvo[i]) continue; ee=e; // solo se deshace lo que pusimos nosotros
   if(i==T_VIDA){ if((E_INV(e)!=0)!=q) F_INV(&ee,q); } else if(i==T_BVIDA) barcoVida(c,q);
   else if(i==T_AIRE){ if((E_AIRE(e)!=0)!=q) F_AIRE(&ee,q); }
   else if(i==T_INVIS) invisible(q); else if(i==T_BINV) barcoInvis(c,q); else if(i==T_VIENTO) sinViento(c,q);
   tuvo[i]=q; }
#ifdef LAB
  { static ULONGLONG tl; if(t-tl>700){ tl=t; int l=snprintf(labo,sizeof labo,"inv=%d aire=%d barco=%llx pos=%.1f %.1f %.1f ",E_INV(e),E_AIRE(e),barco(c),*(float*)(c+0x50),*(float*)(c+0x54),*(float*)(c+0x58)); Q z=((Q(*)(Q))D(93))(objeto); l+=snprintf(labo+l,sizeof labo-l,"invis=%d ",z?*(B*)(z+0x48):-1); { Q a=barco(c); if(a){ Q s=((Q(*)(Q,int))D(55))(a,0); l+=snprintf(labo+l,sizeof labo-l,"bvisible=%d ",s?*(B*)(s+0x7e4):-1); s=((Q(*)(Q,Q))D(8))(a,((Q(*)(void))D(61))()); if(s) l+=snprintf(labo+l,sizeof labo-l,"viento=%d ",(*(B(***)(Q))s)[0x3b0/8](s)); } { Q t2=((Q(*)(Q))D(92))(objeto); l+=snprintf(labo+l,sizeof labo-l,"timon=%llx ",t2); if(t2)a=t2; } if(a){ Q s=((Q(*)(Q,int))D(56))(a,0); if(s) l+=snprintf(labo+l,sizeof labo-l,"binv=%d ",(*(B(***)(Q))s)[0x338/8](s)); } } for(int k=1;k<81;k++){ int n=0,m=0; ee=e; if(F_CUENTA(&ee,k,&n)==3) continue; ee=e; F_TOPE(&ee,k,&m); if(n||m) l+=snprintf(labo+l,sizeof labo-l,"%d=%d/%d ",k,n,m); } } }
#endif
  RM_A(RM_MIRA,rq); culpa=P_PROT; if(ET(PROT)&&roto[culpa]<3) proSigue(c,proHay(c,t),t); else if(etPlan.on>>EM_PROT&1) { int i_; for(i_=0;i_<PR_N;i_++) proNo[i_]=0; if(peleando(c)) agaPelea=t; }
  RM_A(RM_EM+EM_PROT,rq); culpa=P_CIVIL; if(ET(SIGILO)&&roto[culpa]<3) ciSigue(c,t); culpa=P_ESCENA; if(ET(ESCENA)&&roto[culpa]<3) escSigue(c,t,cine(0)); else esc_.fase=ES_JUEGO;
  RM_A(RM_EM+EM_ESCENA,rq); culpa=P_VIAJA; if(ET(MUNDO)&&roto[culpa]<3) sigue(c); RM_A(RM_EM+EM_MUNDO,rq); culpa=P_CAPUCHA; if(ET(CAPA)&&roto[culpa]<3){ cuidaCap(c); sigueGesto(c); if(cine(0)<=0&&!((Q(*)(Q))D(92))(objeto)) boT=t; } RM_A(RM_EM+EM_CAPA,rq); culpa=P_TODAS; if(ET(CAPA)&&roto[culpa]<3&&!lookId&&!proMar()) capTodas(c,quiero[T_CTOD]&&(cine(0)<=0||quiero[T_CCIN])); RM_A(RM_EM+EM_ROPA,rq); culpa=P_CARA; if(ET(CARA)&&roto[culpa]<3) disSigue(c); RM_A(RM_EM+EM_CARA,rq); culpa=P_GENTE; if(roto[culpa]<3){ if(ET(GENTE)){ llegan(c); if(quiero[T_SINR]) sinMarcas(c); } { static ULONGLONG ta; if(t-ta>200){ ta=t; if(peleando(c)){ tPelea=t; if(tRapido) normal("a fight started"); } } } if(!ET(CARA)||proMar()); else if(enCineLargo()&&abr.puesto) abrigo(c,0); else if(!lookId && calma() && entero(c))abrigo(c,quiero[T_ABRI]); RM_A(RM_EM+EM_GENTE,rq); { int era=culpa; culpa=P_SIGILO; if(ET(SIGILO)&&roto[P_SIGILO]<3) { V4 da,g; Q m; Q at=0; if(agaAnda(cap(c),donde(c),t,&da)&&leeq(c+0x18,&at)&&!at/* on a deck that moves he stays with it */&&!agaTapado&&!agaDentro&&!peleando(c)&&leeq(c+0x70,&m)&&m){ V4 p=donde(c),d={da.x-p.x,da.y-p.y,0,0},a=p; float l=sqrtf(d.x*d.x+d.y*d.y); if(l>.001f&&l<.3f){ d.x/=l;d.y/=l; a.z+=.7f; if(!rayo(m,a,d,l+.55f,&g)&&suelo(c,da,.6f,.7f,&g)&&fabsf(g.z-p.z)<.35f){ pon4(c,da); agaPuesto(da); } } } } if(ET(SIGILO)&&roto[P_SIGILO]<3){ V4 da,g; Q m; culpa=P_SIGILO; if(cabAnda(donde(c),t,&da)&&!peleando(c)&&cine(0)<=0&&leeq(c+0x70,&m)&&m){ V4 p=donde(c),d={da.x-p.x,da.y-p.y,0,0},a=p; float l=sqrtf(d.x*d.x+d.y*d.y); if(l>.001f&&l<.2f){ d.x/=l;d.y/=l; a.z+=.7f; if(!rayo(m,a,d,l+.5f,&g)&&suelo(c,da,.6f,.7f,&g)&&fabsf(g.z-p.z)<.35f){ pon4(c,da); cabPuesto(da); } } } } if(ET(TREPA)&&quiero[T_TREPA]&&roto[P_TREPA]<3&&proPuede(PR_TREPA)){ culpa=P_TREPA; trepaJuego(c,t); } culpa=era; } if(ET(ROPA)&&!proMar()){ if(enCine()||proPuede(PR_CAPA)) panuelo(c,panModo&&!lookId&&!enCine()); cuidaRopa(c); } if(ET(ARMAS)&&!proMar()) cuidaArmas(c); culpa=T_ROJA; if(ET(ROJA)&&roto[T_ROJA]<3) cuidaRojas(c); culpa=P_GENTE; if(ET(SIGILO)){ static ULONGLONG last; if(t-last>=100||agaPide||cargando||(tL1&&t-tL1<120)||agaSilba||reclama||prHaz){ last=t; unsigned states[16];int valid=estados(c,states);
 int hidden=valid && (states[0]&128); agaArma=valid && states[6]>>23&1;
 static int cover;
 { static int eraAga; if(eraAga!=agachado){ eraAga=agachado; rojaMueve=t; } } if(valid && !!hidden!=cover){cover=!!hidden; rojaMueve=t;nota("Native concealment: %s%s",cover?"enter":"leave",agachado?" (crouched by hand)":"");}
 crouchReady=0; culpa=P_SIGILO;
 if(roto[P_SIGILO]<3){ int p=agaPuede(valid&&entero(c),cine(0)>0,!!((Q(*)(Q))D(92))(objeto)); p=p&&proPuede(PR_AGA); if(agachado&&proNo[PR_AGA]) agaPor=NU_Q[nuCual(proNo[PR_AGA])]; { static ULONGLONG tce; if(quiero[T_ROT]&&t-tce>500){ tce=t; if(hayEnemigo(c,25)) agaCerca=t; } } if(p)crouchReady=t; { int po=postura(c,donde(c),t); if(po==PO_COLGADO&&cine(0)<=0) agaColg=t; { static int era_; V4 y_=donde(c); siYo=c; int algo=t-siTomaT<400&&siSitio(siToma,y_.x,y_.y); if(algo!=era_){ static int van_; era_=algo; if(van_++<400) nota(algo?"Action: the game has something for the button here (%x)":"Action: nothing more here (%x)",siToma); } agaLugar=poJunto||poTimon||(algo&&proV[PV_OFRECE]); } agaTapado=(hidden&&!agachado)||po!=PO_SUELO||agaLugar; if(agachado&&po==PO_BORDE&&puLee()==PU_ESTA){ agaPor="he is up on a point"; agaAlza=1; } if(agachado&&(poPegado||po==PO_COLGADO||po==PO_TREPA||po==PO_CAMAROTE)){ agaPor=poPegado?"at the door of the cabin":po==PO_CAMAROTE?"in the cabin":"he hangs or climbs"; agaAlza=1; } agaOculto=hidden; { int era_=culpa; culpa=P_RECLAMO; if(roto[P_RECLAMO]<3&&(agaCuelga||agaSilbaSi||prHaz)) reSigue(c,t); else reclama=0; culpa=era_; } } if(valid&&!agaTapado&&agaPuede(1,cine(0)>0,!!((Q(*)(Q))D(92))(objeto))) agaCasi=t; if(valid) agaAtasco(donde(c),t,(poAhora!=PO_SUELO&&poAhora!=PO_CAMAROTE)||peleando(c)||t-agaPelea<1500||t-siSono<1500||t-agaSono<1500); agaSigue(cap(c),c,p,t); { Q hc_=cap(c); cargaTeclas(t); cargaSigue(hc_,valid&&entero(c)&&proPuede(PR_CARGA)&&cine(0)<=0&&!((Q(*)(Q))D(92))(objeto),t); }
  /* what changes in him while he whistles, to know whether the game did it */ { static unsigned ua[16]; static int van; static ULONGLONG tw; if(aga.silb||t-agaSono<900) tw=t; if(valid&&tw&&t-tw<1200&&van<60){ char z[400]=""; int l=0,k; for(k=0;k<512&&l<370;k++) if((states[k/32]^ua[k/32])>>(k%32)&1) l+=snprintf(z+l,400-l,"%c%d ",states[k/32]>>(k%32)&1?'+':'-',k); if(l){ van++; nota("  whistle states %s",z); } } if(valid) memcpy(ua,states,64); } }
 culpa=P_GENTE; RM_A(RM_EM+EM_SIGILO,rq); } } } culpa=P_CIELO; if(ET(MUNDO)&&roto[culpa]<3) cielo(c); culpa=P_CUENTA; if(ET(MUNDO)&&roto[culpa]<3) lleva(c); RM_A(RM_EM+EM_MUNDO,rq); culpa=P_EMPUJA; if(ET(GENTE)&&roto[culpa]<3) sinEmpujar(c); culpa=P_SOCIO; if(ET(GENTE)&&roto[culpa]<3) socios(c,quiero[T_SOCIO]); culpa=P_OBJETIVO;
#ifdef LAB
  labPiezas(c);
#endif
  { static LONG dh; if(huecos!=dh){ dh=huecos; if(dh<20) nota("The game read an empty entry of its graphics list: skipped (%d)",(int)dh); } }
  { static ULONGLONG ts_; static V4 ps; if(ET(CENSO)&&quiero[T_SES]&&t-ts_>=100){ float v=0; V4 p=donde(c); unsigned es[16]; int oc=estados(c,es)&&(es[0]&128), ti=poAlTimon=!!((Q(*)(Q))D(92))(objeto); if(ts_&&t-ts_<600) v=lejos(p,ps)*1000/(t-ts_); ps=p; ts_=t; sesMundo(ti?"at the helm":poAhora!=PO_SUELO?PO_N[poAhora]:agachado?"crouched":v>3.7f?"running":v>.4f?"walking":"standing",peleando(c),cine(0)>0,oc,p.x,p.y,p.z,v,lookId,ropaK); } }
  if(ET(CENSO)&&quiero[T_SES]){ memoria(t); acTic(t); int era_=culpa; culpa=P_CENSO; if(roto[P_CENSO]<3&&edicion>1) censo(c,t); culpa=era_; zonaSigue(c,t,!!((Q(*)(Q))D(92))(objeto)); } if(verSi()) poMira(); verEstados(c); if(t-tPide<1500){ static ULONGLONG tb; if(t-tb>250){ tb=t; buscaBarco(c,barco(c)); } }
  static ULONGLONG tm; while(cf<ci&&etPlan.todo){ Orden o=cola[cf%32]; cf++; culpa=-1; hazlo(&o,c,e); tm=0; } culpa=P_COSAS;
  RM_A(RM_EM+EM_CENSO,rq); culpa=P_NAVAL; if(ET(NAVAL)&&roto[culpa]<3) baSigue(c,t); RM_A(RM_EM+EM_NAVAL,rq); culpa=P_UNA; if(ET(UNA)&&roto[culpa]<3){ unaSigue(c,t); if(!proMar()) soSigue(c,t); } if(ET(UNA)&&roto[P_UNA]<3) taSigue(c,e,t); if(ET(ARMAS)&&roto[P_UNA]<3&&!proMar()) cuSigue(e,t); RM_A(RM_EM+EM_UNA,rq); culpa=P_COSAS;
  if(ET(TRUCOS)&&quiero[T_MUNI]&&roto[T_MUNI]<3&&t-tM>500){ tM=t; rellena(e); }
  if(ET(TRUCOS)&&t-tm>600){ tm=t; for(int i=0;i<6;i++){ int n=0; ee=e; F_CUENTA(&ee,MAT[i],&n); hayMat[i]=n; n=0; ee=e; if(F_TOPE(&ee,MAT[i],&n)==3) n=0; topeMat[i]=n; } }
 }
 RM_A(RM_EM+EM_TRUCOS,rq);  culpa=-1; dentro=0; }

/* ---- enganches ---- */
static void auSirve(void); static DWORD WINAPI vcHilo(void*); static BOOL (WINAPI*rP)(LPMSG,HWND,UINT,UINT,UINT); static int traga(LPMSG); static BOOL WINAPI mP(LPMSG m,HWND w,UINT a,UINT b,UINT c){
#ifdef LAB
 { static DWORD t; if(t!=GetCurrentThreadId()){ t=GetCurrentThreadId(); nota("mP thread %lu",t); } }
#endif
  nP++; auSirve(); trabaja(); BOOL y=rP(m,w,a,b,c); if(y&&m&&m->message==WM_QUIT&&!etFin){ InterlockedExchange(&etFin,1); etDice(ET_FIN); etCae(); } if(y&&(c&PM_REMOVE)) { RM_DE(rt); traga(m); RM_A(RM_TECLAS,rt); } return y; }
static void*pon(Q a,void*f){ void*v=*(void**)a; DWORD o; VirtualProtect((void*)a,8,PAGE_READWRITE,&o); *(void*volatile*)a=f; VirtualProtect((void*)a,8,o,&o); return v; }
static void miosAqui(void){ static volatile LONG ya; Q c; if(!tViva || !etPlan.todo || GetTickCount64()-tViva>300 || malas>2||dentro||InterlockedExchange(&ya,1)) return; c=persona(); if(c){ if(__builtin_setjmp(salta)){ malas++; char z[400]; int l=0,i; for(i=0;i<nPila;i++) l+=snprintf(z+l,400-l," %llx",pilaF[i]); nota("Mine: fault at %llx from%s | %llx %llx %llx %llx",dondeF,z,regF[0],regF[1],regF[2],regF[3]); } else { dentro=1; despierta(); compania(c);
#ifdef LAB
 if(pideCasa){ int i; static V4 A0; if(pideCasa==1) A0=donde(c); for(i=0;i<16&&pideCasa==2;i++){ Q e=mioVivo(i); if(e) pon4(e,A0); } pideCasa=0; }
 if(pideFuera){ int i; pideFuera=0; for(i=0;i<16;i++){ Q e=mioVivo(i); if(e){ nota("  out %d",i); ((void(*)(Q))D(16))(e); } } }
 if(pideVen){ int i,n=pideVen; pideVen=0; for(i=0;i<16;i++){ Q e=mioVivo(i),ac=e?actor(e):0; if(ac) nota("  goes %d",ve(ac,c,n%100,n/100%100,n/10000)); } }
 if(pideCf){ int i,j; pideCf=0; for(i=0;i<16;i++){ Q e=mioVivo(i),ac=e?actor(e):0,o=0; if(!ac) continue; if(MIO[i].bando==2) o=c; else for(j=0;j<16;j++) if(MIO[j].bando==2&&mioVivo(j)&&(pideCfN!=1||j)) o=mioVivo(j); if(o) nota("  fight %d vs %llx: %d",i,o,pelea(e,ac,o)); } }
#endif
 } dentro=0; } ya=0; }
static void naceAqui(void){ static volatile LONG ya; Q c; if(!tViva || !etPlan.todo || GetTickCount64()-tViva>300 || !nacen||dentro||InterlockedExchange(&ya,1)) return; c=persona(); if(c){ if(__builtin_setjmp(salta)){ malas++; { char z[400]; int l=0,i; for(i=0;i<nPila;i++) l+=snprintf(z+l,400-l," %llx",pilaF[i]); nota("Birth: fault at %llx from%s | %llx %llx %llx %llx",dondeF,z,regF[0],regF[1],regF[2],regF[3]); } if(hiloEs){ *hiloEs=hiloEra; hiloEs=0; } naceDeja(); } else { dentro=1; naceSigue(c); } dentro=0; } ya=0; }
/* once per frame, just before the game shares out the work of everybody's head: the right moment for adding people */
#ifdef LAB
static Q (*oRH)(Q,Q); static Q hRH(Q h,Q b){ static volatile LONG nR; if(nR<14){ void*p[24]; char z[600]; int i,l=0,n; InterlockedIncrement(&nR); n=RtlCaptureStackBackTrace(1,24,p,0); for(i=0;i<n;i++) l+=snprintf(z+l,600-l," %llx",(Q)p[i]); nota("REACT ON %llx:%s",h,z); } return oRH(h,b); }
static Q (*oCC)(Q,Q,Q,Q); static Q hCC(Q h,Q b,Q x,Q y){ static volatile LONG nR; if(nR<12){ void*p[24]; char z[600]; int i,l=0,n; InterlockedIncrement(&nR); n=RtlCaptureStackBackTrace(1,24,p,0); for(i=0;i<n;i++) l+=snprintf(z+l,600-l," %llx",(Q)p[i]); retrato("CONFLICT ON",h,0xf8); nota("  of %llx:%s",persona(),z); } return oCC(h,b,x,y); }
static Q (*oCL)(Q,Q,Q,Q); static Q hCL(Q h,Q b,Q x,Q y){ static volatile LONG nR; Q r=oCL(h,b,x,y); if(nR<10){ void*p[30]; char z[800]; int i,l=0,n; InterlockedIncrement(&nR); n=RtlCaptureStackBackTrace(1,30,p,0); for(i=0;i<n;i++) l+=snprintf(z+l,800-l," %llx",(Q)p[i]); retrato("CLONED",h,0xf8); nota("  into %llx args %llx %llx by:%s",r,b,x,z); } return r; }
static Q (*oNC)(Q,Q,Q,Q); static Q hNC(Q h,Q b,Q x,Q y){ static volatile LONG nR; Q r=oNC(h,b,x,y); if(nR<10){ void*p[30]; char z[800]; int i,l=0,n; InterlockedIncrement(&nR); n=RtlCaptureStackBackTrace(1,30,p,0); for(i=0;i<n;i++) l+=snprintf(z+l,800-l," %llx",(Q)p[i]); nota("NEW CONFLICT %llx by:%s",r,z); } return r; }
static Q (*oFi)(Q,Q); static Q hFi(Q P, Q e){ static volatile LONG nF; Q r=oFi(P,e); if(nF<60&&(leei(e+0xd0)&0x1ff)==0xa){ int k,n; Q l=0; InterlockedIncrement(&nF); n=*(unsigned short*)(P+0x192); leeq(P+0x188,&l); nota("FICHA kind %x of %llx, %d things",leei(e+0xd0),e,n); for(k=0;k<n&&k<8;k++){ Q o=0; retrato("  thing",l+k*0x28,0x28); leeq(l+k*0x28,&o); if(o) retrato("    ",o,0x128); } } return r; }
#endif
#define VT_IA (D(102)+8)   /* once per region: writes down what has to be done in every frame */
#define F_REPARTE D(24) /* one of those things: the first of everybody's heads */
static Q (*oRep)(Q,Q,Q,Q); static Q hRep(Q a,Q b,Q c,Q d){
#ifdef LAB
 { static LONG n; static DWORD t; n++; if(GetTickCount()-t>10000){ nota("ai frame %ld thread %lu number %d",n,GetCurrentThreadId(),miHilo()?*miHilo():-1); t=GetTickCount(); } }
#endif
 mundoIA=a; naceAqui(); miosAqui(); return oRep(a,b,c,d); }
static Q (*oIA)(Q,Q,Q,Q); static Q hIA(Q a,Q b,Q c,Q d){ Q r=oIA(a,b,c,d),x; InterlockedIncrement(&nRegion); int k,n=0; oRep=(void*)F_REPARTE; for(k=0;k<0x1400;k+=8) if(leeq(a+k,&x)&&x==F_REPARTE){ *(Q*)(a+k)=(Q)hRep; n++; } nota("Region: %d",n); return r; }
static void (*rA)(Q,Q); static void mA(Q o,Q c){
#ifdef LAB
 { static int v; static DWORD t; if(t!=GetCurrentThreadId()||++v==300){ t=GetCurrentThreadId(); nota("mA thread %lu (%d)",t,v); } }
#endif
 objeto=o; rA(o,c);
#ifdef LAB
 { static LONG n; static DWORD t; n++; if(GetTickCount()-t>5000){ nota("mA calls %ld",n); t=GetTickCount(); n=0; } }
#endif
 }

static void busca(void){ char*x=0; MEMORY_BASIC_INFORMATION m; static B b[1<<20]; while(VirtualQuery(x,&m,sizeof m)==sizeof m){ if(m.State==MEM_COMMIT&&m.Type==MEM_PRIVATE&&m.Protect==PAGE_READWRITE) for(SIZE_T o=0;o<m.RegionSize;o+=sizeof b){ SIZE_T r=0,k=m.RegionSize-o<sizeof b?m.RegionSize-o:sizeof b; if((B*)m.BaseAddress+o<=b+sizeof b&&(B*)m.BaseAddress+o+k>=b) continue; ReadProcessMemory(GetCurrentProcess(),(char*)m.BaseAddress+o,b,k,&r); for(SIZE_T i=0;i+0x20<=r;i+=16) if(*(Q*)(b+i)==VT){ Q p=(Q)m.BaseAddress+o+i,a=objeto; objeto=p; if(persona()) return; objeto=a; } } x=(char*)m.BaseAddress+m.RegionSize; } }

/* ---- teclas y aviso dentro del juego ---- */
static HWND juego,av; static wchar_t aviso[128]; static ULONGLONG hasta; static int idi;
static BOOL CALLBACK mia(HWND w,LPARAM l){ DWORD p; GetWindowThreadProcessId(w,&p); if(p==GetCurrentProcessId()&&w!=av&&IsWindowVisible(w)){ wchar_t k[40]=L""; GetClassNameW(w,k,40); if(wcsstr(k,L"Console")) return TRUE; /* the console another mod opened, not the game */ RECT r; GetClientRect(w,&r); if(r.right>600){ juego=w; return FALSE; } } return TRUE; }
static LRESULT CALLBACK pinta(HWND w,UINT m,WPARAM a,LPARAM b){ if(m==WM_PAINT){ PAINTSTRUCT p; HDC d=BeginPaint(w,&p); RECT r; GetClientRect(w,&r); HBRUSH f=CreateSolidBrush(RGB(14,21,27)),o=CreateSolidBrush(RGB(192,36,28)); FillRect(d,&r,f); RECT t=r; t.right=r.bottom/11; FillRect(d,&t,o); DeleteObject(f); DeleteObject(o); HFONT h=CreateFontW(-r.bottom*42/100,0,0,0,600,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI"),v=SelectObject(d,h); SetBkMode(d,TRANSPARENT); SetTextColor(d,RGB(239,244,246)); r.left=r.bottom/3; DrawTextW(d,aviso,-1,&r,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX); SelectObject(d,v); DeleteObject(h); EndPaint(w,&p); return 0; } if(m==WM_NCHITTEST) return HTTRANSPARENT; return DefWindowProcW(w,m,a,b); }
static int menuTecla(int); static void avisa(const wchar_t*x){ wcsncpy(aviso,x,127); if(!juego||!IsWindow(juego)) return; RECT r; GetClientRect(juego,&r); POINT p={0,0}; ClientToScreen(juego,&p); int al=r.bottom/20; if(al<34) al=34; HDC d=GetDC(av); HFONT h=CreateFontW(-al*42/100,0,0,0,600,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI"),v=SelectObject(d,h); SIZE z={300,0}; GetTextExtentPoint32W(d,aviso,wcslen(aviso),&z); SelectObject(d,v); DeleteObject(h); ReleaseDC(av,d); int an=z.cx+al*3/4;
 SetWindowPos(av,HWND_TOPMOST,p.x+(r.right-an)/2,p.y+r.bottom/9,an,al,SWP_NOACTIVATE|SWP_SHOWWINDOW); InvalidateRect(av,0,TRUE); UpdateWindow(av); hasta=GetTickCount64()+2200; }
static const struct{int t;signed char k;const char*o;int n;B x;}TEC[]={{VK_NUMPAD1,T_VIDA,0,0,0},{VK_NUMPAD2,T_MUNI,0,0,1},{VK_NUMPAD3,T_INVIS,0,0,2},{VK_NUMPAD4,T_AIRE,0,0,3},{VK_NUMPAD5,T_BINV,0,0,4},{VK_NUMPAD6,T_VIENTO,0,0,5},{VK_NUMPAD7,-1,"obj1",10000,6},{VK_NUMPAD8,-1,"curar",1,7},{VK_NUMPAD9,-1,"equipo",1,8}};
static DWORD WINAPI teclas(void*z){ (void)z; static const WORD LG[]={LANG_ENGLISH,LANG_SPANISH,LANG_PORTUGUESE,LANG_FRENCH,LANG_ITALIAN,LANG_GERMAN,LANG_POLISH,LANG_RUSSIAN,LANG_CHINESE}; for(int i=0;i<9;i++) if(PRIMARYLANGID(GetUserDefaultUILanguage())==LG[i]) idi=i;
 WNDCLASSW c={0}; c.lpfnWndProc=pinta; c.hInstance=yo; c.lpszClassName=L"RogueOverhaulAviso"; RegisterClassW(&c); av=CreateWindowExW(WS_EX_TOPMOST|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT|WS_EX_LAYERED,c.lpszClassName,L"",WS_POPUP,0,0,10,10,0,0,yo,0); SetLayeredWindowAttributes(av,0,235,LWA_ALPHA); B antes[16]={0};
 for(;;){ MSG m; while(PeekMessageW(&m,0,0,0,PM_REMOVE)) DispatchMessageW(&m); if(hasta&&GetTickCount64()>hasta){ hasta=0; ShowWindow(av,SW_HIDE); }
  if(!juego||!IsWindow(juego)){ juego=0; EnumWindows(mia,0); } if(juego&&GetForegroundWindow()==juego&&(GetAsyncKeyState(VK_LSHIFT)&0x8000)&&((GetAsyncKeyState('W')|GetAsyncKeyState('A')|GetAsyncKeyState('S')|GetAsyncKeyState('D'))&0x8000)) tCorre=GetTickCount64(); if(juego&&GetForegroundWindow()==juego) for(unsigned i=0;i<sizeof TEC/sizeof*TEC;i++){ B y=(GetAsyncKeyState(TEC[i].t)&0x8000)!=0; if(y&&!antes[i]&&!menuTecla(i)){ wchar_t x[128]; if(TEC[i].k>=0){ int n=!quiero[(int)TEC[i].k]; quiero[(int)TEC[i].k]=n; if(TEC[i].k==T_VIDA) quiero[T_BVIDA]=n; _snwprintf(x,127,L"%ls: %ls",TXT[TEC[i].x][idi],SN[!n][idi]); avisa(x); } else { pide(TEC[i].o,TEC[i].n); if(TEC[i].x==6) _snwprintf(x,127,L"%ls +%d",TXT[6][idi],TEC[i].n); else _snwprintf(x,127,L"%ls",TXT[TEC[i].x][idi]); avisa(x); } } antes[i]=y; }
  Sleep(25); } return 0; }

#include "menu.h"
#include "zonas.h"
#include "piezas.h"
static double sesVel(void){ return vel; }
static double velMenu(void){ return VELN[MUNDO[2].val]; }
static double velPuesta(void){ return enCineLargo()?1:velMenu(); }
/* ---- conversacion con el launcher ---- */
static int di(char*s,int z,char*o){ char q[24]="",v[24]=""; int n=0; int k=sscanf(o,"%23s %23s %d",q,v,&n);
 if(k>=3&&!strcmp(q,"pon")){ for(int i=0;i<NT;i++) if(!strcmp(v,NOM[i])){ quiero[i]=n; if(i==T_VIDA) quiero[T_BVIDA]=n; } }
 else if(k>=2&&!strcmp(q,"haz")) pide(v,n);
#ifdef LAB
 else if(k>=2&&!strcmp(q,"lab")) labOrden(v,n);
 else if(k>=1&&!strcmp(q,"cine")){ int l=0,j,u; Q m,L,o,x; labo[0]=0; if(leeq(CINE,&m)&&m&&leeq(m+0x10,&L)){ int c=leei(m+0x18)>>16&0xffff; l=snprintf(labo,1500,"n=%d ",c); for(j=0;j<c&&j<60&&l<1300;j++) if(leeq(L+j*8,&o)&&o){ if(leei(o+0x21c)==2&&!n) continue; l+=snprintf(labo+l,1500-l,"[%llx vt%llx e%d %.1f..%.1f t%.1f ",o&0xffffff,(leeq(o,&x),x&0xffffff),leei(o+0x21c),leef(o+0x168),leef(o+0x16c),leef(o+0x234)); char ya[200]=""; for(u=0x20;u<0x3a0&&l<1300;u+=8){ Q a,e,t2,nm; int cu; if(!leeq(o+u,&a)||a<0x10000) continue; cu=leei(o+u+8)>>16&0xffff; if(cu<1||cu>200) continue; for(int w=0;w<cu&&w<12;w++){ if(!leeq(a+w*8,&e)||!leeq(e,&t2)||t2<0x142351000ull||t2>0x142cff000ull||!leeq(t2+0x28,&nm)) break; B c8[8]; Q dd=0; SIZE_T r9; if(!ReadProcessMemory(GetCurrentProcess(),(void*)nm,c8,8,&r9)||c8[0]!=0x48||c8[1]!=0x8b||c8[2]!=0x05) break; leeq(nm+7+*(int*)(c8+3),&dd); char s9[40]=""; Q ps; if(!leeq(dd+0x18,&ps)||!ReadProcessMemory(GetCurrentProcess(),(void*)ps,s9,39,&r9)) break; s9[30]=0; if(!strstr(ya,s9)&&strlen(ya)<160){ strcat(ya,s9); l+=snprintf(labo+l,1500-l,"%x:%s*%d ",u,s9,cu); } } } l+=snprintf(labo+l,1500-l,"] "); } } nota("%s",labo); }
#endif
 Q c=persona(); int l=snprintf(s,z,"{\"v\":2,\"partida\":%s,\"cola\":%ld,\"ultimo\":\"%s\",\"fallos\":%ld,\"ticks\":%ld",c?"true":"false",ci-cf,ult,fallos,ticks); for(int i=0;i<NT;i++) l+=snprintf(s+l,z-l,",\"%s\":%ld",NOM[i],quiero[i]); for(int i=0;i<6;i++) l+=snprintf(s+l,z-l,",\"n%d\":%ld",MAT[i],hayMat[i]);
#ifdef LAB
 l+=snprintf(s+l,z-l,",\"obj\":\"%llx\",\"nP\":%ld",objeto,nP);
 l+=snprintf(s+l,z-l,",\"menu\":\"%ld cat %d sel %d idi %d/%d vel %g pad %d\"",abierto,cat,sel[cat],mi,IDIOMA_JUEGO,vel,usaMando); if(k==1) l+=snprintf(s+l,z-l,",\"lab\":\"%s\"",labo);
#endif
 l+=snprintf(s+l,z-l,"}\n"); return l; }
static DWORD WINAPI tubo(void*z){ for(;;){ HANDLE p=CreateNamedPipeA(TUBO,PIPE_ACCESS_DUPLEX,PIPE_TYPE_BYTE|PIPE_REJECT_REMOTE_CLIENTS,2,4096,4096,0,0); if(p==INVALID_HANDLE_VALUE){ Sleep(2000); continue; } if(ConnectNamedPipe(p,0)||GetLastError()==ERROR_PIPE_CONNECTED){ char b[256],r[4096]; int u=0; DWORD n; while(u<255&&ReadFile(p,b+u,1,&n,0)&&n){ if(b[u]=='\n'){ b[u]=0; int l=di(r,sizeof r,b); if(!WriteFile(p,r,l,&n,0)) break; u=0; } else u++; } } FlushFileBuffers(p); DisconnectNamedPipe(p); CloseHandle(p); } }
static DWORD WINAPI hilo(void*z){ (void)z;
 perfil(PF_CARGA); InitializeCriticalSection(&cs); notaVa=sesOye; buscaHueco(); AddVectoredExceptionHandler(1,veh); traeTodo(); deEntrada(); arrEmpieza(); etEmpieza(); if(arrNivel>1) return 0; ficha(); menuPrepara(); pzEmpieza(); /* before touching anything: if it closes, this is already written */ CreateThread(0,0,tubo,0,0,0); CreateThread(0,0,teclas,0,0,0); CreateThread(0,0,menuHilo,0,0,0); CreateThread(0,0,vcHilo,0,0,0);
 /* the menu opens in any case */
 buscaTodo(); perfil(PF_BUSCA);
  if(!nFalta) agaPrepara();
 if(nFalta){ nota("Incomplete game match: gameplay hooks disabled"); return 0; }
 if(!arrNivel&&edicion>1){ const B*m_=(const B*)GetModuleHandleA(0); const IMAGE_NT_HEADERS*n_=(const void*)(m_+((const IMAGE_DOS_HEADER*)m_)->e_lfanew); const IMAGE_SECTION_HEADER*s_=IMAGE_FIRST_SECTION(n_); siBusca(m_+s_->VirtualAddress,s_->Misc.VirtualSize); ciBusca(m_+s_->VirtualAddress,s_->Misc.VirtualSize); }
 if(arrNivel){ nota("Ready, without the world"); return 0; }
#ifdef LAB
 oCL=pon(0x142a8b720+8*3,hCL); oNC=pon(0x143153e58+0x30,hNC); oCC=pon(0x142a8b720+8*8,hCC); oRH=pon(0x142ac9280+8*8,hRH); oFi=pon(0x1429c9eb0+8*21,hFi); pon(0x1429c9fd0+8*21,hFi); pon(0x1429ca0f0+8*21,hFi);
#endif
 rP=pon(D(96),mP); rA=pon(VT+8*15,mA); /* The stock pause pages own their data. Queue edits until live gameplay. */ oIA=pon(VT_IA,hIA); nota("r34: native pause pages; inventory edits deferred until gameplay"); CreateThread(0,0,hiloMapa,0,0,0);
 oNext=pon(D(98),hNext); nota("Ready"); perfil(PF_LISTO);
 for(;;){ if(!persona()) busca(); Sleep(persona()?2000:4000); } }
/* the game itself, whatever its file is called: a big 64-bit program with the video library of the game */
static int esElJuego(void){ B*h=(B*)GetModuleHandleA(0); IMAGE_NT_HEADERS64*n=(void*)(h+((IMAGE_DOS_HEADER*)h)->e_lfanew); char e[MAX_PATH],*b; GetModuleFileNameA(0,e,sizeof e); b=strrchr(e,'\\'); return n->OptionalHeader.SizeOfImage>0x2000000&&(GetModuleHandleA("binkw64.dll")||(b&&!_stricmp(b+1,"ACC.exe"))); }
BOOL WINAPI DllMain(HINSTANCE h,DWORD r,void*z){ if(r==DLL_PROCESS_ATTACH){ yo=h; GetModuleFileNameA(h,dir,sizeof dir); char*b=strrchr(dir,'\\'); if(b)b[1]=0; char mx[64]; snprintf(mx,64,"RogueDebugMenu%lu",GetCurrentProcessId()); CreateMutexA(0,0,mx); if(GetLastError()!=ERROR_ALREADY_EXISTS&&esElJuego()){ auEmpieza(); CreateThread(0,0,hilo,0,0,0); } DisableThreadLibraryCalls(h); } else if(r==DLL_PROCESS_DETACH){ ceCuenta(); if(!cajaG){ etAhora=ET_FIN; etMarca(-1); } cajaPon("END\tthe game closed"); if(arrF[0]&&!arrListo&&!cajaG) arrPon('c'); } return TRUE; }
