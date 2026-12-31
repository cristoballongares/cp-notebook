// Problema: https://atcoder.jp/contests/dp/tasks/dp_b
// Estado: AC
// Tags: dp
// Fecha: 2026-12-30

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

    int n,k; cin>>n>>k;

    vll a(n+1);

    int i;
    forr(i,1,n+1) cin>>a[i];
    vll dp(n+1, INF);
    dp[0] = 0;
    dp[1] = 0;

    forr(i, 2, n+1){
        
        int j;
        forr(j, max(1, i-k), i){

            dp[i] = min(dp[i], dp[j] + abs(a[i] - a[j]));
            
            // if(i==3) cout<<a[i]<<' '<<dp[i]<<' '<<i<<' '<<j<<' '<<dp[j]<<' '<<abs(a[i] - a[j])<<'\n';
        }


    }
    // cout<<dp[2]<<'\n';        
    cout<<dp[n];

    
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