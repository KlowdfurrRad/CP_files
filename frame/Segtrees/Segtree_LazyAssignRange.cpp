template <typename T> 
class segtree{
    ll size;
    vector<T> sums;
    vector<T> lazy;
    //comb is a query function. Not related to updating.
    T (*comb)(T,T); 
    T defa;
    public:
    segtree(ll n,T (*func)(T,T),T defa){
        this->defa = defa;
        comb = func;
        size = 1;
        while(size < n)size*=2;
        sums.assign(2*size,defa);
        lazy.assign(2*size,defa);
    }
    //Calling functions
    void set(ll i,T amt){
        set(i,amt,1,1,size);
    }
    void set(ll l,ll r,T amt){
        set(l,r,amt,1,1,size);
    }
    T query(ll l,ll r){
        return query(1,l,r,1,size);
    }
    //Helper functions
    void set(ll i,T amt,ll cur,ll cur_l,ll cur_r){
        if(cur_l==cur_r){
            sums[cur] = amt;
            return;
        }
        if(i<=(cur_l+cur_r)/2)set(i,amt,2*cur,cur_l,(cur_l+cur_r)/2);
        else set(i,amt,2*cur+1,(cur_l+cur_r)/2+1,cur_r);
        
        sums[cur] = comb(sums[2*cur],sums[2*cur+1]);
    }
    
    void set(ll l,ll r,T amt,ll cur,ll cur_l,ll cur_r){
        //Full match
        if(l<=cur_l && cur_r <= r){
            update(amt,cur,cur_l,cur_r);
            return;
        }
        //Partial Match, note Full matches do not make it here
        if(!(r<cur_l || l>cur_r)){
            ll m = (cur_l+cur_r)/2;
            if(lazy[cur] != INT_MAX){
                update(lazy[cur],2*cur,cur_l,m);
                update(lazy[cur],2*cur+1,m+1,cur_r);
                lazy[cur] = INT_MAX;
            }
            set(l,r,amt,2*cur,cur_l,m);
            set(l,r,amt,2*cur+1,m+1,cur_r);
            sums[cur] = comb(sums[2*cur],sums[2*cur+1]);

        }
        //No matches AND Partial matches reach here . 
        //Note that last layer nodes cannot have partial match
    }
    //VVIMP UPDATE FUNCTION
    void update(T amt,ll cur,ll cur_l,ll cur_r){
        sums[cur] = amt*(cur_r-cur_l+1);
        if(cur_l != cur_r)
            lazy[cur] = amt;
    }
    
    T query(ll cur,ll l,ll r,ll cur_l,ll cur_r){
        if(cur_l >= l && cur_r <= r){return sums[cur];}
        T temp = defa;
        if(!(l > cur_r || r < cur_l)){
            if(lazy[cur] != INT_MAX){
                update(lazy[cur],2*cur,cur_l,(cur_l+cur_r)/2);
                update(lazy[cur],2*cur+1,(cur_l+cur_r)/2+1,cur_r);
                lazy[cur] = INT_MAX;
            }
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
        
        if(!(l>cur_r || r<cur_l)){
            auto x = search(2*cur,l,r,k,cur_l,(cur_l+cur_r)/2);
            if(k==0)return x;
            else return search(2*cur+1,l,r,k,(cur_l+cur_r)/2+1,cur_r);
        }
    }
    
    void print(){
        int level = 2;
        cout<<"Sums:"<<endl;
        for(int i = 1;i<2*size;i++){
            if(i==level){
                cout<<endl;
                level = level*2;
            }
            cout<<sums[i]<<" ";
        }
        level = 2;
        cout<<endl<<"Lazy:"<<endl;
        for(int i = 1;i<2*size;i++){
            if(i==level){
                cout<<endl;
                level = level*2;
            }
            cout<<lazy[i]<<" ";
        }
    }
    
};