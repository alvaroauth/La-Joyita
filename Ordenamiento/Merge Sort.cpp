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
Merge sort
Ordena v de menor a mayor y cuenta las inversiones
Inversion: par de posiciones i < j con v[i] > v[j]

Uso:
    - ll inv = merge_sort(0, n-1, v)

Orden:
    - Tiempo: O(n log n)
    - Memoria: O(n)

Rango:
    - merge_sort(li, ri, v): [L, R], 0 indexado

Ejemplo: {3, 1, 2} -> {1, 2, 3}, con 2 inversiones
*/

ll merge_sort(int li, int ri, vll &v) {
    if (li >= ri) return 0;
    int med = (li + ri) / 2;
    ll inv = merge_sort(li, med, v) + merge_sort(med+1, ri, v);

    static vll aux; aux.clear(); // static: se reusa la memoria
    int a = li, b = med+1;
    while (a <= med || b <= ri) {
        if (b > ri || (a <= med && v[a] <= v[b])) aux.pb(v[a++]);
        else aux.pb(v[b++]), inv += med - a + 1; // le gana a todos los que quedan a la izquierda
    }
    copy(all(aux), v.begin() + li);
    return inv;
}