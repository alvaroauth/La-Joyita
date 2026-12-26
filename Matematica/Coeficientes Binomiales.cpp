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
Coeficientes binomiales: C(n, k)
De cuantas formas se pueden elegir k elementos entre n, sin importar el orden

Cual usar:
    - Con DP: n chico (hasta 5000), resultado exacto (osea, sin hacerle mod), o modulo no primo
    - Con factoriales: n grande (hasta 1e7) y modulo primo

Ejemplo: 
    - C(5, 2) = 10
*/

const int MOD = 1e9+7;

/*
Con DP (triangulo de Pascal)

Uso:
    - auto c = binomial(n); c[i][j] = C(i, j), para todo j <= i <= n

Orden:
    - Tiempo y memoria: O(n^2)

Rango:
    - n >= 1
    - Sin modulo: n hasta 66, despues no entra en ll
    - Con modulo: n hasta 5000 (200 MB). Agregar % MOD a la suma
*/

vector<vector<ll>> binomial(int n) { // O (N^2)
    vector<vector<ll>> binom(n+1,vector<ll>(n+1));
    binom[0][0] = binom[1][0] = binom[1][1] = 1;
    forr(i,2,n+1){ forn(j,i+1) {
            if(j==0 || j==i) binom[i][j]=1;
            else binom[i][j] = binom[i-1][j-1] + binom[i-1][j];
        }
    }
    return binom;
}

/*
Con factoriales

Uso:
    - init_fact(n+1): una sola vez, al principio. n = el mas grande que se va a usar
    - binom(n, k): C(n, k) % MOD
    - fact[n]: n! % MOD

Orden:
    - init_fact: O(n)
    - binom: O(1)
    - Memoria: O(n)

Rango:
    - n hasta 1e7 (160 MB)
    - MOD primo y mayor que n
    - Si k < 0 o k > n, binom devuelve 0
*/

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
