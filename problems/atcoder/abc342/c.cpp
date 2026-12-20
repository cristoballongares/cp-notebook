// Problema: https://atcoder.jp/contests/abc342/tasks/abc342_c
// Estado: AC
// Tags: strings, implementation
#include<bits/stdc++.h>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n; cin>>n;
    string s; cin>>s;
    int q; cin>>q;

    vector<char> og(26);

    for(int i = 0; i < 26 ; i++) og[i] = 'a '+i;

    while(q--){

        char a,b; cin>>a>>b;
        
        for(int i = 0 ; i < 26 ; i++){
            if(a == og[i]) og[i] = b;
        }

    }

    for(char &x:s) cout<<og[x - 'a'];



    return 0;
}