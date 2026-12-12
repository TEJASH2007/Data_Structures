#include <bits/stdc++.h>
using namespace std;
 
#define ll long long
#define ld long double
long long MOD = 998244353;
 
ll pmod;
 
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
 
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
 
 
ll GCD(ll a,ll b){
    while(b){
        a%=b;
        swap(a,b);
    }
    return a;
}
ll power(ll base , ll exp , ll mod = MOD){
    if(exp<0) return 0;
    if(base==0) return 0;
    ll ans = 1;
    while(exp){
        if(exp&1){
            ans = (ans * base)%mod;
        }
        exp>>=1;
        base = (base*base)%mod;
    }
    return ans;
}

double power2(double base , ll exp){
    if(exp<0) return 0;
    // if(base==0) return 0;
    double ans = 1;

    while(exp){
        if(exp&1){
            ans = (ans * base);
        }
        exp>>=1;
        base = (base*base);
    }
    return ans;
}
ll inv_pow(ll n,ll mod = MOD){
    return power(n,mod-2);
}
 
ll compute_coprime_count(ll n){
    ll ans = n;
    for(ll i=2 ; i*i<=n ; i+=1){
        if(n%i==0){
            while(n%i == 0) n/=i;
            ans = ans - ans/i;
        }
    }
    if(n>1){
        ll i = n;
        ans = ans - ans/i;
    }
    return ans;
}
// ll isPrime(ll n){
//     if(n<=0) return false;
//     for(ll i=2;i*i<=n;i++){
//         if(n%i == 0) return false;
//     }
//     return 1;
// }
 
// ####################################       Permutation       ############################
vector<ll> fact , ifact;
void compute_fact(ll n){
    // ll n = fact.size();
    n+=1;
    fact.assign(n , 0);
    ifact.assign(n , 0);
    ll val = 1;
    fact[0]=1;
    for(int i=1;i<n;i++){
        fact[i] = (fact[i-1]*i)%MOD;
    }
 
    ifact[n-1] = power(fact[n-1],MOD-2);
    for(int i=n-2;i>=0;i--){
        ifact[i] = ((i+1)*ifact[i+1])%MOD;
    }
}
 
ll nCr(ll n, ll r){
    if(n<r) return 0;
    ll val1 = fact[n];
    ll val2 = ifact[n-r];
    ll val3 = ifact[r];
    val1 = (val1*val3)%MOD;
    val1 = (val1*val2)%MOD;
    return val1;
}
ll nPr(ll n, ll r){
    if(n<r) return 0;
    ll val1 = fact[n];
    ll val2 = ifact[n-r];
    val1 = (val1*val2)%MOD;
    return val1;
}
 
// ####################################       Logic       ############################
 
 
vector<ll> spf; 
vector<ll> isPrime;
 
void computeSpf(ll n){
    spf.assign(n+1 , 1);
    isPrime.assign(n+1,1);
    isPrime[0] = 0;
    isPrime[1] = 0;
 
    for(ll i=2;i<=n;i++){
        if(isPrime[i]){
            spf[i] = i;
            for(ll j = i*i ;j<=n;j+=i){            
                if(isPrime[j]){ 
                    isPrime[j] = false;
                    spf[j] = i;
                }
            }
        }
    }
}
class node{
    public:
        int parent;
        int rank;
};
class create_set{
    public:
            int n;
            vector<ll> parent , rank , size ;

            create_set(int sz):n(sz+1){

                parent.assign(n , 0);
                size.assign(n,1);
                rank.assign(n,0);
                for(int i=1;i<n;i++){
                    parent[i] = i;
                }
            }
            
            ll find_ulp(ll u){
                if(parent[u] == u) return u;
                return parent[u] = find_ulp(parent[u]);
            }

            void unionByRank(int u , int v){
                int ulp_u = find_ulp(u);
                int ulp_v = find_ulp(v);

                if(ulp_u == ulp_v) return;
                if(rank[ulp_u] < rank[ulp_v]){
                    parent[ulp_u] = ulp_v;
                }else if(rank[ulp_v] < rank[ulp_u]){
                    parent[ulp_v] = ulp_u;
                }else{
                    parent[ulp_u] = ulp_v;
                    rank[ulp_v]++;
                }
            }
            void unionBySize(int u , int v){
                int ulp_u = find_ulp(u);
                int ulp_v = find_ulp(v);

                if(ulp_u == ulp_v) return ;
                if(size[ulp_u] < size[ulp_v]){
                    size[ulp_u]+=size[ulp_v];
                    parent[ulp_v] = ulp_u;
                }else{
                    size[ulp_v] += size[ulp_u];
                    parent[ulp_u] = ulp_v;
                }
            }

};

class HLD{
    public  : 
            ll n;
            vector<vector<ll>> &adj;
            vector<ll> mx_sz;
            vector<ll> parent;
            vector<ll> head;
            vector<ll> size;
            vector<ll> idx;   // giving the index of the element ex idx[ele] = ... 
                              //is in the prefix array 
            vector<ll> arr;
            vector<ll> pre;
            vector<ll> depth;
            vector<ll> mp;
    
            HLD(vector<vector<ll>> &arr ) : adj(arr){
                n = arr.size();
                mx_sz.assign(n , -1);
                parent.assign(n , 0);
                head.assign(n , 0);
                size.assign(n , 1);
                idx.assign(n , -1);
                pre.assign(n + 1, 0);
                depth.assign(n , 0);
                depth[0] = -1;
                mp.assign(n , -1);
                
                for(int i=0;i<n;i++) head[i] = i;
                compute_size(1 , -1 , 0);
                coloring(1 , -1);
                compute_idx();
            }
            
            void compute_size(ll node,ll p , ll dep){
                depth[node] = dep;
                // parent[node] = p;
                for(auto &child : adj[node]){
                    if(child == p) continue;
                    
                    compute_size(child , node , dep+1);
                    
                    if(mx_sz[node] == -1 || size[mx_sz[node]] < size[child]){
                        mx_sz[node] = child;
                    }
                    size[node] += size[child];
                }
                return;
            }
            void coloring(ll node , ll p){
                for(auto &child : adj[node]){
                    if(child == p) continue;
                    
                    if(child == mx_sz[node]){
                        head[child] = head[node];
                        parent[child] = parent[node];
                        coloring(child , node);
                    }else{
                        head[child] = child;
                        parent[child] = node;
                        coloring(child , node);
                    }
                }
            }
            void compute_idx(){
                ll index = 1;
                for(int i=1 ; i<n;i++){
                    ll node = i;
                    if(head[node] == node){
                        idx[node] = index;
                        mp[index] = node;
                        index++;
                        
                        while(mx_sz[node] != -1){
                            node = mx_sz[node];
                            idx[node] = index;
                            mp[index] = node;
                            index++;
                        }
                    } 
                }
            }
            ll LCA(ll u , ll v){
                while(head[u] != head[v]){
                    ll pu = parent[u];
                    ll pv = parent[v];
                    if(depth[pu] < depth[pv]){
                        v = parent[v];
                    }else{
                        u = parent[u];
                    }
                } 
                if(depth[u] < depth[v]) return u;
                return v;
            }
};

#define endl "\n"
ll mod1 = 1'000'000'007;
ll mod2 = 1'000'000'009;
ll mod3 = 1'000'000'021;

class segTree{
    public : 
          vector<ll> seg ,update;
          ll n;
          vector<ll> &arr;
          segTree(vector<ll> &nums) : arr(nums){
                n = nums.size();
                seg.assign(4*n + 1 , 0);
                update.assign(4*n + 1, 0);
                build(0 , 0 , n-1);
          }
          void build(ll idx , ll low , ll high){
                if(low == high){
                    seg[idx] = arr[low];
                    return;
                }
                ll mid = low + (high - low)/2;
                build(2*idx + 1 , low  , mid);
                build(2*idx + 2 , mid + 1, high);
          }
          void push(ll idx , ll low , ll high){
                seg[idx] += (high - low + 1)*update[idx];
                if(low != high){
                    update[2*idx + 1] += update[idx];
                    update[2*idx + 2] += update[idx];
                }
                update[idx] = 0;
          }
          void updateLR(ll idx , ll low , ll high,ll l ,ll r , ll val){
                if(r<low || high<l) return;

                if(l<=low && high <= r){
                    update[idx] += val;
                }
                push(idx , low , high);

                if(l<=low && high<=r) return;

                ll mid = low + (high - low)/2;
                updateLR(2*idx + 1 , low , mid , l , r , val);
                updateLR(2*idx + 2 , mid + 1, high , l ,r, val);
                
                seg[idx] = seg[2*idx + 1] + seg[2*idx + 2];
                return;
          }
          ll queryRange(ll idx , ll low , ll high , ll l ,ll r ){
                if(r<low || high<l) return 0 ;

                push(idx , low , high);

                if(l<=low && high<=r) return seg[idx];

                ll mid = low + (high - low)/2;
                ll lv = queryRange(2*idx + 1 , low , mid , l ,r);
                ll rv = queryRange(2*idx + 2 , mid + 1, high , l ,r);
                
                seg[idx] = seg[2*idx + 1] + seg[2*idx + 2];
                return lv + rv;
          }

          ll queryLR(ll l , ll r){
                return queryRange(0 , 0 , n-1 , l , r);
          }
          void updateLR(ll l,ll r , ll val){
                updateLR(0 , 0 , n-1 , l , r , val);
          }
        //   void update(ll tar_idx ,ll val){
        //         updateLR(0 , 0 ,n-1 , tar_idx , tar_idx , val);
        //   }
};
class flattern_tree{
    public : 
            vector<ll> in , out;
            vector<vector<ll>> &adj;
            vector<ll> tree;
            vector<ll> value;
            vector<ll> flat_tree;
            ll n ;
            flattern_tree(vector<vector<ll>> &adj , ll n , vector<ll> values) : adj(adj) , value(values)
            {
                this->n = n;
                in.assign(n , 0);
                out.assign(n, 0);
                flat_tree.assign(n , 0);
                tree.assign(n, 0);
                // ll source_node = 0;
                ll source = 0;
                ll timer = 0;
                dfs(source , -1, timer);  // source_node , parent , timer
                compute_tree();
            }
            void dfs(ll node ,ll parent, ll &timer){
                
                in[node] = timer;
                flat_tree[ timer ] = node;
                timer++;
                for(auto &child : adj[node]){
                    if(child == parent) continue;
                    dfs(child ,node , timer);
                }
                out[node] = timer;
            }
            void compute_tree(){
                // asssumed to the zero based indexing
                for(int i=0 ; i < n ; i++){
                    tree[in[i]] = value[i];
                }
                // for(int i=0;i<n;i++){
                //     cout<<tree[i]<<" ";
                // }
                // cout<<endl;
            }
            void system(){
                // "To access the subtree of the particular node than use the
                //         l = in[node] , r = out[node] , subtree in the  tree will be at 
                //         [ tree[l] , tree[r-1] ]";

            }
};

class RMQ {
public:
    
    int n, LOG;
    vector<ll> a, pref;
    vector<vector<pair<ll,int>>> mn, mx;  // {val , idx}

    RMQ(vector<ll>& arr) {
        a = arr;
        n = a.size();

        LOG = 1;
        while ((1 << LOG) <= n) LOG++;

        mn.assign(LOG, vector<pair<ll,int>>(n));
        mx.assign(LOG, vector<pair<ll,int>>(n));

        // Prefix sum
        pref.assign(n + 1, 0);
        for (int i = 0; i < n; i++)
            pref[i + 1] = pref[i] + a[i];

        // Level 0
        for (int i = 0; i < n; i++) {
            mn[0][i] = {a[i], i};
            mx[0][i] = {a[i], i};
        }

        // Sparse table
        for (int k = 1; k < LOG; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {

                mn[k][i] = min(mn[k - 1][i],
                               mn[k - 1][i + (1 << (k - 1))]);

                mx[k][i] = max(mx[k - 1][i],
                               mx[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // [l, r] inclusive
    pair<ll,int> getMin(int l, int r) {
        int k = 31 - __builtin_clz(r - l + 1);

        return min(
            mn[k][l],
            mn[k][r - (1 << k) + 1]
        );
    }

    // [l, r] inclusive
    pair<ll,int> getMax(int l, int r) {
        int k = 31 - __builtin_clz(r - l + 1);

        return max(
            mx[k][l],
            mx[k][r - (1 << k) + 1]
        );
    }

    // [l, r] inclusive
    ll getSum(int l, int r) {
        return pref[r + 1] - pref[l];
    }
};

#define MOD 998244353
void f(char c ,ll n){
    cout<<string(n , c)<<endl;
}

int count(vector<vector<int>> &adj){
    int n = adj.size();
    int comp = 0;
    vector<int> vis(n , 0);

    for(int i = 0; i< n; ++i){

        if(!vis[i]){

            ++comp;

            vis[i] = 1;

            queue<int> q;
            q.push(i);

            while(!q.empty()){

                int node = q.front();
                q.pop();

                for(auto &adjNode : adj[node]){
                    if(!vis[adjNode]){
                        vis[adjNode] = 1;
                        q.push(adjNode);
                    }
                }
                
            }
        }

    }
    return comp;
}

// bool isPrime(ll n){

//     for(ll i = 2; i*i <= n ; ++i){
//         if(n%i == 0) return false;
//     }
//     return true;

// }

void f2(vector<string> arr){
    int n  = arr.size();
    int m  = arr[0].size();

    int ans = -1;
    for(int i = 0; i < m;++i){
        bool ok = 1;
        for(int j = 0; j < n ; j++){
            if(arr[j][i] == 'o'){
                ok = 0;
                break;
            }
        }
        if(ok ){
            ans = i +1;
            break;
        }
    }

    
    if(ans != -1){
        cout<<"Drain "<<ans<<endl;
    }
}

void f1(vector<string> arr){
    int n  = arr.size();
    int m  = arr[0].size();

    string s(m,'x');

    int ans = -1;

    for(int i = 0; i< n; ++i){
        if(arr[i] == s){
            ans = i+1;
            break;
        }
    }
    if(ans != -1){
        cout<<"Faucet "<<ans<<endl;
    }
}
int f1(string &s)
{
    int n = s.size();
    set<char> st;
    int start = n;
    for(int i = 0; i < n; ++i){
        st.insert(s[i]);
        if(st.size() == 3) {
            start = i+1;
            break;
        }
    }

    return start;
 }
 int f2(string &s)
{
    int n = s.size();
    set<char> st;
    int start = n;

    for(int i = n-1; i >= 0; --i){
        st.insert(s[i]);
        if(st.size() == 3) {
            start = i;
            break;
        }
    }

    return start;
 }
void solve(){
    int n , m;
    cin>>n>>m;

    vector<set< pair<int,int> > > adj(n);

    vector<set<int>> dp(n);
    

    for(int i = 0; i < m ; ++i){
        int u , v , c;
        cin>>u>>v>>c;

        u--;
        v--;

        adj[u].insert({v , c});
        // dp[u].insert(c);
    }
    // cout<<adj[0].size()<<endl;

    queue<pair<int,int>> q;
    q.push({0 , -1});
    // dp[0].insert(-1);

    int time = 0;
    while(!q.empty()){
        // cout<<"Time : "<<time<<endl;

        ++time;
        int qSz = q.size();
        // cout<<qSz<<endl;
        
        for(int i = 0; i < qSz ; ++i){
            pair<int,int> p = q.front();
            q.pop();

            int node = p.first;
            int color = p.second;
            
            if(dp[node].count(color)) continue;
            dp[node].insert(color);
            
            vector<pair<int ,int>> vis;

            for(auto &[adjNode , c] : adj[node]){
                // cout<<adjNode<<" "<<c<<" "<<color<<endl;
                if(c != color){
                    if(adjNode == n-1){
                        // cout<<"Node : "<<adjNode<<" ";
                        cout<<time<<endl;
                        return;
                    }
                    q.push({adjNode ,c});
                    vis.push_back({adjNode , c});
                }
            }

            for(auto &[adjNode ,c ] : vis){
                adj[node].erase({adjNode , c});
            }
            
        }
    }

    cout<<-1<<endl;
}


int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    
    // pmod = compute_coprime_count(MOD-1);
    // compute_fact(1e6);
    // computeSpf(100);
    int t = 1;
    // cin>>t;
   
    while (t--) {
        solve();
    }
 
    return 0;
}


// compute_coprime_count(ll n);
// double power2(n , exp)
// ll power(n , exp , mod);
// ll inv_pow(n , mod);
// compute_fact(ll n);    // fact , ifact
//  nCr(n , r)
// nPr(n ,r);

// s.find_by_order(k)
// s.order_of_key(x)   //Returns the number of elements
//                         strictly smaller than the value x. It does not matter whether 
                            // x is present in the set or not.
// to use the above two functions 
// first comment out the line from 10 to 20

// vector spf
// computeSpf(ll n);
// create_set(ll sz);   line : 149

// HLD(vector<vector<ll>> &arr)
// segTree(vector<ll> nums);

