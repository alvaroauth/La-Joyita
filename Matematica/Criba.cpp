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
Criba de Eratostenes
Encuentra todos los primos hasta n, y el menor primo que divide a cada numero

Uso:
    - vll primos = criba(n): lista de primos de 2 a n
    - min_prime[x]: menor primo que divide a x
    - Saber si x es primo: min_prime[x] == x
    - Factorizar x: while (x > 1) { ll p = min_prime[x]; x /= p; }

Orden:
    - criba: O(n log log n)
    - Factorizar con min_prime: O(log x)
    - Memoria: O(n)

Rango:
    - n hasta 1e7 (250 ms, 80 MB)
    - min_prime[x]: x de 2 a n

Tener en cuenta:
    - Para Divisores o Factorizacion alcanza con criba(sqrt(n maximo)): criba(1e6) sirve hasta 1e12

Ejemplo:
    - criba(10) -> 2 3 5 7, min_prime[9] = 3
*/

vll min_prime; // min_prime[i] contiene el menor primo que divide a i, util para factorizar en log(i)

vll criba(ll n) {
    vector<bool> prime(n+1,true);
    min_prime.resize(n+1,INF);
    vll primos;
    for(ll p=2; p*p<=n; p++){
        if(!prime[p]) continue;
        for(ll i=p*p; i<=n; i += p) {
            prime[i] = false;
            min_prime[i] = min(min_prime[i],p);
        }
    }
    forr(i, 2, n+1){
        if(prime[i]) primos.pb(i), min_prime[i] = i;
    }
    return primos; // lista de primos hasta n
}
