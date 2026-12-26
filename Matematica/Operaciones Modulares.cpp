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

/*
Operaciones modulares
Suma, resta, multiplica y divide con MOD. El resultado siempre queda entre 0 y MOD-1

Uso:
    - suma(a, b), resta(a, b), mul(a, b)
    - divi(a, b): a / b
    - be(a, p): a^p
    - mod(x): deja x entre 0 y MOD-1, aunque sea negativo

Orden:
    - suma, resta y mul: O(1)
    - be: O(log p)
    - divi: O(log MOD)

Rango:
    - a y b pueden ser negativos
    - p >= 0
    - MOD hasta 3e9

Tener en cuenta:
    - divi solo sirve si MOD es primo y b no es multiplo de MOD
    - No pegarlo junto con Exponenciacion Binaria: los dos tienen be y no compila

Ejemplo:
    - resta(3, 5) = 1000000005
    - divi(10, 2) = 5
*/

ll mod(ll x) {
    x %= MOD;
    if(x<0) x+=MOD;
    return x;
}

// SUMA
ll suma(ll a, ll b){
    return mod(a+b);
}

// RESTA
ll resta(ll a, ll b){
    return mod(a-b);
}

// MULTIPLICACION
ll mul(ll a, ll b){
    return mod(mod(a)*mod(b));
}

ll be(ll a, ll p) {
    ll ans=1; 
    for(; p; p/=2, a = mul(a,a))
    if(p&1) ans=mul(ans,a);
    return ans;
}

// DIVISION
ll divi(ll a, ll b){
    return mul(a,be(b,MOD-2));
}