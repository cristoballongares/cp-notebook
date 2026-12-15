// Problema: 
// Estado: AC
// Tags:
// Fecha: 2026-12-14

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
    
    vector<vll> pl(28,vll(s.size()+1,0));

    int i,j;

    pl[s[0] - 'a'][1] = 1;

    forr(i,1,s.size()){
        char c = s[i];

        forr(j,0,27){

            // pasamos los del indice anterior al nuevo
            pl[j][i+1] += ( pl[j][i] );
            
            // si es igual tenemos uno nuevo, lo agregamos
            if( j  == c - 'a') pl[j][i+1]++;
            

        }

    }

    int q; cin>>q;
    int og = q;
    while(q--){

        ll l,r; cin>>l>>r;
        ll szz = r - l +1;
        ll ld = 0;

        forr(j,0,27){
            // cout<<"\t comprobando para: "<< (static_cast<char>(j + 'a'))<<' ';
            if( pl[j][r] - pl[j][l-1] > 0) ld++;
            // cout<<'\n';
        }

        // cout<<"q: "<<( og - ( q ))<<' '<<ld<<'\n';

        if( ld >= 3 || ( s[r-1] != s[l-1] && szz == 3 ) || szz < 2 || s[r-1] != s[l-1]) cout<<"Yes";
        else cout<<"No";

        cout<<'\n';

    }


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