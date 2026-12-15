// Problema: https://cses.fi/problemset/task/2217
// Estado: WIP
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

    int n,q; cin>>n;

    int i;

    // num, pos
    unordered_map<int,int> um;
    
    // cambio respecto al og?
    unordered_map<int, bool> change;

    vector<int> a(n+1); FOR(i,1,n) cin>>a[i], um[a[i]] = i;

    int sol = 1;

    forr(i,1,n){

        change[i] = false;

        if( um[i] > um[i+1] ){
            change[i] = true;
            sol++;
        } else continue;

    }



    while(q--){

        int l,r; cin>>l>>r;

        // posiciones originales
        int x = um[ a[l] ], y = um[ a[r] ];

        um[ a[l] ] = y;
        um[ a[r] ] = x;
        
        // se podra hacer con swap( a[l] , a[r] ) ? xd

        x = a[l]; y = a[r];

        if( (x > 1 && x < n) || ( y > 1 && y < n) ){

            int prev, next;
            
            // para x
            prev = --x;
            next = ++x;

            if( um[prev] > um[x]){

                sol += ( change[prev] ? 1 : -1 );
                change[prev] = true;

            }

            if( um[x] > um[next] ){

                sol += ( change[prev] ? 1 : -1 );
                change[x] = true;

            }

            prev = --y;
            next = ++y;

            if( prev == x && next != x) {

                
                if( um[y] > um[next] ){

                    sol += ( change[prev] ? 1 : -1 );
                    change[y] = true;

                }

            } else if( prev != x && next == x){

                if( um[prev] > um[y] ){

                    sol += ( change[prev] ? 1 : -1 );
                    change[prev] = true;

                }
            } else continue;

        } else {

            int mn = min(x,y);
            int mx = max(x,y);

            if(mn == 1){

                if( um[1] > um[2] ) {
                    
                    sol += ( change[1] ? 1 : -1 );
                    change[y] = true;


                }

            }

            

        }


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