// Problema: https://codeforces.com/contest/948/problem/D
// Estado: AC
// Tags: sliding window, two pointers, hashing
#include<bits/stdc++.h>

using namespace std;

void solve(){

    int n,m,k;cin>>n>>m>>k;

    vector<int> a(n);
    unordered_map<int,int> b_count;
    vector<int> b(m);

    for(int &x:a)cin>>x;
    
    for(int &x:b){
        cin>>x;
        b_count[x]++;

    }

    unordered_map<int,int> c_count;

    int count = 0;
    int sol = 0;
    
    // hacemos la primera ventana de tam m
    for(int i =0 ; i < m ; i++){

        int x = a[i];

        c_count[x]++;

        if(b_count[x] > 0 && c_count[x] <= b_count[x]){
            count++;
        } else {
            // ya nos pasamos de elementos x en el arreglo c
        }

    }

    if(count >= k) sol++;

    // cout<<"La ventana termina con count - sol "<<count<<' '<<sol<<'\n';
    
    // cout<<"Probando con los primeros m elementos: "<<sol<<'\n';

    for(int i = m ; i < n ; i++){

        if( i - 1 < 0) break;

        int x = a[i];
        int y = a[i-m];
        
        // se nos va 
        c_count[y]--;


        if(b_count[y] > 0){

            if(c_count[y] < b_count[y] && c_count[y] > -1) count--;
            // si no, estamos llenos con y en el conjunto c

        }

        c_count[x]++;

        // ahora, como sabemos si x contribuye a sol?
        // primero, verificamos que x exista en b;
        if(b_count[x] > 0){

            // tenemos al menos b_count[x] elementos de x en c ?
            if(c_count[x] <= b_count[x]) count++; // si!
            else {
                // se supone que estamos llenos
            }

        }


        // cout<<"count - i "<<count<<' '<<i<<'\n';

        if(count >= k ){
            sol++;
        }

    }

    cout<<sol;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int t; cin>>t;


    while(t--){solve(); cout<<'\n';}



    return 0;
}