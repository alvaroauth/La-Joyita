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
Convex Hull: el poligono convexo mas chico que encierra a todos los puntos

Uso:
    - auto h = convex_hull(v): vertices del poligono, en orden antihorario
    - Empieza por el punto de menor x (si hay empate, el de menor y)

Orden:
    - Tiempo: O(n log n), por el sort
    - Memoria: O(n)

Rango:
    - Coordenadas enteras hasta 1e9: exacto, con long long o long double

Tener en cuenta:
    - v puede estar en cualquier orden y tener puntos repetidos
    - No devuelve los puntos que quedan en el medio de un lado.
      Para incluirlos, cambiar <= EPS por < -EPS (si estan todos alineados, repite los del medio)
    - Si estan todos alineados devuelve los 2 extremos, y si son todos iguales devuelve 1
    - Con enteros conviene tipo = long long
    - Area del poligono: area(h), de Poligonos

Ejemplo: (0,0), (2,0), (1,1), (2,2), (0,2), (1,0)
    - h = {(0,0), (2,0), (2,2), (0,2)}: (1,1) queda adentro y (1,0) en el medio de un lado
*/

typedef long double tipo; //Cambiar a long long para operar en enteros
double EPS = (double)(1e-10);

struct punto { // Puede usarse para vectores
    tipo x, y;
    punto const operator -(const punto &p) const {return {x-p.x,y-p.y};}
    punto const operator +(const punto &p) const {return {x+p.x,y+p.y};}
    tipo operator *(const punto &p) const {return x*p.x + y*p.y;}
    tipo operator ^(const punto &p) const {return x*p.y - y*p.x;}
    bool operator == (const punto &p) const {
        return (abs(x-p.x) < EPS && abs(y-p.y) < EPS); // Para double
    }
    bool operator <(punto p) const {return x != p.x ? x < p.x : y < p.y;}
    tipo arg() {return atan2(y,x);}
    tipo mod() {return sqrtl(x*x + y*y);}
    tipo mod2() {return x*x + y*y;}
};

punto operator*(tipo k, const punto &p) {return {k*p.x, k*p.y};}

ostream &operator << (ostream &os, const punto &p) { //Para imprimir
    return os << "(" << p.x << "," << p.y << ")";
}

istream &operator >> (istream &is, punto &p) { //Para leer
    return is >> p.x >> p.y;
}

vector<punto> convex_hull(vector<punto> v) {
    sort(all(v)); v.erase(unique(all(v)), v.end()); // saca los repetidos
    if(SZ(v) < 3) return v;
    vector<punto> h;
    forn(vuelta, 2) { // primero la parte de abajo, despues la de arriba
        int ini = SZ(h);
        for(punto p : v) {
            // saca el ultimo mientras no se doble a la izquierda
            while(SZ(h) >= ini+2 && ((h.back()-h[SZ(h)-2])^(p-h.back())) <= EPS) h.pop_back();
            h.pb(p);
        }
        h.pop_back(); // es el primero de la otra parte
        reverse(all(v));
    }
    return h;
}
