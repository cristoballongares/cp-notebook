// Problema: 
// Estado: AC
// Tags: binary search, sortings, greedy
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

bool check(const vi &a, ll k, ll x){

  int mid = a.size() /  2;


  for(int i = mid ; i < a.size() ; i++){

      if( a[i] < x ) {

        k-= ( x - a[i]);

        if(k < 0) return false;


      }

  }

  return true;


}

void solve(){
  
    int n;
    ll k;
    cin>>n>>k;

    vi a(n);
    for(int &x:a) cin>>x;

    if( n == 1){
      cout<<a[0] + k; return ;
    }


    sort(all(a));

    ll l = a[ n / 2 ], r = 2000000005LL;


    ll ans = l;

    while(l <= r){

      ll mid = l + ( r - l ) / 2;

      if(check(a,k,mid)){
        
        ans = mid ;
        l = mid + 1;

      } else r = mid - 1;

    }

    cout<<ans;


}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
//    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout); // Descomenta esta linea si queremos que la salida vaya a un archivo
#endif
    
    int t=1; 
  //  cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}
