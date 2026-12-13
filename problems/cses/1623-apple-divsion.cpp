// Problema: https://cses.fi/problemset/task/1623
// Estado: AC
// Tags: Complete Search, Bitmask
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

void solve(){
    int n;
    cin >> n;
    
    vll p(n);
    ll total = 0;
    forr(i, 0, n){
        cin >> p[i];
        total += p[i];
    }

    ll ans = total; // Diferencia maxima posible (un grupo vacio y el otro con todo)

    // Iteramos todas las mascaras de bits desde 0 hasta (2^n) - 1
    forr(mask, 0, (1 << n)){
        ll sum1 = 0;
        forr(i, 0, n){
            if(mask & (1 << i)){
                sum1 += p[i];
            }
        }
        ll sum2 = total - sum1;
        ans = min(ans, abs(sum1 - sum2));
    }

    cout << ans;
}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout); // Descomenta esta linea si queremos que la salida vaya a un archivo
#endif
    
    int t=1; 
    // cin>>t; // CSES 1623 solo tiene un caso de prueba
    while(t--){solve();cout<<'\n';}

    return 0;
}