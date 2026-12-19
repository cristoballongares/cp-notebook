// Problema: https://codeforces.com/contest/5/problem/B
// Estado: AC
// Tags: 
// Fecha: 2026-12-18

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
    
    string s;
    vector<string> a;
    bool flag = false;

    int mx = 0;

    while(getline(cin,s)){
        a.pb(s);
        mx = max(mx,sz(s));
    }

    // cout<<mx;

    int w = mx + 2;

    int i;
    forr(i,0,w) cout<<"*";
    cout<<'\n';

    for(string &x:a){

        cout<<"*";

        int izq,der;

        if(sz(x) == 0){
            int k;
            forr(k,0,mx)cout<<' ';
            cout<<"*\n";
            continue;
        }
        
        int r = mx - sz(x);



        if(r & 1){

            der = ( r + 1) / 2;
            izq = --der;
            ++der;

            if(flag){ swap(izq,der); flag = !flag;}
            else      flag = !flag;

        } else {
            izq = der = ( r ) / 2;
        }

        
        int j;

        forr(j,0,izq) cout<<' ';
        cout<<x;
        forr(j,0,der)cout<<' ';
        cout<<"*";

        cout<<'\n';

    }

    forr(i,0,w) cout<<"*";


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