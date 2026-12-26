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
Puntos (tambien sirven como vectores)

Uso:
    - punto a = {x, y}; cin >> a; cout << a;
    - a + b, a - b, k * a
    - a * b: producto escalar. 0 si son perpendiculares
    - a ^ b: producto cruz. 0 si son paralelos, > 0 si b esta a la izquierda de a
    - a.mod(): largo. a.mod2(): largo al cuadrado
    - a.arg(): angulo en radianes, de -PI a PI
    - project(a, b): proyeccion de b sobre a

Orden:
    - Todas O(1)

Tener en cuenta:
    - Pasar de radianes a grados: a.arg() * 180 / PI
    - Distancia entre a y b: (a - b).mod()
    - Con tipo = long long no usar mod, arg ni project (pierden decimales)

Ejemplo: a = {3, 4}, b = {1, 0}
    - a.mod() = 5, a * b = 3, a ^ b = -4
*/

typedef long double tipo; //Cambiar a long long para operar en enteros
double EPS = (double)(1e-10);
const long double PI = acosl(-1);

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

punto project(punto a, punto b) { //Proyeccion de b sobre a
    return ((a*b)/a.mod2()) * a;
}
