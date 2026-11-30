// Problema: https://codeforces.com/contest/1063/problem/B
// Estado: AC
// Tags: graphs, 0-1 bfs, grid
// https://codeforces.com/contest/1063/problem/B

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

vector<int> dx = {1,-1,0,0};
vector<int> dy = {0,0,1,-1};

bool isValid(int &x, int &y, int &n, int &m){

    return ( x >= 0 && y >= 0 && x < n && y < m);

}

void solve(){
 
    int n,m; cin>>n>>m;
    int r,c; cin>>r>>c;
    int x,y; cin>>x>>y;

    vector<vector<char>> tab(n,vector<char>(m));
    
    for(vector<char> &i: tab){

        for(char &j:i) cin>>j;

    }

    vector<vi> d(n,vi(m,0));
    deque<pii> q;
    q.push_front({x-1,y-1});
    d[x-1][y-1] = 0;

    int count = 0;

    while(!q.empty()){

        pii u = q.front(); q.pop_front();

        int xu = u.first;
        int yu = u.second;

        for(int k = 0; k < 4; k++){

            int X = xu + dx[k], Y = yu + dy[k];

            if(isValid(X,Y,n,m)){

                if(tab[X][Y] != '*'){

                    if(k > 1){

                        // Movimientos horizontales
                        
                        tab[X][Y] = tab[x][y] + 1;


                    } else {

                        // Significa que hizo un movimiento pa arriba o pa abajo
                        count++;
                        d[X][Y] = 0;

                    }

                }

            }

        }

    }

    for(vi &i: d){

        for(int &j:i) cout<<j<<' ';
        cout<<'\n';

    }



}

int main(){
    fast;
    
    int t=1; 
    // cin>>t;
    while(t--){solve();cout<<'\n';}

    return 0;
}