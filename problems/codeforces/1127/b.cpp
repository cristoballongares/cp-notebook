// Problema: https://codeforces.com/contest/1127/problem/B
// Estado: AC
// Tags: dp, greedy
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
    
    int n; cin>>n;
    vll a(n);

    for(ll &x:a)cin>>x;

    ll ans = a[0];
    
    // f_1(s) = a_i
    // f_2(s) = s + a_i
    // f_3(s) = 2s + a_i

    // primera pasada, maximos prefijos
    ll s = a[0];

    forr(i,1,n){
        
        ans = max(ans, a[i] + abs(s));
        s = max({a[i], s + a[i], 2*s+a[i]});

    }

    s = a[0];

    // consideremos los dos extremos posibles de s
    // otra pasada pero con minimos prefijos
    // que riesgo mandarlo sin probar mas xD

    forr(i,1,n){

        ans = max(ans,a[i]+abs(s));
        s = min({a[i], s + a[i], 2*s+a[i]});

    }

    cout<<ans;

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