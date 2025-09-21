#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

class lca{
    public:
    ll ancestor[100001][20]={0};
    ll* depth;
    ll root;

    lca(ll n,ll root,vector<vector<ll>>& edges){
        this->root = root;
        depth = new ll[n+1];
        depthassign(root,0,edges);
        makeanc(root,0,edges);
    }

    void makeanc(ll vertex,ll parent,vector<vector<ll>>& edges){
        if(parent!=-1){
            ancestor[vertex][0] = parent;
            for(int i=1;i<20;i++){
                ancestor[vertex][i] = ancestor[ancestor[vertex][i-1]][i-1];
            }
        }
    
        for(auto x : edges[vertex]){
            if(x!=parent)
            makeanc(x,vertex,edges);
        }
    }

    ll givelca(ll a,ll b){
        return givelca(a,b,depth);
    }

    ll givelca(ll a,ll b,ll depth[]){
        if(depth[a]<depth[b]){
            ll temp = a;
            a = b;
            b = temp;
        }
        for(int i=19;i>=0;i--){
            if(depth[a]-(1<<i)>=depth[b]){
                a = ancestor[a][i];
            }
        }
        if(a==b)return a;
        for(int i=19;i>=0;i--){
            if(ancestor[a][i]!=ancestor[b][i]){
                a = ancestor[a][i];
                b = ancestor[b][i];
            }
        }
        return ancestor[a][0];
    }

    void depthassign(ll node,ll parent,vector<vector<ll>>& edges){//assigns depth to all nodes equal to node and below it 
        depth[node]=depth[parent]+1;
    
        for(auto x : edges[node])
        if(x!=parent)
            depthassign(x,node,edges);
    }
};