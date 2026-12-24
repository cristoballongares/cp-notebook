// Problema: https://codeforces.com/contest/66/problem/C
// Estado: AC
// Tags: strings, graphs
// Fecha: 2026-12-19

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
 
    map<string, set<string>> adj;
    map<string, int> count_files;
    unordered_set<string> folders;

    string s; 
    
    while(cin >> s){
        string curr_path = s.substr(0, 2);
        string p = "";

        forr(i, 3, sz(s)){
            if(s[i] == '\\'){
                string folder = s.substr(0, i);
                folders.insert(folder);

                if(!p.empty()){
                    adj[p].insert(folder);
                }
                p = folder;
            }
        }

        count_files[p]++;
    }

    int mx_files = 0, mx_folders = 0;

    for(const auto &x : folders){
        int tam = 0;
        int files = 0;

        queue<string> q; q.push(x);
        
        while(!q.empty()){

            string u = q.front();
            q.pop();

            tam += sz(adj[u]);
            files += count_files[u];

            for(const auto &y : adj[u]){
                q.push(y);
            }

        }

        mx_files = max(mx_files, files);
        mx_folders = max(mx_folders, tam);
    
    }

    cout<<mx_folders<< ' ' <<mx_files;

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