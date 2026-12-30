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
Segment Tree Lazy (update de un rango, query de un rango)
Permite sumarle o asignarle un valor a todo un rango, y consultar la suma, el minimo o el maximo de un rango

Uso:
    - segtree_lazy st; st.build(v, n)
    - st.update(l, r, val): le suma val a cada elemento del rango
    - st.query(l, r).ans: resultado en el rango (devuelve un node)

Orden:
    - build: O(n)
    - query y update: O(log n)
    - Memoria: O(n)

Rango:
    - update(l, r, val) y query(l, r): [L, R], 0 indexado

Que cambiar (asi como esta: sumar en rango, query de suma):
    - Query de minimo: NEUT_QUERY = 1e18, min en op, y node_update sin multiplicar por el largo
    - Query de maximo: igual, con NEUT_QUERY = -1e18 y max en op
    - Asignar en vez de sumar: lazy = x en set_lazy, y cur.ans = ... (en vez de +=) en node_update  
    - Invertir 0 y 1, query de suma: lazy ^= x; upd = lazy; en set_lazy, y cur.ans = (cur.r-cur.l+1) - cur.ans
      en node_update. Se llama con update(l, r, 1)

Tener en cuenta:
    - Para cambiar un solo punto: update(pos, pos, val)

Ejemplo: v = {1, 2, 3, 4}
    - update(1, 2, 10): queda {1, 12, 13, 4}
    - query(0, 3).ans = 30, query(2, 3).ans = 17
*/

typedef long long tipo;
const tipo NEUT_QUERY = 0; // REMINDER !!!
const tipo NEUT_UPDATE = 0; // REMINDER !!!

struct node {
    int l, r; tipo ans = NEUT_QUERY, lazy = NEUT_UPDATE;
    bool upd = false; // si tiene un update pendiente
    node() {l = r = -1;}
    node(tipo val, int pos): l(pos), r(pos), ans(val) {} // Set node
    void set_lazy(tipo x) {lazy += x; upd = true;} // Anota el update pendiente
};

struct segtree_lazy {
    #define l(x) int(x<<1)
    #define r(x) int(x<<1|1)

    vector<node> t; int tam;

    node op(node a, node b) { // Operacion de query
        node aux; aux.ans = a.ans + b.ans;
        aux.l = a.l; aux.r = b.r;
        return aux;
    }

    void node_update(node &cur) { // Operacion de update
        cur.ans += cur.lazy * (cur.r-cur.l+1);
    }

    void reset_lazy(node &cur) { // Borra el update pendiente
        cur.lazy = NEUT_UPDATE; cur.upd = false;
    }

    void push(int p) { // Aplica lo pendiente y se lo pasa a los hijos
        node &cur = t[p];
        if(!cur.upd) return;
        node_update(cur);
        if(cur.l < cur.r) {
            t[l(p)].set_lazy(cur.lazy);
            t[r(p)].set_lazy(cur.lazy);
        }
        reset_lazy(cur);
    }

    node query(int l, int r, int p = 1) { // 0-indexado, [L, R]
        push(p); node &cur = t[p];
        if(l > cur.r || r < cur.l) return node(); // Return NEUT
        if(l <= cur.l && cur.r <= r) return cur;
        return op(query(l,r,l(p)),query(l,r,r(p)));
    }

    void update(int l, int r, tipo val, int p = 1) { // root at p = 1
        push(p); node &cur = t[p];
        if(l > cur.r || r < cur.l) return;
        if(l <= cur.l && cur.r <= r) { cur.set_lazy(val); push(p); return; }
        update(l, r, val, l(p)); update(l, r, val, r(p));
        cur = op(t[l(p)], t[r(p)]);
    }

    void build(vector<tipo> v, int n) { // iterative build
        tam = 1; while(tam < n) tam *= 2;
        t.resize(2*tam); v.resize(tam, NEUT_QUERY);
        forn(i,tam) t[tam+i] = node(v[i],int(i));
        for(int i = tam - 1; i > 0; i--) t[i] = op(t[l(i)],t[r(i)]);
    }
};