// Problema: https://codeforces.com/problemset/problem/698/A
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

vi a(102, 0);
int n;


int f(int a, int b){
    if(a == b || b == 0)  return 1;
    if(a != b || (a == 0 && b != 0 )) return 0;
    return 1; // descansar es la unica opcion

}

vi memo(101, -1);

int dp(int d,int k){

    if(d == n) return memo[d] = f(k,a[n]);

    if(memo[d] != -1) return memo[d];

    int ans = 1e9;
    
    if( a[d] == 0 ) ans = min(ans, dp(d+1,0) + 1); // descanso
    if( a[d] == 1 ){

        if(k == 1) ans = min(ans, dp(d+1,0) + 1); // descanso
        else ans = min(ans, dp(d+1,1)); // contest

    } else if(a[d] == 2){

        if(k == 2) ans = min(ans, dp(d+1,0) + 1); // descanso
        else ans = min(ans, dp(d+1,2)); // gym

    } else if(a[d] == 3){

        if(k == 1) ans = min(ans, dp(d+1,2)); // gym
        else if(k == 2) ans = min(ans, dp(d+1,1)); // contest
        else {
            ans = min(ans, dp(d+1,0) + 1); // descanso
            ans = min(ans, dp(d+1,1));
            ans = min(ans, dp(d+1,2));
        } // contest

    }
    return memo[d] = ans;
}

void solve(){
    
    cin>>n;

    forr(i,1,n+1) cin>>a[i];

    dp(1,0);
    
    int i;
    // forr(i,1,n+1) cout<<memo[i]<<" ";
    // cout<<"\n";
    cout<<memo[1];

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