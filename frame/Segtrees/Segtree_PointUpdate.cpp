template <typename T> 
class segtree{
    ll size;
    vector<T> sums;
    T (*comb)(T,T);
    T defa;
    public:
    segtree(ll n,T (*func)(T,T),T defa){
        this->defa = defa;
        comb = func;
        size = 1;
        while(size < n)size*=2;
        sums.assign(2*size,defa);
    }
    void set(ll i,T amt){
        set(i,amt,1,1,size);
    }
    void add(ll i,T amt){
        set(i,sums[size+i-1]+amt,1,1,size);
    }
    void set(ll i,T amt,ll cur,ll cur_l,ll cur_r){
        if(cur_l==cur_r){
            sums[cur] = amt;
            return;
        }
        if(i<=(cur_l+cur_r)/2)set(i,amt,2*cur,cur_l,(cur_l+cur_r)/2);
        else set(i,amt,2*cur+1,(cur_l+cur_r)/2+1,cur_r);
        
        sums[cur] = comb(sums[2*cur],sums[2*cur+1]);
    }
    void add(ll l,ll r,T amt,ll cur,ll cur_l,ll cur_r){
        //doesnt work rn
    }
    T get(ll i){
        return sums[size+i-1];
    }
    
    //PREFIX sum implementation of add(l,r) , get(i)
    void _add(ll l,ll r,T amt){
        add(l,amt);
        if(r < size) add(r+1,-amt);
    }
    T _get(ll i){
        return sum(1,i);
    }
    //
    
    T query(ll l,ll r){
        return sum(1,l,r,1,size);
    }
    T query(ll cur,ll l,ll r,ll cur_l,ll cur_r){
        if(cur_l >= l && cur_r <= r)return sums[cur];
        T temp = defa;
        if(!(l > cur_r || r < cur_l)){
            temp = query(2*cur,l,r,cur_l,(cur_l+cur_r)/2);
            temp = comb(temp,query(2*cur+1,l,r,(cur_l+cur_r)/2+1,cur_r));
        }
        //cout<<temp<<" "<<cur<<"\n";
        return temp;
    }
    
    ll search(ll k){
        return search(1,1,size,k,1,size);
    }
    
    ll search(ll cur,ll l,ll r,ll& k,ll cur_l,ll cur_r){
        //cout<<cur<<endl;
        if(cur_l==cur_r){
            if(sums[cur]==k){k=0;return cur_l;}
            else {k -= sums[cur];return -1;}
        }
        if(cur_l >= l && cur_r <= r){
            if(sums[cur]<k){k-=sums[cur];return -1;}
            else{
                ll x = search(2*cur,l,r,k,cur_l,(cur_l+cur_r)/2);
                if(k==0)return x;
                else return search(2*cur+1,l,r,k,(cur_l+cur_r)/2+1,cur_r);
            }
        }
        
        if(!(l>cur_r || r < cur_l)){
            auto x = search(2*cur,l,r,k,cur_l,(cur_l+cur_r)/2);
            if(k==0)return x;
            else return search(2*cur+1,l,r,k,(cur_l+cur_r)/2+1,cur_r);
        }
        
    }
    
    void print(){for(auto x : sums)cout<<x<<" ";}
    
};