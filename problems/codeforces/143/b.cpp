// Problema: https://codeforces.com/contest/143/problem/B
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

    string s; cin>>s;

    string a= {};
    string b = a;
    bool flag = false;

    bool allzeros = false;

    bool flag2 = false;

    if(s[0] == '-') flag2 = true;

    for(char &x:s){

        if(x == '-') continue;
        if( x == '.') {flag = true; continue;}
        if( !isdigit(x) ) continue;

        if(flag) b.pb(x);
        else{
            if( x != '0') allzeros = false;

            a.pb(x);
        }

    }

    if( flag2) cout<<"(";

    cout<<"$";

    if(allzeros) cout<<"0";
    else {

        int pos = ( sz(a) % 3);
        int i;
        forr(i,0,sz(a)){

            if( i!=0 && pos == i % 3) cout<<",";


            cout<<a[i];

        }

        cout<<".";

    }
    

    if(sz(b) >= 2) cout<<b[0]<<b[1];
    else {
        if(sz(b) == 1) cout<<b[0]<<0;
        else cout<<"00"; 
    }

    
    if( flag2) cout<<")";

    
    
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