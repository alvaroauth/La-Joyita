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
Segmentos

Uso:
    - recta s(p1, p2): segmento de p1 a p2
    - en_seg(q, s): true si q esta en el segmento
    - inter_seg(s1, s2, ans): true si se tocan, y guarda en ans un punto en comun

Orden:
    - Todas O(1)

Tener en cuenta:
    - Necesita tipo = long double
    - Los extremos cuentan como parte del segmento
    - Si estan uno encima del otro, ans es solo uno de los puntos en comun

Ejemplo: s1 de (0,0) a (4,0), s2 de (1,0) a (2,0)
    - inter_seg: true, ans = (1, 0)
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

bool en_seg(punto q, recta &s) { // true si q esta en el segmento s
    return s.is_in(q) && (q-s.p)*(q-(s.p+s.v)) < EPS;
}

bool inter_seg(recta &r1, recta &r2, punto &ans) {
    // Si un extremo esta sobre el otro segmento, se tocan ahi
    for(punto q : {r2.p, r2.p+r2.v}) if(en_seg(q, r1)) {ans = q; return true;}
    for(punto q : {r1.p, r1.p+r1.v}) if(en_seg(q, r2)) {ans = q; return true;}
    if(abs(r1.v ^ r2.v) < EPS) return false; // son paralelos
    tipo alpha = tipo((r2.p - r1.p)^r2.v) / tipo(r1.v^r2.v);
    tipo beta = tipo((r1.p - r2.p)^r1.v) / tipo(r2.v^r1.v);
    if(alpha < -EPS || beta < -EPS) return false;
    if(alpha > 1.0+EPS || beta > 1.0+EPS) return false;
    ans = r1.p + alpha * r1.v; return true;
}
