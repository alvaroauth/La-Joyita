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
Floyd-Warshall: distancia minima entre todos los pares de nodos

Cual usar:
    - floyd: todos los pesos positivos (o 0)
    - floyd_negativos: puede haber pesos negativos. Tambien avisa si hay un ciclo negativo

Uso:
    - Armar la matriz:
        vector<vector<tipo>> d(n, vector<tipo>(n, INF));
        forn(i, n) d[i][i] = 0;
        d[u][v] = min(d[u][v], w); por cada arista. No dirigido: tambien d[v][u]
    - floyd(d) o floyd_negativos(d): deja en d[i][j] la distancia minima de i a j

Orden (las dos):
    - Tiempo: O(n^3)
    - Memoria: O(n^2)

Rango:
    - Nodos 0 indexados
    - n hasta 500 (unos 0.2 s)

Tener en cuenta:
    - Si no hay camino, d[i][j] = INF
    - Para usar int: tipo = int, INF = 1e9

Ejemplo: 0 -> 1 (4), 1 -> 2 (3), 0 -> 2 (9)
    - d[0][2] = 7, d[2][0] = INF
*/

typedef long long tipo;
const tipo INF = 1e18;

// Pesos positivos. k = nodo por el que se puede pasar en el medio
void floyd(vector<vector<tipo>> &d) {
    int n = SZ(d);
    forn(k, n) forn(i, n) forn(j, n) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
}

/*
Con pesos negativos

Uso:
    - floyd_negativos(d): true si hay un ciclo negativo. En ese caso las distancias no sirven

Tener en cuenta:
    - No dirigido con una arista negativa: siempre hay ciclo negativo (ir y volver)

Ejemplo: 0 -> 1 (4), 1 -> 2 (-2), 0 -> 2 (5)
    - d[0][2] = 2, d[2][0] = INF
*/

bool floyd_negativos(vector<vector<tipo>> &d) {
    int n = SZ(d);
    // Saltea los INF: INF + (-5) es menor que INF, y pareceria que hay camino
    forn(k, n) forn(i, n) if(d[i][k] < INF) forn(j, n) if(d[k][j] < INF)
        d[i][j] = max(-INF, min(d[i][j], d[i][k] + d[k][j])); // tope: con un ciclo negativo se pasa de rango
    forn(i, n) if(d[i][i] < 0) return true; // ciclo negativo
    return false;
}
