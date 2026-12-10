// Problema: https://cses.fi/problemset/task/1092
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
 
    ll n; cin>>n;

    ll sum = (n * (n + 1))/2;

    if( sum & 1){
        cout<<"NO"; return ;
    }

    cout<<"YES\n";

    if( n == 3){
        cout<<1<<"\n3 \n2 \n1 2"; return ;
    }

    vector<bool> used(n+1,false);
    vll a,b;

    ll as = n;
    
    a.pb(n);
    used[n] = true;
    for(ll i = n-1 ; i>=1 ; i--){
        
        if( as + i <= (sum/2)){
            as+=i;
            a.pb(i);
            used[i] = true;
        }

        if(as == (sum / 2)) break;

    }

    for(ll i = 1 ; i<=n ; i++){
        if(!used[i])b.pb(i);
    }

    cout<<sz(a)<<'\n'; for(ll&x:a)cout<<x<<' ';
    cout<<'\n';

    cout<<sz(b)<<'\n'; for(ll&x:b)cout<<x<<' ';

    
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