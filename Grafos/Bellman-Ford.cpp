#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<ll> vll;
#define FIN ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define forr(i, a, b) for(ll i = (a); i < (ll) (b); i++)
#define forn(i, n) forr(i, 0, n)
#define SZ(x) int((x).size())
#define pb push_back
#define mp make_pair
#define all(c) (c).begin(),(c).end()
#define esta(x,c) ((c).find(x) != (c).end())

/*
Bellman-Ford: distancia minima desde un nodo a todos los demas, con pesos negativos
Tambien encuentra un ciclo negativo (uno donde dando vueltas la distancia baja siempre)

Uso:
    - vector<arista> g; g.pb({u, v, w}) es la arista u -> v con peso w
    - vll ciclo; auto res = BellmanFord(start, n, g, ciclo);
    - res[v].d: distancia de start a v
    - res[v].a: nodo anterior a v en el camino (-1 si es start)
    - ciclo: nodos del ciclo negativo, empieza y termina en el mismo. Vacio si no hay

Orden:
    - Tiempo: O(n*m)
    - Memoria: O(n)

Rango:
    - Nodos 0 indexados
    - n*m hasta 1e8 aprox

Tener en cuenta:
    - Si ciclo no esta vacio, las distancias no sirven
    - Si no se puede llegar a v, d = INF
    - Solo ve los ciclos a los que se llega desde start. Para buscar en todo el grafo, cambiar {INF, -1} por {0, -1}
    - En grafos no dirigidos, una arista negativa ya es un ciclo negativo
    - Si no hay pesos negativos, conviene Dijkstra

Ejemplo: 0->1 (4), 0->2 (5), 2->1 (-3), y el nodo 3 suelto. Desde 0
    - d = 0, 2, 5, INF
    - Camino a 1: 0, 2, 1
    - Si se agrega 1->2 (1), ciclo = 2, 1, 2
*/

typedef ll tipo;
const tipo INF = 1e18;

struct arista { int u, v; tipo w; }; // u -> v con peso w
struct nodo { tipo d; int a; }; // d = distancia, a = nodo anterior

vector<nodo> BellmanFord(int start, int n, vector<arista> &g, vll &ciclo) {
    vector<nodo> ans(n, {INF, -1});
    ans[start].d = 0; ciclo.clear();
    int x = -1;
    forn(i, n) {
        x = -1; // ultimo nodo que mejoro en esta vuelta
        for(arista e : g) {
            if(ans[e.u].d == INF || ans[e.u].d + e.w >= ans[e.v].d) continue;
            ans[e.v] = {ans[e.u].d + e.w, e.u}; x = e.v;
        }
        if(x == -1) return ans; // nadie mejoro: ya esta
    }
    forn(i, n) x = ans[x].a; // mejoro en la vuelta n: hay ciclo, entro en el
    ciclo.pb(x);
    for(int v = ans[x].a; v != x; v = ans[v].a) ciclo.pb(v);
    ciclo.pb(x); reverse(all(ciclo));
    return ans;
}
