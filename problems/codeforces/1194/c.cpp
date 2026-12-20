// Problema: https://codeforces.com/contest/1194/problem/C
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
    string s,t,p; cin>>s>>t>>p;

    // two pointers?
    // verificar que s sea substring de t, apoyandonos de p con los caracteres que hagan falta

    map<char,int> need;
    map<char,int> have;

    for(char &x:t) need[x]++;
    for(char &x:p) have[x]++;

    int i = 0;

    while( i < sz(t)){

        char a, b;
    
        b = t[i];

        if( i < sz(s) ) a = s[i];
        else a = ' ';

        if(  a!=b ){

            if( have[b] > 0 ){

                have[b]--;
                if( i < sz(s) ) s.insert( s.begin() + i, b );
                else            s.pb(b);

            } else {
            
                cout<<"NO"; return ;
            
            }

        }

        i++;

    }

    // cout<<s<<'\t';

    cout<< ( s == t ? "YES":"NO");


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