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
Knapsack 0/1
Maximo valor que se puede llevar sin pasarse de peso w
Cada item se usa una sola vez

Uso:
    - item: {peso, valor}
    - knapsack(v, n, w): n items, capacidad w

Orden:
    - Tiempo: O(n*w)
    - Memoria: O(w)

Rango:
    - n*w hasta 1e8 aprox
    - Pesos >= 0

Ejemplo: items {3,4}, {4,5}, {2,3} con w = 6 -> 8 (el de peso 4 y el de peso 2)
*/

struct item { int w, v; };

ll knapsack(vector <item> &v, int n, int w) {
    vector <ll> dp(w+1,0), aux(w+1,0);
    forn(i,n) {
        forn(j,w+1) {
            aux[j]=dp[j];
            if(j-v[i].w < 0) continue;
            aux[j]=max(aux[j],dp[j-v[i].w]+v[i].v);
        }
        forn(j,w+1) dp[j]=aux[j];
    }
    ll ans = 0;
    forn(i,w+1) ans=max(ans,dp[i]);
    return ans;
}
