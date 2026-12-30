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
LCA: ancestro comun mas cercano entre dos nodos de un arbol
Tambien da la distancia entre dos nodos y el k-esimo ancestro

Uso:
    - LCA t(g): g es el arbol, con las aristas en los dos sentidos. La raiz es el nodo 0
    - LCA t(g, r): con raiz r
    - t.lca(x, y): ancestro comun mas cercano
    - t.dist(x, y): cantidad de aristas entre x e y
    - t.subir(x, k): ancestro de x que esta k niveles arriba. Si se pasa, devuelve la raiz
    - t.depth[x]: profundidad de x (la raiz tiene 0)

Orden:
    - Construirlo: O(n log n)
    - lca, dist, subir: O(log n)
    - Memoria: O(n log n)

Rango:
    - Nodos 0 indexados
    - n hasta 1e6 con LOG = 20 (80 MB)

Tener en cuenta:
    - Tiene que ser un arbol: conexo y sin ciclos
    - Un nodo es ancestro de si mismo: si x es ancestro de y, lca(x, y) = x

Ejemplo: aristas 0-1, 0-2, 1-3, 1-4
    - lca(3, 4) = 1, lca(3, 2) = 0
    - dist(3, 2) = 3, subir(3, 2) = 0
*/

const int LOG = 20;

struct LCA {
    vector<array<int, LOG>> jmp; vector<int> depth; // jmp[x][k] = ancestro de x, 2^k niveles arriba

    LCA(const vector<vector<int>> &g, int root = 0): jmp(SZ(g)), depth(SZ(g)) {
        vector<int> q = {root}; jmp[root].fill(root);
        forn(i, SZ(q)) { // BFS desde la raiz
            int x = q[i];
            for(int u : g[x]) {
                if(u == jmp[x][0]) continue; // es el padre
                jmp[u][0] = x; depth[u] = depth[x]+1; q.pb(u);
                forr(k, 1, LOG) jmp[u][k] = jmp[jmp[u][k-1]][k-1];
            }
        }
    }

    int subir(int x, int k) {
        forn(i, LOG) if(k>>i & 1) x = jmp[x][i];
        return x;
    }

    int lca(int x, int y) {
        if(depth[x] < depth[y]) swap(x, y);
        x = subir(x, depth[x]-depth[y]); // los pongo a la misma altura
        if(x == y) return x;
        for(int i = LOG-1; i >= 0; i--) // subo los dos mientras sean distintos
            if(jmp[x][i] != jmp[y][i]) x = jmp[x][i], y = jmp[y][i];
        return jmp[x][0];
    }

    int dist(int x, int y) { return depth[x] + depth[y] - 2*depth[lca(x, y)]; }
};
