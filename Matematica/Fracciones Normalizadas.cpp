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
Fracciones normalizadas
Guarda n/d simplificada y con d > 0, para comparar sin usar decimales

Uso:
    - frac f(x, y): la fraccion x/y
    - f.n, f.d: numerador y denominador
    - a + b, a - b, a * b, a / b
    - a == b, a < b
    - Sirve para sort, set y map

Orden:
    - Crearla: O(log(min(x, y)))
    - Comparar: O(1)

Rango:
    - n y d hasta 3e9
    - y distinto de 0

Tener en cuenta:
    - Al sumar muchas seguidas se puede pasar de ll: 1 + 1/2 + 1/3 + ... falla en 1/44

Ejemplo: frac(6, -8) -> n = -3, d = 4
*/

struct frac { // n/d
    ll n, d;
    frac(ll x = 0, ll y = 1) {
        ll g = gcd(x, y);
        n = x/g, d = y/g;
        if (d < 0) n = -n, d = -d;
    }
    frac operator+(const frac &f) const { return {n*f.d + f.n*d, d*f.d}; }
    frac operator-(const frac &f) const { return {n*f.d - f.n*d, d*f.d}; }
    frac operator*(const frac &f) const { return {n*f.n, d*f.d}; }
    frac operator/(const frac &f) const { return {n*f.d, d*f.n}; }
    bool operator==(const frac &f) const { return n == f.n && d == f.d; }
    bool operator<(const frac &f) const { return n*f.d < f.n*d; }
};
