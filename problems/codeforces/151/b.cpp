// Problema: https://codeforces.com/contest/151/problem/B
// Estado: AC
// Tags: 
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

    int n; cin>>n;

    vector<string> names;

    map<string,string> type;

    map<string,tuple<int,int,int>> count;

    map<string,int> order;

    int og = n;

    while( n --) {

        int q; cin>>q;
        string name; cin>>name;
        names.pb(name);

        order[name] = (og - n);

        while( q-- ){

            string dummy, number = {}; cin>>dummy;
            
            for(char &x:dummy){
                if(x!='-')number+=x;
            }

        
            // existe?
            if( type.count(number) ) {
             
                if( type[number] == "taxi") get<0>(count[ name ])++;
                else if( type[number] == "pizza") get<1>(count[ name ])++;
                else get<2>(count[name])++;

                continue;
                
            }

            // son unicos?
            int i;
            bool uniq = true;

            forr(i,1,sz(number)){
                if( number[i-1] != number[i] ) {
                    uniq = false; break;
                }
            }

            if(uniq){
                // type[number] = "taxi";
                get<0>(count[ name ])++;

                continue;

            }

            bool flag = true;

            // decrece?

            forr(i,1,sz(number)){

                int a = number[i-1] - '0', b = number[i] - '0';

                if( b >= a ){
                    flag = false; break;
                }

            }

            if(flag){
                type[number] = "pizza";
                get<1>(count[ name ])++;

            } else { 
                
                type[number] = "girl";
                get<2>(count[ name ])++;

            }

        }

    }



    int mx = 0;
    int i;
    vector<string> sol;

    // taxi

    cout<<"If you want to call a taxi, you should call: ";

    for(auto &x: count){
        mx = max( get<0>(x.second), mx );
    }

    
    for(auto &x: count){
        if( mx == get<0>(x.second) && mx > 0) sol.pb( x.first );
    }

    sort(all(sol), [&](string a, string b){

        return order[a] < order[b];

    });


    forr(i,0,sz(sol)){
    
        cout<<sol[i];
        if( i == sz(sol) - 1) cout<<".\n";
        else cout<<", ";
    }

    if( mx == 0 && sz(sol) == 0){


        forr(i,0,sz(names)){
    
        cout<<names[i];
        if( i == sz(names) - 1) cout<<".\n";
        else cout<<", ";

        }

    }



    mx = 0;
    sol = {};

    // pizza

    cout<<"If you want to order a pizza, you should call: ";

    for(auto &x: count){
        mx = max( get<1>(x.second), mx );
    }

    
    for(auto &x: count){
        if( mx == get<1>(x.second) ) sol.pb( x.first );
    }

    sort(all(sol), [&](string a, string b){

        return order[a] < order[b];

    });

    forr(i,0,sz(sol)){
    
        cout<<sol[i];
        if( i == sz(sol) - 1) cout<<".\n";
        else cout<<", ";
    }

    if( mx == 0 && sz(sol) == 0){


        forr(i,0,sz(names)){
    
        cout<<names[i];
        if( i == sz(names) - 1) cout<<".\n";
        else cout<<", ";

        }

    }


    mx = 0;
    sol = {};

    // girls

    cout<<"If you want to go to a cafe with a wonderful girl, you should call: ";

    for(auto &x: count){
        mx = max( get<2>(x.second), mx );
    }

    
    for(auto &x: count){
        if( mx == get<2>(x.second) ) sol.pb( x.first );
    }

    sort(all(sol), [&](string a, string b){

        return order[a] < order[b];

    });


    forr(i,0,sz(sol)){
    
        cout<<sol[i];
        if( i == sz(sol) - 1) cout<<".";
        else cout<<", ";
    }


    if( mx == 0 && sz(sol) == 0){


        forr(i,0,sz(names)){
    
        cout<<names[i];
        if( i == sz(names) - 1) cout<<".";
        else cout<<", ";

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