#include<bits/stdc++.h>
using namespace std;
typedef long long ll;


//Here only point queries possible
class segtree_value{
    ll size;
    ll* sums;

    public:
    segtree_value(ll n){
        size = 1;
        while(size < n)size<<=2;
        size =  max((ll)2,size);
        sums = new ll[2*size];
        memset(sums,0,16*size);
    }
    
    void set(ll l,ll r,ll amt){
        for (l += size-1, r += size; l < r; l >>= 1, r >>= 1) {
            if(l&1) sums[l++] += amt;
            if(r&1) sums[--r] += amt;
        }
    }
    
    ll get(ll i){
        ll acc = 0;
        for(i += size-1;i > 0;i>>=1){
            acc += sums[i];
        }
        return acc;
    }
    
};
