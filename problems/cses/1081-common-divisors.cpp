// Problema: https://cses.fi/problemset/task/1081
// Estado: AC
// Tags: Number Theory, Sieve
// Fecha: 2026-12-12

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

const int MAX_VAL = 1000000;
int freq[MAX_VAL + 1];

void solve(){
    int n;
    cin >> n;
    
    int max_x = 0;
    forr(i, 0, n){
        int x;
        cin >> x;
        freq[x]++;
        max_x = max(max_x, x);
    }

    rof(g, max_x, 1){
        int divisibles = 0;
        for(int mult = g; mult <= max_x; mult += g){
            divisibles += freq[mult];
            if(divisibles >= 2){
                cout << g;
                return;
            }
        }
    }
}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout); // Descomenta esta linea si queremos que la salida vaya a un archivo
#endif
    
    int t=1; 
    // cin>>t; // CSES 1081 solo tiene un caso de prueba por ejecucion
    while(t--){solve();cout<<'\n';}

    return 0;
}