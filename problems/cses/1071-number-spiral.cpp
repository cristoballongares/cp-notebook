// Problema: https://cses.fi/problemset/task/1071
// Estado: AC
// Tags: 
// Fecha: 2026-12-09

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

    ll x,y; cin>>x>>y;

    ll sol = 1;
    ll c;

    ll x2 = 1, y2 = 1;

    if( y <= x){

        if(x & 1) {
        
            // x = max(0LL,--x);
            --x;

        } else {

            // y = max(0LL,--y);
            --y;
            y = -1LL * y;

        }

        x2 = x*x;

        sol = x2 + y;

    } else {
    
        // x = max(0, --x);
        --x;

        if( y % 2 == 0){

            // y = max(0LL, --y);
            --y;
            x++;

        } else {
            x = -1LL * x;
        }


        y2 = y*y;

        sol = y2 + x;

    }

    cout<<sol;
    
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