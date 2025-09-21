typedef long long ll;
 
#define NOT_LAZY -1
// range update, range query
// support for {update, query} =
// {assign, get}, {max, get}, {min, get}, {sum, get}, {xor, get}, {and, get}, {or, get}, {mul, get}
// {assign, sum}, {add, sum}, {mul, sum}
// {assign, max}, {add, max}, {mul, max}
// {assign, min}, {add, min}, {mul, min}
// {or, and}, {and, and}, {assign, and}
// {or, or}, {and, or}, {assign, or}
struct SegTree{
    int sz;
    vector<ll> vals, lazyval;
    string op_update, op_query;
 
    ll default_val(){
        if (op_query == "max") return (ll)(-1e18);
        else if (op_query == "min") return (ll)1e18;
        else if (op_query == "mul") return (ll)1;
        else return (ll)0;
    }
 
    ll operate(ll a, ll b, string op){
        if (op == "max") return max(a, b);
        else if (op == "min") return min(a, b);
        else if (op == "sum") return a + b;
        else if (op == "xor") return a ^ b;
        else if (op == "and") return a & b;
        else if (op == "or") return a | b;
        else if (op == "mul") return a * b;
        else if (op == "assign") return b;
        else return a + b;
    }
 
    void update(int x, ll v, int lx, int rx){
        if (rx - lx == 1){
            vals[x] = operate(vals[x], v, op_update);
            return;
        }
        if (lazyval[x] != NOT_LAZY) lazyval[x] = operate(lazyval[x], v, op_update);
        else lazyval[x] = v;
 
        if (op_query == "get"){
            vals[x] = operate(vals[x], v, op_update);
            return;
        }
        if (op_query == "sum"){
            if (op_update == "assign") vals[x] = v * (rx - lx);
            else if (op_update == "add") vals[x] += v * (rx - lx);
            else if (op_update == "mul") vals[x] *= v;
        }
        else if (op_query == "max" || op_query == "min"){
            if (op_update == "assign") vals[x] = v;
            else if (op_update == "add") vals[x] += v;
            else if (op_update == "mul") vals[x] *= v;
        }
        else if (op_query == "and" || op_query == "or"){
            if (op_update == "or") vals[x] |= v;
            else if (op_update == "and") vals[x] &= v;
            else if (op_update == "assign") vals[x] = v;
        }
    }
 
    void init(int n, string opp_update, string opp_query){
        sz = 1;
        op_update = opp_update;
        op_query = opp_query;
        while(sz < n) sz *= 2;
        vals.assign(2*sz, default_val());
        lazyval.assign(2*sz, NOT_LAZY);
    }
 
    void range_update(int l, int r, ll v, int x, int lx, int rx){
        if (lx >= r || rx <= l) return;
        if (lx >= l && rx <= r){
            update(x, v, lx, rx);
            return;
        }
        int m = (lx + rx) / 2;
        if (lazyval[x] != NOT_LAZY){
            update(2*x+1, lazyval[x], lx, m);
            update(2*x+2, lazyval[x], m, rx);
            lazyval[x] = NOT_LAZY;
        }
        range_update(l, r, v, 2*x+1, lx, m);
        range_update(l, r, v, 2*x+2, m, rx);
        vals[x] = operate(vals[2*x+1], vals[2*x+2], op_query);
    }
    void range_update(int l, int r, ll v){
        range_update(l, r, v, 0, 0, sz);
    }
 
    ll range_query(int l, int r, int x, int lx, int rx){
        if (lx >= r || rx <= l) {
            if (op_query == "and") return (ll)((1LL << 60) - 1);
            return default_val();
        }
        if (lx >= l && rx <= r) return vals[x];
        int m = (lx + rx) / 2;
        if (lazyval[x] != NOT_LAZY){
            update(2*x+1, lazyval[x], lx, m);
            update(2*x+2, lazyval[x], m, rx);
            lazyval[x] = NOT_LAZY;
        }
        return operate(range_query(l, r, 2*x+1, lx, m), range_query(l, r, 2*x+2, m, rx), op_query);
    }
    ll range_query(int l, int r){
        return range_query(l, r, 0, 0, sz);
    }
};