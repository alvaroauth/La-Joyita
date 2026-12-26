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
Sumas posibles
Dado un vector de valores, encuentra todas las sumas que se pueden formar
Cada valor se usa una sola vez

Uso:
    - vll s = sumas_posibles(v): las sumas, de menor a mayor y sin repetir

Orden:
    - Tiempo: O(n*x)
    - Memoria: O(x)

Rango:
    - n*x hasta 1e8 aprox
    - Valores > 0

Ejemplo: {4, 2, 5, 2} -> 2 4 5 6 7 8 9 11 13
*/

vll sumas_posibles(vll &valores) {
    ll x = 0; // suma maxima posible
    for (ll v : valores) x += v;

    vector<bool> dp(x+1, false); // dp[p] = true si se puede sumar p
    dp[0] = true;
    for (ll v : valores)
        for (ll p = x; p >= v; p--)
            if (dp[p-v]) dp[p] = true; // si llegaba a p-v, con v llego a p

    vll sumas;
    forr(p, 1, x+1) if (dp[p]) sumas.pb(p);
    return sumas;
}