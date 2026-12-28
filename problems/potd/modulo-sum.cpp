// Problema: 
// Estado: AC
// Tags: 
// Fecha: 2026-12-27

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

    int n, m; cin>> n>>m;

    if ( n>=m ){
        cout << "YES"; return;
    }

    vector<bool> viejo(m, false);
    viejo[0] = true;

    int i;
    forr(i,0,n){
        int a; cin>>a;
        a %= m;
        
        vector<bool> nuevo = viejo;
        
        int r;
        forr(r,0,m){
            
            if (viejo[r]){
                int x = (r + a) % m;     
                if (x == 0) {
                    cout<<"YES"; return ;
                }
                nuevo[x] = true;
            }

        }

        viejo = nuevo;
    }

    cout<<"NO";


    
}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout); // Descomenta esta linea si queremos que la salida vaya a un archivo
#endif
    
    int t=1; 
    // cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}