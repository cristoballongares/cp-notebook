// Problema: 
// Estado: AC
// Tags: math, calculus
#include<bits/stdc++.h>

using namespace std;

using ll = long long;
using ld = long double; 

int main(){
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    ld a,b ; cin>>a>>b; 

    ld interno = (a) / (2.0*b); 

    ld r = cbrt((interno));
    ld x = r*r - 1.0L;

    if(x<=0.0L){
        cout<<fixed<<setprecision(10)<< ( (a*1.0L / sqrt(1 * 1L)));
    } else {

        ld x1 = ceil(x);
        ld x2 = floor(x);

        ld sol = min((b*x1*1.0L + (a*1.0L / sqrt( x1 + 1 * 1L))),(b*x2*1.0L + (a*1.0L / sqrt( x2 + 1 * 1L))));
        
        cout<<fixed<<setprecision(10)<<sol;
        
    }

    // cout<<x<<'\n';

    ld sol = b*x + (a / sqrt(x+1));

}