// Problema: 
// Estado: AC
// Tags: bitmasks, precomputation, greedy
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
    vi a(n);
    for(int &x:a)cin>>x;

    vector nxt(n + 1, vector<int>(30,n));


    for(int i = n - 1 ; i >= 0 ; i--){

      nxt[i] = nxt[i+1];

      for(int j = 0 ; j < 30 ; j++){

          if(~a[i] >> j & 1) nxt[i][j] = i;
        

      }

    }

    int q; cin>>q;

    while(q--){

      int l,k; cin>>l>>k;
      l--;

      int ans = l;
      int res = n;

      for(int i = 29; i >= 0 ; i--){

          if( k >> i & 1){

              res = min(res,nxt[l][i]);

          } else {

              ans = max(ans, min(res,nxt[l][i]));

          }
              

      }

      ans = max(ans,res);

      if( ans <= l) {
        cout<<-1<<' ';
      } else cout<<ans<<' ';

    }


}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout); // Descomenta esta linea si queremos que la salida vaya a un archivo
#endif
    
    int t=1; 
    cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}
