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
Factorizacion: 360 -> {2, 3} {3, 2} {5, 1}
Los primos que forman n, como {primo, exponente}. Para los divisores ver Divisores

Uso:
    - vll primos = criba(1e6); auto f = factorizar(n, primos);
    - for (auto [p, e] : f): recorre cada primo con su exponente
    - Cantidad de divisores de n: multiplicar todos los (e + 1)

Orden:
    - O(primos hasta sqrt(n))

Rango:
    - n hasta 1e12 con criba(1e6)

Necesita:
    - Criba de primos hasta la raiz cuadrada del numero mas grande

Tener en cuenta:
    - factorizar(1) devuelve vacio
    - Para muchos numeros de hasta 1e7 conviene min_prime de la Criba, que tarda O(log n)
*/

vector<pair<ll,ll>> factorizar(ll n, vll &primos) {
    vector<pair<ll,ll>> f;
    for (ll p : primos) {
        if (p * p > n) break;
        ll e = 0;
        while (n % p == 0) n /= p, e++;
        if (e) f.pb({p, e});
    }
    if (n > 1) f.pb({n, 1});
    return f;
}
