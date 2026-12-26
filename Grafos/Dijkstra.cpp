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
Dijkstra: distancia minima desde un nodo a todos los demas, con pesos
Si todas las aristas valen 1, conviene BFS

Uso:
    - vector<vector<arista>> g(n): g[v].pb({u, w}) es la arista v -> u con peso w
    - auto res = Dijkstra(start, n, g);
    - res[v].d: distancia de start a v
    - res[v].a: nodo anterior a v en el camino (-1 si es start)
    - Camino hasta v: for (ll x = v; x != -1; x = res[x].a) camino.pb(x); y darlo vuelta

Orden:
    - Tiempo: O(m log m)
    - Memoria: O(n + m)

Rango:
    - Nodos 0 indexados
    - Pesos >= 0

Tener en cuenta:
    - Si no se puede llegar a v, d = INF. Revisarlo antes de armar el camino
    - En grafos no dirigidos, agregar la arista en los dos sentidos
    - Si hay pesos negativos, usar Bellman-Ford

Ejemplo: 0->1 (4), 0->2 (1), 2->1 (2), y el nodo 3 suelto. Desde 0
    - d = 0, 3, 1, INF
    - Camino a 1: 0, 2, 1
*/

typedef ll tipo;
const tipo INF = 1e18;

struct arista {
    int x; tipo w; // x -> next node, w = weight
};

struct nodo {
    tipo d, v, a; // d -> distance, v -> actual node, a = previous node
    bool operator<(const nodo& x) const {return d > x.d;}
};

vector<nodo> Dijkstra(int start, int n, vector<vector<arista>> &g) {
    vector<nodo> ans(n, {INF, -1, -1});
    vector<bool> visto(n, false);
    priority_queue<nodo> p; p.push({0,start,-1});
    while(!p.empty()) {
        nodo it=p.top(); p.pop();
        if(visto[it.v]) continue;
        else {
            ans[it.v] = it; visto[it.v] = true;
            for(arista u : g[it.v]) {
                if(!visto[u.x]) p.push({it.d + u.w, u.x, it.v});
            }
        }
    }
    return ans;
}