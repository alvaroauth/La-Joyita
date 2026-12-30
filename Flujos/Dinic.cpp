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
Dinic: flujo maximo y corte minimo
Cada arista es un canio con una capacidad. Dice cuanto se puede mandar como maximo de s a t

Uso:
    - Dinic d(n); d.add(u, v, cap) por cada arista dirigida u -> v
    - No dirigida: d.add(u, v, cap) y d.add(v, u, cap)
    - d.flujo(s, t): flujo maximo de s a t. Llamarlo una sola vez, porque gasta las capacidades

Despues de llamar a flujo (la arista i es la i-esima que se agrego, desde 0):
    - Cuanto pasa por la arista i: d.e[2*i+1].cap
    - Corte minimo (aristas a sacar para separar s de t, con la menor suma de capacidades):
      vale lo mismo que el flujo, y son las u -> v con d.dist[u] != -1 y d.dist[v] == -1

Orden:
    - Peor caso: O(n^2 * m). En la practica es mucho mas rapido
    - Con todas las capacidades 1: O(m * sqrt(m))
    - Memoria: O(n + m)

Rango:
    - Nodos 0 indexados, s distinto de t
    - Capacidades >= 0. El flujo total tiene que ser menor que 1e18
    - n = 5000, m = 5e4: 10 ms. n = 2e5, m = 5e5: 1.6 s

Tener en cuenta:
    - Varios origenes o destinos: agregar un nodo s con aristas a cada origen, y un t desde cada destino, con cap INF
    - Capacidad en un nodo: separarlo en dos (entrada y salida), con una arista de esa capacidad en el medio
    - Matching bipartito: conviene usar Bipartitos, que es mas rapido
    - El dfs es recursivo: con caminos de mas de 1e5 nodos se puede romper la pila

Ejemplo: n = 4, aristas 0->1 (3), 0->2 (2), 1->2 (5), 1->3 (2), 2->3 (3)
    - flujo(0, 3) = 5
*/

const ll INF = 1e18;

struct Dinic {
    struct arista { int v; ll cap; }; // cap = lo que todavia puede pasar
    vector<arista> e; // e[i] y e[i^1] son la ida y la vuelta de la misma arista
    vector<vector<int>> g; vector<int> dist, it;

    Dinic(int n): g(n), dist(n), it(n) {}

    void add(int u, int v, ll cap) {
        g[u].pb(SZ(e)); e.pb({v, cap});
        g[v].pb(SZ(e)); e.pb({u, 0});
    }

    bool bfs(int s, int t) { // distancia desde s, usando solo aristas con lugar
        fill(all(dist), -1); dist[s] = 0;
        vector<int> q = {s};
        forn(i, SZ(q)) for(int id : g[q[i]]) {
            int v = e[id].v;
            if(!e[id].cap || dist[v] != -1) continue;
            dist[v] = dist[q[i]]+1; q.pb(v);
            if(v == t) return true; // no hace falta seguir
        }
        return false;
    }

    ll dfs(int u, int t, ll f) { // manda hasta f desde u, avanzando siempre un nivel
        if(u == t) return f;
        ll tot = 0;
        for(int &i = it[u]; i < SZ(g[u]); i++) { // it[u]: sigue por donde quedo
            int id = g[u][i], v = e[id].v;
            if(!e[id].cap || dist[v] != dist[u]+1) continue;
            ll x = dfs(v, t, min(f-tot, e[id].cap));
            e[id].cap -= x; e[id^1].cap += x; tot += x;
            if(tot == f) break;
        }
        return tot;
    }

    ll flujo(int s, int t) {
        ll tot = 0;
        while(bfs(s, t)) {
            fill(all(it), 0);
            tot += dfs(s, t, INF);
        }
        return tot;
    }
};
