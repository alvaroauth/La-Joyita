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