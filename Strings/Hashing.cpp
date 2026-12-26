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
Hash de strings
Si get(a, b) == get(c, d), los substrings son iguales

Uso:
    - Hash h(s); h.get(l, r)
    - Hash h; crea uno vacio, sirve para vector<Hash>
    - Se pueden comparar substrings de dos strings distintos

Orden:
    - Construirlo: O(n)
    - get(a, b): O(1)

Rango:
    - get(l, r): [L, R], 0 indexado

Ejemplo: s = "abcab"
    - h.get(0, 1) == h.get(3, 4), porque los dos son "ab"
*/

struct Hash {
    static constexpr ll MOD = (1LL << 61) - 1, P = 1777771; // 177 7 771
    vll h, pot; // pot[i] = P^i
    ll mul(ll a, ll b){ return (__int128)a * b % MOD; }

    Hash(const string &s = "") : h(SZ(s)+1, 0), pot(SZ(s)+1, 1){
        forn(i, SZ(s)){
            h[i+1] = (mul(h[i], P) + s[i]) % MOD;
            pot[i+1] = mul(pot[i], P);
        }
    }

    ll get(ll l, ll r){
        return (h[r+1] - mul(h[l], pot[r-l+1]) + MOD) % MOD;
    }
};