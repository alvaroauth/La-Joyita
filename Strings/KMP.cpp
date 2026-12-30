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
KMP: busca todas las veces que aparece un patron en un texto

Uso:
    - kmp(t, p): posiciones de t donde empieza p, ordenadas. Cuenta tambien las que se superponen
    - bordes(s): b[i] = largo del borde mas grande de s[0..i]
      Borde: pedazo que esta igual al principio y al final, sin ser el string entero

Orden:
    - bordes(s): O(|s|)
    - kmp(t, p): O(|t| + |p|)

Rango:
    - Posiciones 0 indexadas
    - p no puede ser vacio

Tener en cuenta:
    - No usa hash, asi que no hay riesgo de colision
    - Periodo mas chico de s: per = n - bordes(s)[n-1]. Si n % per == 0, s es un pedazo de largo per repetido

Ejemplo:
    - kmp("abacaba", "aba") = {0, 4}
    - bordes("abacaba") = {0, 0, 1, 0, 1, 2, 3}
*/

vector<int> bordes(const string &s) {
    vector<int> b(SZ(s));
    forr(i, 1, SZ(s)) {
        int j = b[i-1];
        while(j && s[i] != s[j]) j = b[j-1]; // no coincide: pruebo con un borde mas chico
        b[i] = j + (s[i] == s[j]);
    }
    return b;
}

vector<int> kmp(const string &t, const string &p) {
    vector<int> b = bordes(p), pos; int j = 0; // j = cuantas letras de p ya coinciden
    forn(i, SZ(t)) {
        while(j && (j == SZ(p) || t[i] != p[j])) j = b[j-1];
        if(t[i] == p[j]) j++;
        if(j == SZ(p)) pos.pb(i-j+1);
    }
    return pos;
}