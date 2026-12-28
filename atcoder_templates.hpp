#pragma once
#include <bits/stdc++.h>
using namespace std;

// C++17 / 0-index / 原則として区間 [l,r)（右端を含まない）
// AtCoderでは必要な部分を提出コードへコピーして使う。
// 生成AIを用いて作成されたため、本番利用前に公開・参照URL明記が必要。
using ll = long long;
using ld = long double;
using P = pair<ll,ll>;
#define rep(i,a,b) for(ll i=(a);i<(b);++i)
#define rrep(i,a,b) for(ll i=(a);i>=(b);--i)
#define fore(i,a) for(auto &i:(a))
constexpr ll INF = 1LL << 60;

// 最小値・最大値更新。更新されたとき true
template<class T> bool chmin(T& a, const T& b) {
    if (b < a) { a = b; return true; }
    return false;
}
template<class T> bool chmax(T& a, const T& b) {
    if (a < b) { a = b; return true; }
    return false;
}

// 01. Union-Find: 経路圧縮 + サイズが小さい木を大きい木に結合
// 償却 O(alpha(N)) / メモリ O(N)
struct UnionFind {
    vector<ll> par, sz;
    explicit UnionFind(ll n) : par(n), sz(n,1) {
        iota(par.begin(), par.end(), 0LL);
    }
    ll root(ll x) {
        if (par[x] == x) return x;
        return par[x] = root(par[x]);
    }
    bool same(ll a, ll b) { return root(a) == root(b); }
    bool unite(ll a, ll b) {
        a = root(a); b = root(b);
        if (a == b) return false;  // 同一集合ならサイズを増やさない
        if (sz[a] < sz[b]) swap(a,b);
        par[b] = a;
        sz[a] += sz[b];
        return true;
    }
    ll size(ll x) { return sz[root(x)]; }
};

// 02. 通常グラフ BFS: 距離と直前の頂点 O(N+M)
// G[u] に辺の行き先を格納。未到達は -1。
struct BFSResult {
    vector<ll> dist, parent;
};
BFSResult bfs(const vector<vector<ll>>& G, ll s) {
    ll n = G.size();
    BFSResult ans{vector<ll>(n,-1), vector<ll>(n,-1)};
    queue<ll> q;
    q.push(s); ans.dist[s] = 0;
    while (!q.empty()) {
        ll v = q.front(); q.pop();
        for (ll to : G[v]) {
            if (ans.dist[to] != -1) continue;
            ans.dist[to] = ans.dist[v]+1;
            ans.parent[to] = v;
            q.push(to);
        }
    }
    return ans;
}

// 03. 経路復元: 親配列から開始点〜終点。O(経路長)
// s に到達できなければ空配列。BFSとDijkstraの parent に対応。
vector<ll> restore_path(const vector<ll>& parent, ll s, ll t) {
    vector<ll> path;
    for (ll v=t; v!=-1; v=parent[v]) {
        path.push_back(v);
        if (v == s) {
            reverse(path.begin(),path.end());
            return path;
        }
    }
    return {};
}

// 04. 格子 BFS (単一始点・複数始点共通) O(HW)
// '#' は壁、その他は通行可能。始点は通行可能な座標を指定。
// 例: grid_bfs(grid, {{sr,sc}});  複数の場合 {{r1,c1},{r2,c2}}
vector<vector<ll>> grid_bfs(const vector<string>& grid, const vector<P>& starts) {
    ll h=grid.size(), w=grid[0].size();
    vector<vector<ll>> dist(h,vector<ll>(w,-1));
    queue<P> q;
    for (auto [r,c] : starts) {
        if (r<0 || r>=h || c<0 || c>=w || grid[r][c]=='#' || dist[r][c]!=-1) continue;
        q.push({r,c}); dist[r][c]=0;
    }
    const int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};
    while (!q.empty()) {
        auto [r,c]=q.front(); q.pop();
        rep(k,0,4) {
            ll nr=r+dr[k], nc=c+dc[k];
            if (nr<0 || nr>=h || nc<0 || nc>=w) continue;
            if (grid[nr][nc]=='#' || dist[nr][nc]!=-1) continue;
            dist[nr][nc]=dist[r][c]+1;
            q.push({nr,nc});
        }
    }
    return dist;
}

// 05. DFS (stack版): 始点から到達可能な頂点ごとに true O(N+M)
// 深い再帰によるスタックオーバーフローを避ける。後行順は返さない。
vector<bool> dfs(const vector<vector<ll>>& G, ll s) {
    vector<bool> seen(G.size(),false);
    stack<ll> st;
    st.push(s); seen[s]=true;
    while (!st.empty()) {
        ll v=st.top(); st.pop();
        for (ll to:G[v]) {
            if (seen[to]) continue;
            seen[to]=true; st.push(to);
        }
    }
    return seen;
}

// 06. Dijkstra: 非負の辺重み限定。O((N+M) log(N+M))
// G[u] の要素は {行き先, 重み}。未到達 INF、親 -1。
// 有効な距離・辺重みは INF 未満を仮定。
struct DijkstraResult {
    vector<ll> dist, parent;
};
DijkstraResult dijkstra(const vector<vector<P>>& G, ll s) {
    ll n=G.size();
    DijkstraResult ans{vector<ll>(n,INF),vector<ll>(n,-1)};
    priority_queue<P,vector<P>,greater<P>> pq;
    ans.dist[s]=0; pq.push({0,s});
    while (!pq.empty()) {
        auto [d,v]=pq.top(); pq.pop();
        if (d!=ans.dist[v]) continue;
        for (auto [to,c]:G[v]) {
            if (d<=INF-c && chmin(ans.dist[to],d+c)) {
                ans.parent[to]=v;
                pq.push({ans.dist[to],to});
            }
        }
    }
    return ans;
}

// 07. Kruskal: 無向グラフの最小全域木 (非連結なら最小全域森)
// edges の要素は {コスト, 端点a, 端点b}。O(M log M + N)
// connected==false なら全頂点を結ぶ木は存在しない。
struct MSTResult {
    ll cost;
    bool connected;
    vector<tuple<ll,ll,ll>> chosen;
};
MSTResult kruskal(ll n, vector<tuple<ll,ll,ll>> edges) {
    sort(edges.begin(),edges.end());
    UnionFind uf(n);
    MSTResult ans{0,false,{}};
    for (auto [c,a,b]:edges) {
        if (uf.unite(a,b)) {
            ans.cost+=c; ans.chosen.push_back({c,a,b});
        }
    }
    ans.connected=(n==0 || (ll)ans.chosen.size()==n-1);
    return ans;
}

// 08. めぐる式二分探索: ng は偽、ok は真。探索はどちら向きも可。
// 整数領域で判定関数が単調であり、両端の差が long long 内に収まる前提。
// O(log(|ok-ng|)) 回の判定。ng/ok は範囲外の番兵でもよい。
template<class F> ll binary_search_ok(ll ng, ll ok, F check) {
    while (llabs(ok-ng)>1) {
        ll mid=ng+(ok-ng)/2;
        if (check(mid)) ok=mid;
        else ng=mid;
    }
    return ok;
}

// 09. ソート済み配列で閉区間 [l,r] の値を持つ要素数。O(log N)
ll count_in_range(const vector<ll>& a, ll l, ll r) {
    if (l>r) return 0;
    return upper_bound(a.begin(),a.end(),r)-lower_bound(a.begin(),a.end(),l);
}

// 10. 一次元累積和: 構築 O(N)、区間 [l,r) の合計 O(1)
struct PrefixSum {
    vector<ll> s;
    explicit PrefixSum(const vector<ll>& a):s(a.size()+1,0) {
        rep(i,0,(ll)a.size()) s[i+1]=s[i]+a[i];
    }
    ll sum(ll l,ll r) const { return s[r]-s[l]; }
};

// 11. 二次元累積和: 構築 O(HW)、長方形 [r1,r2) x [c1,c2) O(1)
struct PrefixSum2D {
    vector<vector<ll>> s;
    explicit PrefixSum2D(const vector<vector<ll>>& a) {
        ll h=a.size(), w=a[0].size();
        s.assign(h+1,vector<ll>(w+1,0));
        rep(i,0,h) rep(j,0,w) {
            s[i+1][j+1]=s[i][j+1]+s[i+1][j]-s[i][j]+a[i][j];
        }
    }
    ll sum(ll r1,ll c1,ll r2,ll c2) const {
        return s[r2][c2]-s[r1][c2]-s[r2][c1]+s[r1][c1];
    }
};

// 12. 一次元いもす法: 区間 [l,r) 加算 O(1)、最終配列 O(N)
struct Imos {
    ll n;
    vector<ll> d;
    explicit Imos(ll n):n(n),d(n+1,0){}
    void add(ll l,ll r,ll x) {
        d[l]+=x; d[r]-=x;
    }
    vector<ll> build() const {
        vector<ll> a(n);
        ll cur=0;
        rep(i,0,n) {
            cur+=d[i]; a[i]=cur;
        }
        return a;
    }
};

// 13. 二次元いもす法: 長方形 [r1,r2) x [c1,c2) 加算 O(1)、復元 O(HW)
struct Imos2D {
    ll h,w;
    vector<vector<ll>> d;
    Imos2D(ll h,ll w):h(h),w(w),d(h+1,vector<ll>(w+1,0)){}
    void add(ll r1,ll c1,ll r2,ll c2,ll x) {
        d[r1][c1]+=x; d[r1][c2]-=x;
        d[r2][c1]-=x; d[r2][c2]+=x;
    }
    vector<vector<ll>> build() const {
        auto a=d;
        rep(i,0,h) rep(j,1,w) a[i][j]+=a[i][j-1];
        rep(i,1,h) rep(j,0,w) a[i][j]+=a[i-1][j];
        a.resize(h);
        for(auto& row:a) row.resize(w);
        return a;
    }
};

// 14. 座標圧縮: 元の値を昇順の順位 (0-index) に変換
// 構築 O(N log N)、順位変換 O(log N)、復元 O(1)
struct Compress {
    vector<ll> vals;
    explicit Compress(vector<ll> v):vals(move(v)) {
        sort(vals.begin(),vals.end());
        vals.erase(unique(vals.begin(),vals.end()),vals.end());
    }
    // x が登録済みなら、その順位を返す。未登録なら挿入位置を返す。
    ll index(ll x) const {
        return lower_bound(vals.begin(),vals.end(),x)-vals.begin();
    }
    ll value(ll i) const { return vals[i]; }
    ll size() const { return vals.size(); }
};

// 15. Frog型最小コストDP: 最大 k 個先へ移動可
// ジャンプ i->j のコスト |h[i]-h[j]|。O(NK) / O(N)。n>=1,k>=1。
ll frog_dp(const vector<ll>& h,ll k) {
    ll n=h.size();
    vector<ll> dp(n,INF);
    dp[0]=0;
    rep(i,0,n) {
        rep(j,1,k+1) {
            if(i+j>=n) break;
            chmin(dp[i+j],dp[i]+llabs(h[i+j]-h[i]));
        }
    }
    return dp[n-1];
}

// 16. 部分和DP: 非負整数のみ。各要素1回まで使って target を作れるか。
// O(N*target) / O(target)。逆順で更新して同じ要素の再利用を防止。
bool subset_sum(const vector<ll>& a,ll target) {
    vector<bool> dp(target+1,false);
    dp[0]=true;
    for(ll x:a) {
        for(ll s=target;s>=x;--s) {
            dp[s]=dp[s] || dp[s-x];
        }
    }
    return dp[target];
}

// 17. 0-1 ナップサックDP: 各品物1回以下、容量 W 以下で価値最大
// items の要素は {重さ, 価値}。重さは非負整数。O(NW) / O(W)。
ll knapsack01(ll W,const vector<P>& items) {
    vector<ll> dp(W+1,0);
    for(auto [w,v]:items) {
        for(ll j=W;j>=w;--j) {
            chmax(dp[j],dp[j-w]+v);
        }
    }
    return dp[W];
}

// 18. ダブリング: 次に移動する頂点が固定されているとき k 回移動
// next[v] は次の頂点(0-index)。最大 2^LOG-1 回まで。
// 構築 O(N logK)、各問い合わせ O(logK)。標準 LOG=60 (k<2^60)。
struct Doubling {
    int LOG;
    vector<vector<ll>> up;
    explicit Doubling(const vector<ll>& next,int log=60):LOG(log),up(log,vector<ll>(next.size())) {
        up[0]=next;
        rep(k,1,LOG) rep(v,0,(ll)next.size()) {
            up[k][v]=up[k-1][up[k-1][v]];
        }
    }
    ll jump(ll v,ll k) const {
        rep(b,0,LOG) if((k>>b)&1LL) v=up[b][v];
        return v;
    }
};
