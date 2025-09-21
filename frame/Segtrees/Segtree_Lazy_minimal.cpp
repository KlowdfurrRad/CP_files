class segtree{
    public:
    int size;
    ll* a;
    ll* lazy;
    segtree(int s){
        size = 1;
        while(size < s){
            size = 2*size;
        }
        a = new ll[2*size];
        lazy = new ll[2*size];
        for(int i = 1;i<2*size;i++){
            a[i] = 0;
            lazy[i] = 0;
        }
    }
    void set(int l,int r,ll amt){ //1 - indexed
        set(1,1,size,l,r,amt);
    }
    void set(int curnode,int curl,int curr,int l,int r,ll amt){
        if(l <= curl && curr <= r){
            a[curnode] = a[curnode] + amt;
            if(curl != curr)lazy[curnode] = lazy[curnode] + amt;
            return;
        }
        if(!(l > curr || r < curl)){
            int mid = (curl+curr)/2;
            if(lazy[curnode] != 0){
                lazy[2*curnode] = lazy[2*curnode] + lazy[curnode];
                lazy[2*curnode+1] = lazy[2*curnode+1] + lazy[curnode];
                a[2*curnode] = a[2*curnode] + lazy[curnode];
                a[2*curnode+1] = a[2*curnode+1] + lazy[curnode];
                lazy[curnode] = 0;
            }
            set(2*curnode,curl,mid,l,r,amt);
            set(2*curnode+1,mid+1,curr,l,r,amt);
            a[curnode] = min(a[2*curnode],a[2*curnode+1]);
        }
    }
    ll get(int l,int r){
        return get(1,1,size,l,r);
    }
    ll get(int curnode,int curl,int curr,int l,int r){
        if(l <= curl && curr <= r){
            return a[curnode];
        }
        if(!(l > curr || r < curl)){
            int mid = (curl + curr)/2;
            if(lazy[curnode] != 0){
                lazy[2*curnode] = lazy[2*curnode] + lazy[curnode];
                lazy[2*curnode+1] = lazy[2*curnode+1] + lazy[curnode];
                a[2*curnode] = a[2*curnode] + lazy[curnode];
                a[2*curnode+1] = a[2*curnode+1] + lazy[curnode];
                lazy[curnode] = 0;
            }
            ll ret = min(get(2*curnode,curl,mid,l,r),get(2*curnode+1,mid+1,curr,l,r));
            a[curnode] = min(a[2*curnode],a[2*curnode+1]);
            return ret;
        }
        
        return LLONG_MAX/100LL;
    }
};