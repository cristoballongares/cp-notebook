// Problema: 
// Estado: AC
// Tags: number theory, sieve, sortings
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

const int MAX_VAL = 1e6 + 5; int spf[MAX_VAL];

void sieve(){

    int i;
    for(i = 1; i <= 1000000 ; ++i) spf[i] = i;


    for( i = 2; i * i <= 1000000; ++i){

        if(spf[i] == i){

            for(int j = i * i ; j <= 1000000; j+=i){

                if(spf[j] == j) spf[j] = i;

            }

        }

    }

}


void solve(){

    int n,q; cin>>n>>q;
    
    vector<int> querys(q);
    for(int &x:querys) cin>>x;

    sieve();


    // [factorizacion][valor]
    vector<pair<vector<int>, int>> factores(n);

    factores[0].second = 1;
    factores[0].first = {};

    for(int i = 2; i <= n ; i++){

        int x = i;
        int pos = i;
        --pos;
        factores[pos].second = i;

        while(x!=1){

            factores[pos].first.push_back(spf[x]);
            x = x / spf[x];

        }

        sort(factores[pos].first.begin(), factores[pos].first.end());

    }

    sort(factores.begin(), factores.end());

    for(int &x:querys) {

        int q = --x;

        cout<<factores[q].second<<'\n';

    }

}

int main(){
    
    fast;

    int t=1; 
    // cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}