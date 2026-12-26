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
Toposort: ordena los nodos para que cada arista u -> v tenga a u antes que v
Sirve para tareas con requisitos: primero lo que no depende de nada

Uso:
    - vector<vector<int>> g(n): g[u].pb(v) es la arista u -> v (u va antes que v)
    - auto orden = tsort(g, n);

Orden:
    - Tiempo: O(n log n + m)
    - Memoria: O(n)

Rango:
    - Nodos 0 indexados

Tener en cuenta:
    - Solo para grafos dirigidos
    - Si SZ(orden) < n, hay un ciclo y no existe un orden
    - Si hay varios ordenes, da el menor (compara primero el primer nodo, despues el segundo, etc.)

Ejemplo: 0->3, 4->1, 3->2, 1->2
    - orden = 0, 3, 4, 1, 2
*/

vll tsort(vector<vector<int>> &g, int n) {
    vll r, d(n); // r = orden final, d[v] = aristas que todavia llegan a v
    priority_queue<ll> q; // guarda -v para que salga primero el menor

    forn(v, n) for(ll u : g[v]) d[u]++;
    forn(v, n) if(!d[v]) q.push(-v); // arranco con los que no dependen de nadie

    while(!q.empty()) {
        ll v = -q.top(); q.pop(); r.pb(v);
        for(ll u : g[v]) {
            d[u]--; // v ya esta puesto, a u le falta uno menos
            if(!d[u]) q.push(-u); // no le falta ninguno: ya puede ir
        }
    }
    return r; // si hay un ciclo, tiene menos de n nodos
}