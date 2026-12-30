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

const ll MOD = 1e9+7;
vector<ll> fact, ifact;

ll be(ll b, ll e, ll m) {
    ll r=1; b%=m;
    while(e){if(e&1LL)r=r*b%m;b=b*b%m;e/=2;}
    return r;
}
ll inv_mod(ll x, ll m){ return be(x,m-2,m); }

void init_fact(int maxn){
    fact.resize(maxn), ifact.resize(maxn);
    fact[0] = 1; forr(i, 1, maxn) fact[i] = (fact[i-1]*i)%MOD;
    ifact[maxn-1] = inv_mod(fact[maxn-1], MOD);
    for(int i = maxn-2; i >= 0; i--) ifact[i] = (ifact[i+1]*(i+1))%MOD;
}

ll binom(ll n, ll k){
    if(n < 0 or k < 0 or n < k) return 0;
    ll ans = fact[n];
    ans *= ifact[k]; ans %= MOD;
    ans *= ifact[n-k]; ans %= MOD;
    return ans;
}

/*
Bolitas en cajas
De cuantas formas se pueden repartir k bolitas en n cajas, con las cajas distintas entre si

Cual usar:
    - iguales: bolitas iguales, puede haber cajas vacias. x1 + ... + xn = k con xi >= 0
    - iguales_sin_vacias: bolitas iguales, al menos una por caja. x1 + ... + xn = k con xi >= 1
    - distintas: bolitas distintas, puede haber cajas vacias. Palabras de largo k con n letras
    - distintas_sin_vacias: bolitas distintas, al menos una por caja. Palabras de largo k que usan las n letras

Requiere:
    - Coeficientes binomiales

Uso:
    - init_fact(k+n+1): una sola vez, al principio. k y n = los mas grandes que se van a usar
    - Todas reciben (k, n): primero bolitas, despues cajas. El resultado es % MOD

Orden:
    - init_fact: O(k+n)
    - iguales, iguales_sin_vacias: O(1)
    - distintas: O(log k)
    - distintas_sin_vacias: O(n log k)
    - Memoria: O(k+n)

Rango:
    - k >= 0, n >= 1
    - k+n hasta 1e7 (160 MB)
    - distintas: no usa init_fact, k hasta 1e18
    - distintas_sin_vacias: n hasta 1e6. Alcanza con init_fact(n+1), k hasta 1e18
    - MOD primo y mayor que k+n

Tener en cuenta:
    - No pegarlo junto con Coeficientes Binomiales: los dos tienen fact, be y binom, y no compila
    - Bolitas distintas en cajas iguales, sin vacias: distintas_sin_vacias(k, n) * ifact[n] % MOD
    - Palabras de largo N con M letras, que usan exactamente K: binom(M, K) * distintas_sin_vacias(N, K) % MOD

Ejemplo: k = 3, n = 2
    - iguales = 4, iguales_sin_vacias = 2
    - distintas = 8, distintas_sin_vacias = 6
*/



// k bolitas y n-1 separadores en fila: elijo en que lugares van los separadores
ll iguales(ll k, ll n){
    return binom(k+n-1, n-1);
}

// Pongo una bolita en cada caja, y reparto las k-n que sobran
ll iguales_sin_vacias(ll k, ll n){
    return binom(k-1, n-1);
}

// Cada bolita elige una de las n cajas
ll distintas(ll k, ll n){
    return be(n, k, MOD);
}

// Inclusion-exclusion: elijo i cajas que quedan vacias, y reparto en las otras n-i
ll distintas_sin_vacias(ll k, ll n){
    ll ans = 0;
    forn(i, n+1) {
        ll t = binom(n, i) * be(n-i, k, MOD) % MOD;
        if(i&1) ans = (ans - t + MOD) % MOD; // cantidad impar de vacias: resto
        else ans = (ans + t) % MOD;
    }
    return ans;
}
