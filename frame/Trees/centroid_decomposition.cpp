#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

//This is my centroid decomposition class
//It works in nlogn time 
//I created a class as it required separate size finding and centroid finding functions :
//And they should take into accound splitting of trees(done via centroid_confirm arry -- once a centroid is found for a tree , none of the children subtrees should come back there)
//Usage:
//  centroid temp(size of tree);
//  temp.decompose(edges--vector<vector<ll>> format with 1-indexing,parent array that will be filled)
//parent array is filled which will represent centroid decomposed tree
//The PARENT of the top level centroid will be set to 0 ZERO

class centroid{
    ll* centroid_confirm; //then we dont have to remove edge from the tree
    ll* size; 
    ll n;
    public:
    centroid(ll n){
        this->n = n;
        size = new ll[n+1];
        centroid_confirm = new ll[n+1];
        for(int i = 0;i<=n;i++){
            centroid_confirm[i] = 0;
        }
    }

    void decompose(vector<vector<ll>>& edges,ll parent[]){
        decompose(n,1,0,parent,edges);
    }

    void decompose(ll n,ll node,ll par,ll parent[],vector<vector<ll>>& edges){
        find_size(node,par,edges);
        //first find the centroid of this tree -- need to precalculate size for this tree than is O(size of this tree keke)
        ll centroid = send_centroid(n,node,par,edges); //node is literal lite 
        parent[centroid] = par;
        centroid_confirm[centroid] = 1;
        find_size(centroid,par,edges);
        //Also need to recalc sizes for children of this centroid to pass as size of those subtrees
        //then we mark the parent of this as the past centroid ;))
        //also mark that the centroid_confirm of this node ;))
    
        //then call decompose on all the subtrees inside this subtree
        for(auto x : edges[centroid]){
            if(centroid_confirm[x] == 0){
                decompose(size[x],x,centroid,parent,edges); //we pass size array as would be waste to allocate new size array in function lmaoooo :)))
            }
        }
    }

    void find_size(ll node,ll par,vector<vector<ll>>& edges){
        size[node] = 1;
        for(auto x : edges[node]){
            if(x != par && centroid_confirm[x] == 0){
                find_size(x,node,edges);
                size[node] = size[node] + size[x];
            }
        }
    }

    ll send_centroid(ll n,ll node,ll par,vector<vector<ll>>& edges){
        for(auto x : edges[node]){
            if(x != par && centroid_confirm[x] == 0){
                if(size[x] > n/2)
                    return send_centroid(n,x,node,edges);
            }
        }
        return node;
    }
};


 

 
