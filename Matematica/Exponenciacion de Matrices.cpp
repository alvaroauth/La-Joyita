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
Exponenciacion de matrices: calcula b^e, con b una matriz cuadrada
Sirve para recurrencias con n muy grande y para contar caminos de k aristas

Uso:
    - matriz m = {{1, 1}, {1, 0}};
    - be(m, e): m^e, con todo % MOD
    - a*b: producto de matrices. No hace falta que sean cuadradas

Orden (n = tamanio de la matriz):
    - a*b: O(n^3)
    - be: O(n^3 log(e))

Rango:
    - e >= 0, hasta 1e18
    - n hasta 100 (0.3 s con e = 1e18)
    - MOD hasta 2e9

Recurrencia f(n) = a*f(n-1) + b*f(n-2) + c:
    - matriz m = {{a, b, c}, {1, 0, 0}, {0, 0, 1}}, v = {{f(1)}, {f(0)}, {1}};
    - f(n) = (be(m, n)*v)[1][0]
    - Si no hay c: sacar la ultima fila y columna de m, y el 1 de v

Caminos en un grafo, con m[u][v] = cantidad de aristas de u a v:
    - be(m, k)[u][v] = cantidad de caminos de u a v con exactamente k aristas

Tener en cuenta:
    - Si un coeficiente es negativo, poner MOD - x
    - El orden importa: a*b no es lo mismo que b*a

Ejemplo: Fibonacci, m = {{1, 1}, {1, 0}}
    - be(m, 10)[0][1] = 55
*/

const ll MOD = 1e9+7;

typedef vector<vll> matriz;

matriz operator*(const matriz &a, const matriz &b) {
    matriz c(SZ(a), vll(SZ(b[0])));
    forn(i, SZ(a)) forn(k, SZ(b)) forn(j, SZ(b[0]))
        c[i][j] = (c[i][j] + a[i][k]*b[k][j]) % MOD;
    return c;
}

matriz be(matriz b, ll e) {
    matriz r(SZ(b), vll(SZ(b)));
    forn(i, SZ(b)) r[i][i] = 1; // identidad: multiplicar por ella no cambia nada
    while(e) {
        if(e&1LL) r = r*b;
        b = b*b;
        e /= 2;
    }
    return r;
}
