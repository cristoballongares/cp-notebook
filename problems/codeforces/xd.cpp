// Problema: 
// Estado: AC
// Tags: graphs, dfs, grid, connected components
#include<bits/stdc++.h>

using namespace std;


vector<int> dx = {0,1,1,1,0,-1,-1,-1};
vector<int> dy = {1,1,0,-1,-1,0,1,-1};

vector<vector<bool>> vis(1001,vector<bool>(1001,false));

bool check(int w, int h, int x, int y) {
    return (x < h && x >= 0 && y < w && y >= 0);
}


void dfs(int x, int y, int w, int h, vector<string> &v){

    stack<pair<int,int>> s;
    s.push({x,y});

    while(!s.empty()){

        auto a = s.top(); s.pop();

        int i = a.first, j = a.second;
        // cout<<"\t Haciendo BFS con: "<<i<<' '<<j<<'\n';
        vis[i][j] = true;
        
        for(int k = 0; k < dx.size() ; k++){

            int X = i + dx[k], Y = j + dy[k];

            if(check(w,h,X,Y)){
                
                if( v[X][Y] == '#' && !vis[X][Y] )s.push({X,Y});
                
            }

        }


    }

}


void solve(){

    int h,w; cin>>h>>w; 

    vector<string> v;

    for(int i = 0; i <  h ; i++){
        string s; cin>>s;
        v.push_back(s);
    }

    int sol = 0;


    for(int i = 0 ; i < h ; i++){
        
        for(int j =0 ; j < w ; j++){

            char u = v[i][j];

            if( u == '#' && !vis[i][j]) {
                // cout<<"DFS EN: "<<i<<' '<<j<<'\n';
                dfs(i,j,w,h,v);
                sol++;
            }

        }

    }


    cout<<sol;


}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    t = 1;
    // cin>>t;
    
    while(t--){solve();}

    return 0;

}