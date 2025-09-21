#include <bits/stdc++.h>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("ssse3,sse4,popcnt,lzcnt,abm,bmi,bmi2,mmx,avx2,fma")
typedef long long ll;
#define fr(n) for (int i = 0; i < n; i++)
#define rep(i, n) for (int i = 0; i < n; i++)
#define repi(i, l, r) for (int i = l; i < r; i++)
#define trav(v) for (auto x : v)
#define sa(a, n) sort(a, a + n)
#define sv(v) sort(v.begin(), v.end())
#define cy cout << "YES\n"
#define cn cout << "NO\n"
#define take_n                  \
    int n;                      \
    cin >> n;                   \
    int a[n];                   \
    for (int i = 0; i < n; i++) \
        cin >> a[i];
ll mod1 = 1e9 + 7;
ll mod = 998244353;
#define pll pair<ll, ll>
#define vll vector<ll>
#define vpll vector<pair<ll, ll>>
using namespace __gnu_pbds;
#define ordered_set tree<ll, null_type,less<ll>, rb_tree_tag,tree_order_statistics_node_update>
//order_of_key(k) -> number of elements strictly less than k
//find_by_order(k) -> kth position

ll floor_log(ll x)
{
    return 63 - __builtin_clzll(x);
}

/*int prn=1000;
int prime[1000+1];

void sieve(){
    fr(prn+1)prime[i]=1;
    prime[0]=0;prime[1]=0;
    for(int i=2;i*i<=prn;i++){
        if(prime[i]==1){
            for(int j=i*i;j<=prn;j+=i)prime[j]=0;
        }
    }
    //fr(prn+1)if(prime[i]==1)cout<<i<<"\n";
}*/

// mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// int getRand(int r)
// {
//    uniform_int_distribution<int> uid(0,r-1);
//    return uid(rng)+1;
// }
// use as getRand(x) , to get rand number till x

// ll ceil(ll a,ll b){return (a+b-1)/b;}

// ll binexp(ll x , ll n){
//         if(n == 0)return 1; if(n == 1)return x%mod;
//         ll y = binexp(x,n/2);
//         if(n%2 == 0)return (y*y)%mod;
//         else return (((y*y)%mod)*x)%mod;
// }

// ll modinv(ll x){
//     return binexp(x,mod-2);
// }

// ll nCr(ll n,ll r){
//     if(r < 0)return 0;
//     if(r > n)return 0;
//     if(r == 0 | n == r)return 1;
//     ll tot = 1;
//     for(ll i = n;i>=n-r+1;i--){
//         tot = (tot*i)%mod;
//     }

//     for(ll i = 2;i<=r;i++){
//         tot = (tot*modinv(i))%mod;
//     }
//     return tot;
// }



// Djikstra START
void djikstra(ll node, ll n, vector<pair<ll, ll>> edges[], ll dist[])
{
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;

    bool finalised[n + 1] = {false};
    for (int i = 0; i < n; i++)
        dist[i + 1] = ((ll)INT_MAX) * 1000;

    pq.push({0, node});

    while (!pq.empty())
    {
        auto temp = pq.top();
        pq.pop();
        ll node = temp.second;
        ll cur_dist = temp.first;

        if (finalised[node] == false)
        {
            finalised[node] = true;
            dist[node] = cur_dist;

            for (auto x : edges[node])
            {
                if (cur_dist + x.second < dist[x.first])
                {
                    // update and add to priority queue as well
                    dist[x.first] = cur_dist + x.second;
                    pq.push({dist[x.first], x.first});
                }
            }
        }
    }
}
// Djikstra END


void solve(){
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    // freopen("inp.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);
    int n = 1;
    cin >> n;
    // sieve();
    fr(n) solve();
    return 0;
}
