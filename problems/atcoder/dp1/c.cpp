// Problema: https://atcoder.jp/contests/dp/tasks/dp_c
// Estado: AC
// Tags: dp
// Fecha: 2026-12-29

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
int n;

vector<vi> p(1e5+1, vi(3, -1));
vector<vi> memo(1e5+1, vi(3, -1));

ll dp(int i, int j){
    if ( i==n ) return 0;
    if ( memo[i][j]!=-1 ) return memo[i][j];

    ll ans = 0;
    forr(k,0,3){
        if ( k!=j ){
            ans = max(ans, p[i][k] + dp(i+1, k));
        }
    }

    return memo[i][j] = ans;
}

void solve(){

    cin>>n;

    int i;
    forr(i,0,n){
        int a,b,c; cin>>a>>b>>c;
        p[i][0] = a;
        p[i][1] = b;
        p[i][2] = c;
    }

    ll sol = 0;
    
    forr(i,0,3){
        sol = max(sol, dp(0,i));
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
    // cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}