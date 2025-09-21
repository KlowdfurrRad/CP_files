#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("ssse3,sse4,popcnt,lzcnt,abm,bmi,bmi2,mmx,avx2,fma")
typedef long long ll;
#define fr(n) for(int i=0;i<n;i++)
#define take_n int n;cin>>n;int a[n];for(int i=0;i<n;i++)cin>>a[i];
ll mod1=1e9+7;
ll mod = 998244353;

// int prn=10000000;
// int prime[10000000+1];

// void sieve(){
//     fr(prn+1)prime[i]=1;
//     prime[0]=0;prime[1]=0;
//     for(int i=2;i*i<=prn;i++){
//         if(prime[i]==1){
//             for(int j=i*i;j<=prn;j+=i)prime[j]=0;
//         }
//     }
//     //fr(prn+1)if(prime[i]==1)cout<<i<<"\n";
// }

/*
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
 
int getRand(int r)
{
   uniform_int_distribution<int> uid(0,r-1);
   return uid(rng)+1;
}*/
//use as getRand(x) , to get rand number till x

//ll ceil(ll a,ll b){return (a+b-1)/b;}

// ll dig(ll x){
//     ll tot=0;
//     while(x>0){
//         tot++;
//         x = x/2;
//     }
//     return tot;
// }

// ll power2(ll x){
//     ll tot=1;
//     while(x>0){x--;tot=tot*2;}
//     return tot;
// }

// bool ispowerof2(ll x){
//     while(x>1){
//         if(x%2==1)return false;
//         else x = x/2;
//     }
//     return true;
// }

// ll whichpower(ll x){
//     if(x==1)return 0;
//     ll tot=0;
//     while(x>1){
//         x=x/2;
//         tot++;
//     }
//     return tot;
// }


// int depth[200000];
// vector<int> edges[200000];
// int children[200000]={0};

// int childassign(int node,int parent){
//     //here we should do postorder
//     for(auto x : edges[node-1]){
//         if(x!=parent)
//             children[node-1] = children[node-1] + childassign(x,node);
//     }
//     //returns 1 + its own chilren
//     return children[node-1] + 1;
// }

void depthassign(ll node,ll parent,ll depth[],set<ll>edges[]){//assigns depth to all nodes equal to node and below it 
    depth[node]=depth[parent]+1;
    
    for(auto x : edges[node])
    if(x!=parent)
        depthassign(x,node,depth,edges);
}

ll ancestor[100001][20]={0};

void makeanc(ll vertex,ll parent,set<ll> edges[]){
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

void solve(){
    ll n;
    cin>>n;
	
	ll a,b,c;
	cin>>a>>b>>c;
	
    set<ll> edges[n+1];
    //created map for this as I wanted to separate weights from edges 
    fr(n-1){
        ll a,b;cin>>a>>b;
        edges[a].insert(b);
        edges[b].insert(a);
    }
    //I will assume the root as 1 for dfs n all , doesnt rlly matter which node is taken as root
    
    //NOW I HAVE to find lca by binary lifting and i have never done this before , interesting
    for(int i=1;i<=n;i++){for(int j=1;j<20;j++)ancestor[i][j]=0;}
    makeanc(1,-1,edges);
    //the makeanc works perfectly , if ancestor is not part of tree its 0 btw
    ll depth[n+1];depth[1]=0;depth[0]=-1;
    depthassign(1,0,depth,edges);
    //Depthassign works 
    
    //giveLCA function works perfectly
    
    ll ab = givelca(a,b,depth); 
	ll bc = givelca(b,c,depth);
	ll ca = givelca(a,c,depth);
	ll dist1,dist2,dist3;

	if(ab == bc && bc == ca){
		//in this case the common lca is the separator
		//cout<<dist1<<dist2<<dist3<<endl;
		dist1 = -depth[ab] + depth[a];
		dist2 = -depth[bc] + depth[b];
		dist3 = -depth[ca] + depth[c];
	}
	else if(ab == bc){
		//B is the loner sed
		dist1 = depth[a] - depth[ca];
        dist3 = depth[c] - depth[ca];
        dist2 = depth[ca] - depth[ab] + depth[b] - depth[ab];
	}
    else if(ab == ca){
        dist2 = depth[b] - depth[bc];
        dist3 = depth[c] - depth[bc];
        dist1 = depth[bc] - depth[ab] + depth[a] - depth[ab];
    }
    else if(bc == ca){
        dist1 = depth[a] - depth[ab];
        dist2 = depth[b] - depth[ab];
        dist3 = depth[ab] - depth[bc] + depth[c] - depth[bc];
    }

    if(dist1 < dist2 && dist1 <= dist3){
			cout<<"A\n";
		}
		else if(dist2 < dist3 && dist2 < dist1){
			cout<<"B\n";
		}
		else if(dist3 < dist1 && dist3 < dist2){
			cout<<"C\n";
		}
		else cout<<"DRAW\n";
	
}



int main(){
   ios_base::sync_with_stdio(false); cin.tie(0);
    int n=1;
    cin>>n;
    //sieve();
    fr(n){solve();}
   return 0;
}