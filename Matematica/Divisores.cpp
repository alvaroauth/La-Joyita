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
const int INF = 1<<30;

/*
Divisores: 12 -> 1 2 3 4 6 12
Todos los divisores de n, ordenados. Para {primo, exponente} ver Factorizacion

Uso: 
	- vll primos = criba(1e6); vll d = divisores(n, primos);
Orden: 
	- O(primos hasta sqrt(n)), mas ordenar los divisores
Rango: 
	- n hasta 1e12 con criba(1e6)
Necesita:
	- Criba de primos hasta la raiz cuadrada del numero mas grande
Tener en cuenta:
	- Si se necesita factorizar el numero como {primo, exponente} usar Factorizacion.cpp
*/

vll divisores(ll n, vll &primos) {
    vll d = {1};
    for (ll p : primos) {
        if (p * p > n) break;
        int tam = SZ(d);
        while (n % p == 0) {
            n /= p;
            forn(j, tam) d.pb(d[SZ(d) - tam] * p);
        }
    }
    if (n > 1) { int tam = SZ(d); forn(j, tam) d.pb(d[j] * n); }
    sort(all(d));
    return d;
}