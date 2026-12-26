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
BCC: puentes y puntos de articulacion (grafo no dirigido)
Puente: arista que, si se saca, separa el grafo
Punto de articulacion: nodo que, si se saca, separa el grafo
Componente biconexa: grupo de nodos que sigue conectado aunque saques cualquiera de ellos

Uso:
    - graph g(n); g.add_edge(u, v);
    - BCC b(g);
    - b.bridge[i]: 1 si la arista i es puente (i = orden en que se agrego)
    - b.art[v]: 1 si v es punto de articulacion
    - b.comps: lista de componentes, cada una con sus nodos
    - auto [id, arbol] = b.build_tree(): comprime el grafo en un arbol
      id[v] = nodo del arbol donde quedo v

Orden:
    - O(n + m)

Rango:
    - Nodos y aristas 0 indexados

Tener en cuenta:
    - Un punto de articulacion aparece en varias componentes
    - build_tree: los nodos sin aristas quedan con id 0, tratarlos aparte

Ejemplo: aristas 0-1, 1-2, 2-0, 2-3
    - Puente: la arista 3 (2-3). Articulacion: el nodo 2
    - Componentes: {0, 1, 2} y {2, 3}
*/

struct edge{ ll u, v, id; };

struct graph{
    int n;
    vector<vector<pair<ll,ll>>> adj; // (to, id)
    vector<edge> edges;
    graph(int _n) : n(_n), adj(_n) {}

    void add_edge(ll u, ll v){
		ll id = SZ(edges);
        adj[u].pb({v, id}); adj[v].pb({u, id});
        edges.pb({u, v, id});
    }

    int add_node(){ adj.pb({}); return n++; }
    vector<pair<ll,ll>>& operator[](ll u) { return adj[u]; }
};

struct BCC{
    int n; graph &adj;
    vector<vll> comps;
    vll num, low, art, stk, bridge;
    BCC(graph &_adj): n(_adj.n), adj(_adj){
        num.resize(n), low.resize(n), art.resize(n), bridge.resize(SZ(adj.edges));
        for (ll u = 0, t; u < n; ++u) if (!num[u]) dfs(u, -1, t = 0);
    }

    void dfs(ll v, ll p, ll &t){
        num[v] = low[v] = ++t;
        stk.pb(v);

        for(auto [u, id]: adj[v]) if (id != p){
            if (!num[u]){
                dfs(u, id, t);
                low[v] = min(low[v], low[u]);

				if(low[u] > num[v]) bridge[id] = true;
                if(low[u] >= num[v]){
                    art[v] = (num[v] > 1 || num[u] > 2);

                    comps.pb({v});
                    while (comps.back().back() != u)
                        comps.back().pb(stk.back()), stk.pop_back();
                }
            }
            else low[v] = min(low[v], num[u]);
        }
    }

    // build the block cut tree
    pair<vll, graph> build_tree(){
        graph tree(0); vll id(n);

        forn(v, n) if (art[v]) id[v] = tree.add_node();

        for (auto &comp : comps){
            ll node = tree.add_node();
            for(ll v: comp){
                if (!art[v]) id[v] = node;
                else tree.add_edge(node, id[v]);
            }
        }
        return {id, tree};
    }
};
