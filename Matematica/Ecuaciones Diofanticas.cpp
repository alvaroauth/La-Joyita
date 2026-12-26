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
Ecuaciones diofanticas
Encuentra x, y enteros tales que ax + by = c
Hay solucion solo si gcd(a, b) divide a c

Funciones (retornan true si hay solucion):
    - encontrar_solucion(a, b, c, x, y, g): x, y pueden ser negativos
    - encontrar_solucion_no_negativa(a, b, c, x, y): x, y >= 0, con el menor x

Orden:
    - Las dos: O(log(min(a, b)))

Rango:
    - a, b, c hasta 1e9
    - No usar con a = b = 0
    - La no negativa necesita a, b > 0
*/

// Euclides extendido: retorna gcd(a,b) y guarda x, y tales que ax + by = gcd(a,b)
ll gcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll x1, y1;
    ll d = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

// Retorna true si hay solucion, y la guarda en x0, y0. En g guarda gcd(a,b)
bool encontrar_solucion(ll a, ll b, ll c, ll &x0, ll &y0, ll &g) {
    g = gcd(abs(a), abs(b), x0, y0);
    if (c % g) return false; // solo hay solucion si g divide a c

    x0 *= c / g; // pasa de ax + by = g a ax + by = c
    y0 *= c / g;
    if (a < 0) x0 = -x0; // corrige el signo
    if (b < 0) y0 = -y0;
    return true;
}

// Las demas soluciones: x = x0 + k*b/g, y = y0 - k*a/g, para cualquier k entero

// Resuelve a.x + b.y = c con x e y enteros >= 0 (sin restar). Requiere a, b > 0
// Basicamente cuantos de a y b hay que usar para llegar exactamente a c
bool encontrar_solucion_no_negativa(ll a, ll b, ll c, ll &x, ll &y) {
    ll g;
    if (!encontrar_solucion(a, b, c, x, y, g)) return false;
    // Ejemplo: 6x + 10y = 28, aca llega x = 28, y = -14

    // Cinco de 6 valen lo mismo que tres de 10, asi que puedo cambiarlos
    ll paso = b / g; // 10 / 2 = 5

    // Saco de a 5 todos los que pueda, me quedo con lo que sobra
    ll sobra = x % paso; // 28 % 5 = 3
    if (sobra < 0) sobra += paso; // por si x era negativo
    x = sobra;

    // Lo que falta para llegar a c lo completo con b
    ll falta = c - a * x; // 28 - 6*3 = 10
    y = falta / b; // 10 / 10 = 1

    return falta >= 0; // si es negativo, me pase de c: no hay solucion
}
