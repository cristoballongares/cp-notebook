// Problema: https://codeforces.com/contest/1127/problem/C
// Estado: AC
// Tags: binary search, constructive, greedy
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

    // tenemos n naranjas y n bolsas
    // a = {a_1,a_2,...,a_n}
    // donde a_i indica en que bolsa colocaremos la naranja i
    // minimizar max(i*c_i)
    // busqueda binaria?, minimizar un maximo...

    // para cada bolsa podemos utilizar como maximo floor( k / i).
    // donde k es el cantidato al menor costo posible
    // si podemos repartir todas las naranjas con costo maximo a
    // tambien podemos hacerlo con costos maximos a+1,a+2,a+3, con cualquier b>a
    //////!!!
    // he resuelto varios problemas muuy similares a este, el c, jajaja, yeii!!
    int n; cin>>n;

    int l = 1 , r = n;

    while( l<r ){

        int m = l +( r - l) / 2;

        ll sum =0 ;
        int i;

        FOR(i,1,m) sum+= (i * (m/i)); 
        
        if(sum>=n) r = m;
        else l = m+1;

    }

    int k = l;
    cout<<k<<'\n';

    // ahora construiimos las bolsas
    int quedan = n;
    int bag = 1;

    for(int i = k; i>=1; i--){

        // cuantas bolsas de tam i podemos llenar
        int cnt = min( k / i , quedan / i);
        // ojo, sin superar el costo k

        for(int j = 0 ; j < cnt ; j++){

            for( int x = 0 ; x < i ; x++){
                cout<<bag<<' ';
            }
            bag++;

        }
        
        quedan -= cnt * i;

    }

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