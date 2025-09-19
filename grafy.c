#include "scanner.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 10
#define INFTY 1.0e38
FILE *f;
typedef struct eelem {
  int w1, w2;
  float waga;
  struct eelem *nast;
} eelem;

typedef struct vertex {
  char nazwa[MAXN + 1];
  float x, y;
  float d;
  int p;
  int kolor;
  int f;
  int b;
  char tag;
  eelem *ls;
} vertex;

typedef struct graf {
  int maxnv, nv, ne;
  vertex *v;
} graf;

graf *UtworzPusty(int maxnv) {
  graf *g;

  if ((g = malloc(sizeof(graf)))) {
    memset(g, 0, sizeof(graf));
    g->maxnv = maxnv;
    if (!(g->v = malloc(maxnv * sizeof(vertex)))) {
      free(g);
      return NULL;
    }
    memset(g->v, 0, maxnv * sizeof(vertex));
  }
  return g;
} /*UtworzPusty*/

void WypiszGraf(graf *g) {
  int i;
  eelem *e;

  printf("nv = %d, ne = %d\n", g->nv, g->ne);
  for (i = 0; i < g->nv; i++) {
    printf("%s:", g->v[i].nazwa);
    for (e = g->v[i].ls; e; e = e->nast)
      printf("%s, %f, ", g->v[e->w2].nazwa, e->waga);
    printf("\n");
  }
} /*WypiszGraf*/

static int myReadInputFile(scanner *sc, int buflength, char *buffer) {
  return fread(buffer, 1, buflength, f);
} /*myReadInputFile*/

void CloseInputFile(scanner *sc) {
  fclose(f);
  ShutDownScanner(sc);
} /*CloseInputFile*/

boolean OpenInputFile(scanner *sc, const char *filename) {
  memset(sc, 0, sizeof(scanner));
  f = fopen(filename, "r+");
  if (InitScanner(sc, 0, NULL, MAX_NAME_LENGTH, NULL, myReadInputFile)) {
    GetNextSymbol(sc);
    return true;
  } else {
    CloseInputFile(sc);
    return false;
  }
} /*OpenInputFile*/

boolean UtworzNowyWierzcholek(graf *g, const char *name, int *nv) {
  int i, k;

  if (g->nv >= g->maxnv)
    return false;
  k = g->nv;
  for (i = 0; i < k; i++) {
    if (!strcmp(name, g->v[i].nazwa)) {
      k = i;
      break;
    }
  }
  if (g->v[k].tag)
    return false;
  g->v[k].tag = true;
  strncpy(g->v[k].nazwa, name, MAXN);
  *nv = k;
  return true;
} /*UtworzNowyWierzcholek*/

boolean CzytajLiczbe(scanner *sc, float *x) {
  int sgn;

  if (sc->nextsymbol == SYMB_PLUS) {
    sgn = +1;
    GetNextSymbol(sc);
  } else if (sc->nextsymbol == SYMB_MINUS) {
    sgn = -1;
    GetNextSymbol(sc);
  } else
    sgn = +1;
  if (sc->nextsymbol != SYMB_INTEGER && sc->nextsymbol != SYMB_FLOAT)
    return false;
  *x = sgn * sc->nextfloat;
  GetNextSymbol(sc);
  return true;
} /*CzytajLiczbe*/

boolean CzytajPunkt(scanner *sc, float *x, float *y) {
  GetNextSymbol(sc);
  if (!CzytajLiczbe(sc, x))
    return false;
  if (sc->nextsymbol != SYMB_COMMA)
    return false;
  GetNextSymbol(sc);
  if (!CzytajLiczbe(sc, y))
    return false;
  if (sc->nextsymbol != SYMB_RPAREN)
    return false;
  GetNextSymbol(sc);
  return true;
} /*CzytajPunkt*/

boolean DodajKrawedz(scanner *sc, graf *g, int wp) {
  int wk, i;
  eelem *kr;
  float waga;

  for (i = 0; i < g->nv; i++) {
    if (!strcmp(sc->nextname, g->v[i].nazwa)) {
      wk = i;
      goto proceed;
    }
  }
  if (g->nv >= g->maxnv)
    return false;
  wk = g->nv++;
  g->v[wk].tag = false;
  strncpy(g->v[wk].nazwa, sc->nextname, MAXN);

proceed:
  GetNextSymbol(sc);
  if (!CzytajLiczbe(sc, &waga))
    return false;
  if (!(kr = malloc(sizeof(eelem))))
    return false;
  kr->w1 = wp;
  kr->w2 = wk;
  kr->waga = waga;
  kr->nast = g->v[wp].ls;
  g->v[wp].ls = kr;
  return true;
} /*DodajKrawedz*/

boolean CzytajOpisWierzcholka(scanner *sc, graf *g) {
  int nv;

  if (sc->nextsymbol != SYMB_IDENT || strcmp(sc->nextname, "v"))
    return false;
  GetNextSymbol(sc);
  if (sc->nextsymbol != SYMB_STRING)
    return false;
  if (!UtworzNowyWierzcholek(g, sc->nextname, &nv))
    return false;
  if (nv == g->nv)
    g->nv++;
  GetNextSymbol(sc);
  if (sc->nextsymbol == SYMB_LPAREN) {
    if (!CzytajPunkt(sc, &g->v[nv].x, &g->v[nv].y))
      return false;
  } else {
    g->v[nv].x = g->v[nv].y = 0.0;
  }
  if (sc->nextsymbol != SYMB_COLON)
    return false;
  GetNextSymbol(sc);
  while (sc->nextsymbol == SYMB_STRING) {
    DodajKrawedz(sc, g, nv);
    if (sc->nextsymbol == SYMB_COMMA)
      GetNextSymbol(sc);
    else
      break;
  }

  return true;
} /*CzytajOpisWierzcholka*/

char SprawdzGraf(graf *g) {
  int i;
  eelem *e;

  for (i = 0; i < g->nv; i++) {
    if (!g->v[i].tag)
      return false;
    for (e = g->v[i].ls; e; e = e->nast) {
      if (e->w1 != i || e->w2 < 0 || e->w2 >= g->nv)
        return false;
    }
  }
  return true;
} /*SprawdzGraf*/
scanner sc;
graf *CzytajGraf1(const char *fn, int maxnv) {
  graf *g;

  if (OpenInputFile(&sc, fn)) {
    g = UtworzPusty(maxnv);
    while (CzytajOpisWierzcholka(&sc, g))
      ;
    if (sc.nextsymbol != SYMB_EOF)
      goto failure;
    CloseInputFile(&sc);
  }
  return g;

failure:
  // CloseInputFile ( &sc );
  return NULL;
} /*CzytajGraf1*/
void FreeEdgeList(eelem *edge) {
  eelem *current = edge;
  while (current != NULL) {
    eelem *next = current->nast;
    free(current);
    current = next;
  }
}
void ZwolnijGraf(graf *g) {
  if (g != NULL) {
    for (int i = 0; i < g->nv; i++) {
      FreeEdgeList(g->v[i].ls);
    }
    free(g->v);
    free(g);
  }
}

boolean InitSingleSource(graf *g, int u) {
  int i;
  if (u < 0 || u >= g->nv)
    return false;
  for (i = 0; i < g->nv; i++) {
    g->v[i].p = -1;
    g->v[i].d = INFTY;
  }
  g->v[u].d = 0.0;
  return true;

} /*InitSingleSource*/
void Relax(graf *g, eelem *kr) {
  int wp, wk;
  wp = kr->w1;
  wk = kr->w2;
  if (g->v[wk].d > g->v[wp].d + kr->waga) {
    g->v[wk].d = g->v[wp].d + kr->waga;
    g->v[wk].p = wp;
  }
} /*Relax*/
boolean BellmanFord(graf *g, int u) {
  int i, j, wp, wk;
  eelem *k;
  if (!InitSingleSource(g, u))
    return false;
  for (i = 1; i < g->nv; i++)
    for (j = 0; j < g->nv; j++)
      for (k = g->v[j].ls; k; k = k->nast)
        Relax(g, k);
  for (j = 0; j < g->nv; j++)
    for (k = g->v[j].ls; k; k = k->nast) {
      wp = k->w1;
      wk = k->w2;
      if (g->v[wk].d > g->v[wp].d + k->waga) {
        printf("W grafie jest ujemny cykl\n");
        return false;
      }
    }
  return true;
} /*BellmanFord*/
void WypiszNajkrotszeSciezki(graf *g) {
  /*Najkrotsze drogi z wybranego wierzcholka do poszczegolnych wierzcholkow*/
  /* Z A do A 0
   * Z A do B 1
   * Z A do C 2
   * Z A do E 3, bo z A do C do E
   */
  int i;
  printf("\n");
  for (i = 0; i < g->nv; i++) {
    printf("%s: %f, %s\n", g->v[i].nazwa, g->v[i].d,
           g->v[i].p == -1 ? "" : g->v[g->v[i].p].nazwa);
  }
  printf("\n");
} /*WypiszNajkrotszeSciezki*/
int licznik;
void rDFS(graf *g, int i) {
  eelem *e;
  g->v[i].kolor = 1;
  g->v[i].b = licznik++;
  for (e = g->v[i].ls; e; e = e->nast) {
    if (g->v[e->w2].kolor == 0) {
      rDFS(g, e->w2);
    }
  }
  g->v[i].kolor = -1;
  g->v[i].f = licznik++;
}
void DFS(graf *g) {
  for (int i = 0; i < g->nv; i++) {
    g->v[i].kolor = 0;
  }
  licznik = 0;
  for (int i = 0; i < g->nv; i++) {
    if (g->v[i].kolor == 0)
      rDFS(g, i);
  }
}
int main(int argc, char *argv[]) {
  graf *g;

  if (argc < 2) {
    printf("Wywolujac, podaj nazwe pliku z grafem\n");
    exit(1);
  }
  printf("Czytam plik %s\n", argv[1]);
  g = CzytajGraf1(argv[1], MAXN);
  WypiszGraf(g);
  DFS(g);
  for (int i = 0; i < g->nv; i++) {
    printf("%d %s %d %d\n", i, g->v[i].nazwa, g->v[i].b, g->v[i].f);
  }
  BellmanFord(g, 0);
  WypiszNajkrotszeSciezki(g);
  ZwolnijGraf(g);
  exit(0);
} /*main*/
