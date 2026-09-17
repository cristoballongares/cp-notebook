// https://codeforces.com/topic/141399/en4#:~:text=The%20Sieve%20of%20Eratosthenes%20is,its%20own%20smallest%20prime%20factor.

#include<bits/stdc++.h>

using namespace std; 

const int MAX_VAL = 1e5 + 5; int spf[MAX_VAL];

void sieve(){

    int i;
    for(i = 1; i <= 100000 ; ++i) spf[i] = i;


    for( i = 2; i * i <= 100000; ++i){

        if(spf[i] == i){

            for(int j = i * i ; j <= 100000; j+=i){

                if(spf[j] == j) spf[j] = i;

            }

        }

    }

}

int main(){

    ios::sync_with_stdio(false); cin.tie(nullptr);
    sieve();

    int x; cin>>x;
    
    while(x!=1){

        cout<<spf[x]<<' ';
        x = x / spf[x];

    }

    return 0;

}