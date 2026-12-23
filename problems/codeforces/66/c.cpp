// Problema: https://codeforces.com/contest/66/problem/C
// Estado: WIP
// Tags: grafos con string!?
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
 
    map<string,vector<string>> adj;
    map<string,string> parent;
    map<string,int> count_files;
    unordered_set<string> folders;

    string s; 
    
    while(cin>>s){
    
        string folderName = {};

        // diskName
        int i;

        string aux = {};

        string p = {};

        int level = 1;

        forr(i,3, sz(s) ){

            char x = s[i];

            if( x == '\\' ) {

                // folderName+depth+disk
                aux += ( level + '0');
                aux+= s[0];
                folders.insert(aux);
                
                if(!sz(p)){

                    p = aux;
                    aux = {};
                    level++;
                    continue;
                    // es el primer folder
                } else {

                    aux+=p;
                    adj[p].pb(aux);
                    p = aux;
                    aux = {};

                }

                level++;
                aux = {};
            
            } else {
                
                aux+=x;

            }

        }

        // fileName
        count_files[p]++; 

    } // fin while
    
 
    int mx_files = 0 , mx_folders = 0;

    for(auto &x:folders){

        int tam = 0;
        int files = 0;
        queue<string> q;
        q.push(x);
        
        while(!q.empty()){

            string u = q.back();

            cout<<"->"<<u<<' ';

            tam += sz( adj[u] ); q.pop();
            files += count_files[u];

            for( auto&y: adj[u] ) q.push(y);

            
        }

        cout<<'\n';

        mx_files = max(mx_files,files);
        mx_folders = max(tam,mx_folders);

    }

    cout<<mx_folders<<' '<<mx_files<<'\n';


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