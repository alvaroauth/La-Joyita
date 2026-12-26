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
BFS: distancia minima desde un nodo a todos los demas, sin pesos
La distancia es la cantidad de aristas del camino

Uso:
    - vector<vector<int>> g(n): g[v].pb(u) es la arista v -> u
    - auto res = BFS(start, n, g);
    - res[v].d: distancia de start a v
    - res[v].visto: true si se puede llegar a v

Orden:
    - Tiempo: O(n + m)
    - Memoria: O(n)

Rango:
    - Nodos 0 indexados

Tener en cuenta:
    - Si no se puede llegar a v, visto = false y d = INF
    - En grafos no dirigidos, agregar la arista en los dos sentidos
    - Si las aristas tienen pesos, usar Dijkstra
    - No guarda el camino, solo las distancias

Ejemplo (no dirigido): 0-1, 0-2, 1-3, y el nodo 4 suelto. Desde 0
    - d = 0, 1, 1, 2, INF
*/

const int MAXN = 200005;
typedef long long tipo;
tipo INF = (tipo)(1e18+7);

struct nodo {
    tipo d; bool visto; //d -> distance, visto -> seen
};

vector<nodo> BFS(int start, int n, vector<vector<int>> &g) {
    vector<nodo> ans(n); queue<int> q;
    forn(i, n) ans[i] = {INF,false};
    ans[start] = {0,true}; q.push(start);
    while(!q.empty()) {
        int v = q.front(); q.pop();
        for(int u : g[v]) {
            if(ans[u].visto) continue;
            ans[u] = {ans[v].d+1, true}; q.push(u);
        }
    }
    return ans;
}
