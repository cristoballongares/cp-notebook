// Problema: https://codeforces.com/contest/1127/problem/D
// Estado: AC
// Tags: constructive, math
#include <bits/stdc++.h>
using namespace std;

// tipos
using ll  = long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using vi  = vector<int>;
using vll = vector<ll>;

// fast io
#define fast ios::sync_with_stdio(false); cin.tie(nullptr)

// loops
#define forr(i,a,b) for(int i=(a);i<(b);i++)
#define FOR(i,a,b) for(int i=(a);i<=(b);i++)
#define rof(i,a,b) for(int i=(a);i>=(b);i--)

// utileria
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
#define pb push_back
#define fi first
#define se second

// mates
#define MOD 1000000007LL
#define INF 1e18

// debugging

#ifdef LOCAL
    #define dbg(x) cerr << #x << " = " << x << "\n"
    #define dbgv(v) cerr << #v << " = "; for(auto x : v) cerr << x << " "; cerr << "\n"
    #define dbgm(m) cerr << #m << ":\n"; for(auto row : m){ for(auto x : row) cerr << x << " "; cerr << "\n";}
#else
    #define dbg(x)
    #define dbgv(v)
    #define dbgm(m)
#endif

// -------------------------------------------

void solve(){

   // disparar laseres para dalre al robot, pero no sabemos donde esta y tampoco podemos ver como se mueve........................
   // cada segundo podemos escoger un entero v tal que 2<=v<=2n y se disparara un laser a todas las casillas que cumplan
   // r + c = v, una diagonal completa del tablero
   // despues de cada disparo el robot puede moverse
   // arriba (r+1,c) = v+1 (???
   // derecha (r, c+1) = v+1
   // abajo-izq (r-1,c-1) = v-2

   int n; cin>>n;

   vi ans;

   if ( n % 3 != 0 ){

    // WHATTTTTTTTT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    // askljdlakjsdlkajdslajsdljljk

    // no pude llegar a mucho para el C:()

    // recorremos tres veces las diagonales pares
        for(int rep = 0 ; rep < 3 ; rep++) for(int v = 2*n ; v>=2 ; v-=2) ans.pb(v);


    } else {

        for(int v = 2*n ; v>=2 ; v-=2) ans.pb(v);
        for(int v = 2*n-1 ; v>=2 ; v-=2) ans.pb(v);
        
        // para alcanzarlo ya de perdis...
        for(int v = 2*n ; v>=2 ; v-=2) ans.pb(v);


    }

    cout<<sz(ans)<<'\n';

    for(int &x:ans)cout<<x<<' ';

}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout); // Descomenta esta linea si queremos que la salida vaya a un archivo
#endif
    
    int t=1; 
    cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}