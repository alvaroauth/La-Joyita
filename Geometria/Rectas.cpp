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
Rectas

Uso:
    - recta r(p1, p2): recta que pasa por p1 y p2
    - recta r(A, B, C): recta Ax + By + C = 0
    - r.is_in(q): true si q esta en la recta
    - inter_recta(r1, r2, ans): guarda en ans donde se cruzan. false si son paralelas
    - dist_point_line(p, r): distancia de p a la recta
    - r.eval(k): el punto p + k*v
    - find_alpha(r, q): el k de ese punto (q tiene que estar en la recta)

Orden:
    - Todas O(1)

Tener en cuenta:
    - Pendiente: r.v.y / r.v.x. Si r.v.x = 0 la recta es vertical y no tiene
    - Necesita tipo = long double
    - Si las dos rectas son la misma, inter_recta tambien da false
    - p1 y p2 tienen que ser distintos

Ejemplo: r1 por (0,0) y (2,2), r2 por (0,2) y (2,0)
    - inter_recta: true, ans = (1, 1)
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

struct recta { // Puede usarse para segmentos ([p,p+v] o alpha = [0,1])
    punto v, p; // v -> director, p -> punto por donde pasa
    recta(punto p1, punto p2) { v = (p2-p1); p = p1;}
    recta() {}
    recta(tipo A, tipo B, tipo C) { // Transform Ax + By + C = 0
        v = {-B,A}; A != 0 ? p = {-C / A,0} : p = {0,-C / B};
    }
    bool is_in(punto q){return fabsl((q.x-p.x)*v.y - (q.y-p.y)*v.x) < EPS;}
    punto eval(long double x) {return x * v + p;}
};

bool inter_recta(recta &r1, recta &r2, punto &ans) {
    // Retorna false si son paralelas, sino guarda el punto en ans
    if(abs(r1.v ^ r2.v) < EPS) return false;
    tipo alpha = tipo((r2.p - r1.p)^r2.v) / tipo(r1.v^r2.v);
    ans = r1.p + alpha * r1.v;
    return true;
}

tipo dist_point_line(punto &p, recta &r) {
    punto p1 = r.p, p2 = r.p + r.v;
    return fabs((p1-p)^(p2-p))/r.v.mod();
}

tipo find_alpha(recta r, punto p) {
    return r.v.x != 0 ? (p.x-r.p.x)/r.v.x : (p.y-r.p.y)/r.v.y;
}
