// Problema: https://codeforces.com/contest/996/problem/A
// Estado: AC
// Tags: binary search, greedy
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

#define fast ios::sync_with_stdio(false); cin.tie(nullptr)

#define forr(i,a,b) for(int i=(a);i<(b);i++)
#define pb push_back
#define sz(x) (int)(x).size()

struct lab{
    ll s, p;
};

void solve(){
    //examen 9 de octubre 7 am simulacion
    // traer form
    int n;
    ll k;
    cin>>n>>k;

    vector<lab> v;
    ll mn=4e18;

    forr(i,0,n){

        ll a,b,c;
        cin>>a>>b>>c;

        ll s=a+b+c;
        ll p;

        mn=min(mn,s);

        if(a==b && b==c){
            p=-1;
        }
        else if(!(a<=b && b<=c)){
            p=0;
        }
        else{

            ll d=4e18;

            if(a<c) d=min(d,b-a+1);
            if(a<b) d=min(d,c-b+1);

            p=2*d;
        }

        v.pb({s,p});
    }

    auto ok = [&](ll x){

        ll cur=0;

        for(auto [s,p]:v){

            if(s>=x) continue;

            if(p==-1) return false;

            ll c=x-s+p;

            if(cur>k-c) return false;

            cur+=c;
        }

        return cur<=k;
    };

    ll l=mn, r=mn+k+1;

    while(l+1<r){

        ll m=l+(r-l)/2;

        if(ok(m)) l=m;
        else r=m;
    }

    cout<<l;
}

int main(){
    fast;

    int t;
    cin>>t;

    while(t--){
        solve();
        cout<<'\n';
    }

    return 0;
}