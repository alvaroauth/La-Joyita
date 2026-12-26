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
Kruskal: arbol generador minimo (MST), grafo no dirigido
Elige las aristas mas baratas que dejan todos los nodos conectados, sin formar ciclos

Uso:
    - vector<arista> g; g.pb({u, v, w}) es la arista u - v con peso w
    - auto mst = kruskal(n, g);
    - mst: lista de las aristas elegidas
    - Costo total: ll costo = 0; for (auto e : mst) costo += e.w;

Orden:
    - Tiempo: O(m log m)
    - Memoria: O(n + m)

Rango:
    - Nodos de 0 a n-1 o de 1 a n, sirve igual
    - Los pesos pueden ser negativos

Necesita:
    - DSU

Tener en cuenta:
    - Si SZ(mst) < n-1, el grafo no es conexo: no se pueden unir todos los nodos
    - Cada arista se agrega una sola vez, no en los dos sentidos
    - Ordena g, asi que cambia el orden de las aristas
    - Para el arbol generador maximo: cambiar < por > en el operator

Ejemplo: 0-1 (1), 1-2 (2), 0-2 (5), 2-3 (3)
    - Elige 0-1, 1-2 y 2-3, con costo 6
*/

struct arista {
    int u, v;
    ll w;
    bool operator<(const arista& other) const { return w < other.w; }
};

struct DSU {
	vector<int> p, sz; int comps=0;
    
	DSU(int n=0){ init(n); }

	void init(int n){ comps=n; p.resize(n); iota(p.begin(),p.end(),0); sz.assign(n,1); }

	int find(int x){ return p[x]==x?x:p[x]=find(p[x]); }

	bool unite(int a,int b){
    	a=find(a); b=find(b); if(a==b) return false;
    	if(sz[a]<sz[b]) swap(a,b);
    	p[b]=a; sz[a]+=sz[b]; --comps; return true;
	}

	bool same(int a,int b){ return find(a)==find(b); }

	int size(int x){ return sz[find(x)]; }
};

vector<arista> kruskal(int n, vector<arista> &g) {
    sort(all(g)); DSU dsu(n);
    vector<arista> mst;
    for(arista e : g) {
        if(!dsu.same(e.v, e.u)){
            dsu.unite(e.v, e.u); mst.pb(e);
        }
    }
    return mst;
}
