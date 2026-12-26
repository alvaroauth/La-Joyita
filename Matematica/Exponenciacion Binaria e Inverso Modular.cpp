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
const int MOD = 1e9+7;

/*
Exponenciacion binaria e inverso modular
be calcula b^e % m sin multiplicar e veces
inv_mod da el inverso de x, que sirve para dividir con modulo

Uso:
    - be(b, e): b^e % MOD
    - inv_mod(x): inverso de x con MOD
    - Para calcular a / b: a * inv_mod(b) % MOD
    - Con otro modulo: be(b, e, m), inv_mod(x, m)

Orden:
    - Las dos: O(log(e)), en inv_mod e = m-2

Rango:
    - e >= 0
    - m hasta 3e9

Tener en cuenta:
    - inv_mod solo sirve si m es primo y x no es multiplo de m
    - Si m no es primo, usar Ecuaciones Diofanticas

Ejemplo:
    - be(3, 5) = 243
    - 10 / 2: 10 * inv_mod(2) % MOD = 5
*/

ll be(ll b, ll e, ll m = MOD) {
    ll r=1; b%=m;
    while(e){
        if(e&1LL) r=r*b%m;
        b=b*b%m;
        e/=2;
    }
    return r;
}

ll inv_mod(ll x, ll m = MOD) {return be(x,m-2,m);}
