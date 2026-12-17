// Problema: Bad LaTeX
// Estado: AC
// Tags:
// Fecha: 2026-12-15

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
    string s;
    getline(cin, s);

    int n = sz(s);
    int i = 0;

    while(i < n){
        if(s[i] == '^' || s[i] == '_'){
            cout << s[i++];
            if(i < n && s[i] == '{'){
                int depth = 0;
                while(i < n){
                    cout << s[i];
                    if(s[i] == '{') depth++;
                    else if(s[i] == '}') depth--;
                    i++;
                    if(depth == 0) break;
                }
            } else {
                while(i < n && isdigit(s[i])){
                    cout << s[i++];
                }
            }
            continue;
        }

        if(isdigit(s[i])){
            int start = i;
            string num = "";
            while(i < n && isdigit(s[i])){
                num += s[i++];
            }

            bool bad_left  = (start > 0 && isalpha(s[start - 1]));
            bool bad_right = (i < n && (isalpha(s[i]) || s[i] == '^' || s[i] == '_'));

            if(bad_left || bad_right || num[0] == '0'){
                cout << num;
                continue;
            }

            int zeros = 0;
            rof(j, sz(num) - 1, 0){
                if(num[j] == '0') zeros++;
                else break;
            }

            if(zeros < 4){
                cout << num;
            } else if(num[0] == '1' && zeros + 1 == sz(num)){
                //  exacta de 10
                cout << "10^{" << zeros << "}";
            } else {
                cout << num[0];
                int sig = sz(num) - zeros;
                if(sig > 1){
                    cout << ".";
                    forr(j, 1, sig){
                        cout << num[j];
                    }
                }
                cout << "\\cdot10^{" << (sz(num) - 1) << "}";
            }
            continue;
        }

        cout << s[i++];
    }
}

int main(){
    fast;
    
#ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
#endif
    
    int t = 1;
    cin>>t;
    cin.ignore();
    while(t--){
        solve();
        cout<<'\n';
    }

    return 0;
}