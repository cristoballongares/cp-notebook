// Problema: https://cses.fi/problemset/task/1715
// Estado: AC
// Tags: combinatorics, math
// Fecha: 2026-12-15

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

ll binpow(ll a, ll b){
    ll res = 1;
    a %= MOD;
    while(b > 0){
        if(b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

ll inv(ll n){
    return binpow(n, MOD - 2);
}

void solve(){
    string s;
    cin >> s;
    int n = sz(s);

    vll fact(n + 1, 1);
    FOR(i, 1, n){
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    vi freq(26, 0);
    for(char c : s){
        freq[c - 'a']++;
    }

    ll ans = fact[n];
    forr(i, 0, 26){
        if(freq[i] > 1){
            ans = (ans * inv(fact[freq[i]])) % MOD;
        }
    }

    cout<<ans;
}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
#endif
    
    int t = 1; 
    // cin >> t;
    while(t--){
        solve();
        cout << '\n';
    }

    return 0;
}