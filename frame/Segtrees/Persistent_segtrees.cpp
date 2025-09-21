class Node{
    public:
    ll value;
    Node* left;
    Node* right;
    Node(int val = 0){
        value = val;
        left = right = nullptr;
    }
};

Node* builder(int curl, int curr){
    if(curl == curr){
        return new Node();
    }
    else {
        Node* temp = new Node();
        temp -> left = builder(curl, (curl + curr)/ 2);
        temp -> right = builder((curl + curr)/2 + 1, curr);
        temp -> value = (temp -> left -> value) + (temp -> right -> value);
        return temp;
    }
}

// Node* builder(int curl, int curr, vector<ll>& a){
//     if(curl == curr){
//         if(a.size() < curl)
//         return new Node(0);
//         else
//         return new Node(a[curl - 1]);
//     }
//     else {
//         Node* temp = new Node();
//         temp -> left = builder(curl, (curl + curr)/ 2, a);
//         temp -> right = builder((curl + curr)/2 + 1, curr, a);
//         temp -> value = (temp -> left -> value) + (temp -> right -> value);
//         return temp;
//     }
// }

ll sum(Node* cur, int curl, int curr, int l, int r){
    if(l <= curl && curr <= r){
        return cur -> value;
    }else if(!(l > curr || r < curl)){
        int m = (curl + curr) / 2;
        return sum(cur -> left, curl, m, l , r) 
            + sum(cur -> right, m + 1, curr, l , r);
    }
    return 0;
}

// Updates segtree with element i (1-indexed) to x and return new segtree !
Node* update(Node* cur, int curl, int curr, int i, int x){
    if(curl == curr && curl == i){
        return new Node(x);
    }else if(curl <= i && i <= curr){
        Node* temp = new Node();
        int m = (curl + curr) / 2;
        temp -> left = update(cur -> left, curl, m , i, x);
        temp -> right = update(cur -> right, m + 1, curr , i, x);
        temp -> value = (temp -> left -> value) + (temp -> right -> value);
        return temp;
    }else {
        return cur;
    }
}

//Below function finds the first element in the range [l, r] which makes the sum from l to index == k
// Note: All elements of segment tree must be 0 or 1 only. (For any values this will require changes)
// Note: When the value of k is too high the function returns "r + 1"
int findfirstk(Node* cur, int l, int r, int curl, int curr, int& k){
    if(curl == curr && l <= curl && curr <= r){
        k = k - cur -> value;
        if(k == 0) return curl;
        else return curl+1;
    }
    int m = (curl + curr) / 2;
    if(l <= curl && curr <= r){
       if(cur -> value < k){
           k = k - cur -> value;
           return curr+1;
        }else{
            int x = findfirstk(cur -> left, l, r, curl, m, k);
            if(k == 0)return x;
            else return findfirstk(cur -> right, l, r, m + 1, curr, k);
       }
   }
   if(!(curl > r || l > curr)){
       int x1 = findfirstk(cur -> left, l, r, curl, m, k);
       if(k == 0)return x1;
       
       //x2 being -1 means that no intersection in right side
       int x2 = findfirstk(cur -> right, l, r, m + 1, curr, k);
       if(x2 == -1)return x1;
       else return x2;
   }
   
   return -1;
}