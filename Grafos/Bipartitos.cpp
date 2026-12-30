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
Bipartitos: grafos que se pueden separar en dos grupos, con todas las aristas entre un grupo y el otro
Dice si el grafo es bipartito, y arma la mayor cantidad de parejas posible (matching maximo)

Uso:
    - Bipartito b(n); b.add(u, v) por cada arista (no dirigido)
    - b.colorear(): true si es bipartito. b.color[u] = grupo de u (0 = izquierda, 1 = derecha)
    - b.matching(): cantidad maxima de parejas. b.par[u] = pareja de u, -1 si quedo libre
    - b.vertexCover(): menor grupo de nodos que toca todas las aristas
    - b.conjuntoIndependiente(): mayor grupo de nodos sin aristas entre ellos

Orden:
    - colorear, vertexCover, conjuntoIndependiente: O(n + m)
    - matching: O(m * sqrt(n))
    - Memoria: O(n + m)

Rango:
    - Nodos 0 indexados
    - n = 2e5, m = 3e5: 0.2 s

Tener en cuenta:
    - Llamar en orden: colorear, matching, y despues vertexCover o conjuntoIndependiente
    - Si no se llama a colorear, matching devuelve 0. Si colorear da false, no usar el resto
    - Es bipartito si no tiene ciclos de largo impar
    - Con dos grupos dados (L personas y R tareas): personas 0..L-1, tareas L..L+R-1
    - Tamanio de vertexCover = matching, tamanio de conjuntoIndependiente = n - matching

Ejemplo: n = 5, aristas 0-3, 0-4, 1-3, 2-3
    - colorear = true, color = {0, 0, 0, 1, 1}
    - matching = 2, con las parejas 0-4 y 1-3
    - vertexCover = {0, 3}, conjuntoIndependiente = {1, 2, 4}
*/

struct Bipartito {
    ll n;
    vector<vll> g;
    vll color;  // 0 = izquierda, 1 = derecha
    vll par;    // pareja en el matching, -1 si esta libre
    vll dist;

    Bipartito(ll n) : n(n), g(n), color(n, -1), par(n, -1), dist(n) {}

    void add(ll u, ll v) { g[u].pb(v); g[v].pb(u); }

    // BFS 2-coloreo. false si hay un ciclo impar. O(n + m)
    bool colorear() {
        color.assign(n, -1);
        forn(s, n) {
            if (color[s] != -1) continue;
            color[s] = 0;
            queue<ll> q;
            q.push(s);
            while (!q.empty()) {
                ll u = q.front(); q.pop();
                for (ll v : g[u]) {
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else if (color[v] == color[u]) return false;
                }
            }
        }
        return true;
    }

    // Capas de Hopcroft-Karp desde los libres de la izquierda
    bool bfs() {
        queue<ll> q;
        bool hay = false;
        forn(u, n) {
            dist[u] = -1;
            if (color[u] == 0 && par[u] == -1) dist[u] = 0, q.push(u);
        }
        while (!q.empty()) {
            ll u = q.front(); q.pop();
            for (ll v : g[u]) {
                ll w = par[v];
                if (w == -1) hay = true;
                else if (dist[w] == -1) dist[w] = dist[u] + 1, q.push(w);
            }
        }
        return hay;
    }

    bool dfs(ll u) {
        for (ll v : g[u]) {
            ll w = par[v];
            if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
                par[u] = v;
                par[v] = u;
                return true;
            }
        }
        dist[u] = -1;  // camino muerto
        return false;
    }

    // Matching maximo. Requiere colorear() == true. O(m * sqrt(n))
    ll matching() {
        par.assign(n, -1);
        ll res = 0;
        // Inicializacion greedy: resuelve gran parte antes de las fases
        forn(u, n) {
            if (color[u] != 0) continue;
            for (ll v : g[u])
                if (par[v] == -1) { par[u] = v; par[v] = u; res++; break; }
        }
        while (bfs())
            forn(u, n)
                if (color[u] == 0 && par[u] == -1 && dfs(u)) res++;
        return res;
    }

    // Konig: cubrimiento minimo de vertices. Llamar despues de matching().
    vll vertexCover() {
        bfs();  // dist != -1 marca los alcanzables de la izquierda
        vector<bool> vis(n, false);
        forn(u, n)
            if (color[u] == 0 && dist[u] != -1)
                for (ll v : g[u]) vis[v] = true;
        vll res;
        forn(u, n)
            if ((color[u] == 0 && dist[u] == -1) || (color[u] == 1 && vis[u]))
                res.pb(u);
        return res;
    }

    // Complemento del cubrimiento minimo. Llamar despues de matching().
    vll conjuntoIndependiente() {
        vector<bool> en(n, false);
        for (ll u : vertexCover()) en[u] = true;
        vll res;
        forn(u, n) if (!en[u]) res.pb(u);
        return res;
    }
};