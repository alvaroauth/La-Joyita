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
DSU (Union-Find)
Mantiene elementos separados en grupos
Permite unir dos grupos y saber si dos elementos estan en el mismo

Uso:
    - DSU d(n): crea n elementos, cada uno en su propio grupo
    - d.unite(a, b): une los grupos de a y b. Retorna false si ya estaban juntos
    - d.same(a, b): true si a y b estan en el mismo grupo
    - d.size(x): cantidad de elementos en el grupo de x
    - d.find(x): representante del grupo de x
    - d.comps: cantidad de grupos
    - d.init(n): lo reinicia con n elementos

Orden:
    - Construirlo: O(n)
    - Cada operacion: O(1) en la practica (amortizado O(alpha(n)))
    - Memoria: O(n)

Rango:
    - Elementos de 0 a n-1
*/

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
