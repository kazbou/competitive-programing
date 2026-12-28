# AtCoder C++17 自分用テンプレート集

これまでの学習範囲（二分探索、累積和・いもす、DP、BFS、グラフ、Union-Find、座標圧縮、クラスカル法）を中心に、18種類をまとめた。
ダブリングは次の学習用も兼ねて収録。DFSは基本の到達判定版。

## コンテストで使う際の注意（2026年12月28日時点）

このテンプレートは生成AIを用いて作成したため、そのまま非公開の状態でABC・ARC・AGCの開催中にコピーして提出しないこと。
利用するなら、コンテスト開始前にGitHubなどのWeb上に公開し、第三者が公開内容と公開時刻を確認できるようにする。提出コードにはその参照URLをコメントとして付ける。
開催中に生成AIを使って修正・質問・コード生成するのは原則禁止。
公式ルール: https://info.atcoder.jp/entry/llm-rules-ja
別形式のコンテストは各規則を確認すること。

## 基本ルール

- C++17、頂点・格子・配列の添字はすべて0-index。
- 入力が1-indexなら読み込み直後に --a; --b; 等で変換する。
- 区間は原則 [l,r)（左端を含む、右端を含まない）。二次元も同様。
- 例外として count_in_range は値の閉区間 [l,r]。
- 複数のアルゴリズムを使うときは型定義を重複させない。
- #pragma once とローカル #include "atcoder_templates.hpp" はローカル用。AtCoderに提出するときは必要な部分を提出コード内に展開する。
- 入力の添字範囲、非負条件、配列サイズ、整数のオーバーフロー、メモリ制限は自分で確認すること。

## 最初に置く基本テンプレート

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using P = pair<ll,ll>;
#define rep(i,a,b) for(ll i=(a);i<(b);++i)
#define rrep(i,a,b) for(ll i=(a);i>=(b);--i)
#define fore(i,a) for(auto &i:(a))
constexpr ll INF = 1LL << 60;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 問題を解く
}
```

## 収録アルゴリズム

| 番号 | 名前 | 主な使用場面 | 計算量 |
|---:|---|---|---|
| 01 | Union-Find | 連結判定・集合統合 | 償却 O(α(N)) / 操作 |
| 02 | BFS | 重みなしグラフの最短距離 | O(N+M) |
| 03 | 経路復元 | BFS・Dijkstraの親配列を使う | O(経路長) |
| 04 | 格子BFS | 迷路・複数始点の最短距離 | O(HW) |
| 05 | DFS | 到達可能性 | O(N+M) |
| 06 | Dijkstra | 非負重み付きグラフの最短距離 | O((N+M)log(N+M)) |
| 07 | Kruskal | 最小全域木・最小全域森 | O(M log M+N) |
| 08 | 答えの二分探索 | 単調な条件を満たす境界 | O(log(探索幅) × 判定時間) |
| 09 | lower/upper_bound | ソート済み配列で値の範囲を数える | O(log N) |
| 10 | 一次元累積和 | 区間和が何度も必要 | 前処理 O(N)、取得 O(1) |
| 11 | 二次元累積和 | 長方形内の合計 | 前処理 O(HW)、取得 O(1) |
| 12 | 一次元いもす法 | 複数の区間加算・最終配列 | 加算 O(1)、復元 O(N) |
| 13 | 二次元いもす法 | 複数の長方形加算 | 加算 O(1)、復元 O(HW) |
| 14 | 座標圧縮 | 巨大な値を順位に変換 | 前処理 O(N log N)、変換 O(log N) |
| 15 | Frog型DP | 最大K個先へ飛ぶ最小コスト | O(NK) |
| 16 | 部分和DP | 目標和を作れるか | O(N×target) |
| 17 | 0-1ナップサックDP | 容量制約の価値最大化 | O(NW) |
| 18 | ダブリング | 同じ遷移をK回繰り返す | 前処理 O(N log K)、取得 O(log K) |

## 使用例

以下はテンプレート本体を同じソース内に貼り付けた、またはローカルでインクルードした状態を想定。

### Union-Find
```cpp
UnionFind uf(n);
uf.unite(0,1);
cout << uf.same(0,1) << "\n";  // 1
cout << uf.size(0) << "\n";    // 2
```

### グラフ・BFS・経路復元・DFS
```cpp
vector<vector<ll>> G(n);
rep(i,0,m){
    ll a,b; cin>>a>>b;
    --a; --b;  // 1-index入力の場合
    G[a].push_back(b);
    G[b].push_back(a);
}
auto res=bfs(G,0);
cout<<res.dist[n-1]<<"\n";
auto path=restore_path(res.parent,0,n-1);
auto seen=dfs(G,0);
```

### 格子BFS
```cpp
// grid の '#' を壁とする。
auto dist=grid_bfs(grid,{{sr,sc}});
// 複数始点:
vector<P> starts;
// 必要な始点を starts に push_back する。
auto dist2=grid_bfs(grid,starts);
```
黒マスからの拡大問題など、'#' 自体を始点かつ通行可能にしたい場合は壁の条件を問題に合わせて変更する。

### Dijkstra
```cpp
vector<vector<P>> G(n);
rep(i,0,m){
    ll a,b,c; cin>>a>>b>>c;
    --a; --b;
    G[a].push_back({b,c});  // 行き先, 重み
    G[b].push_back({a,c});  // 無向グラフの場合
}
auto res=dijkstra(G,0);
if(res.dist[n-1]==INF) cout<<-1<<"\n";
else cout<<res.dist[n-1]<<"\n";
```

### Kruskal
```cpp
vector<tuple<ll,ll,ll>> edges;
rep(i,0,m){
    ll a,b,c; cin>>a>>b>>c;
    --a; --b;
    edges.push_back({c,a,b}); // コストを先頭に
}
auto res=kruskal(n,edges);
if(res.connected) cout<<res.cost<<"\n";
else cout<<-1<<"\n"; // 問題指定に従い変更
```
KruskalはUnion-Findも一緒にコピーすること。

### 答えの二分探索（最小の真を探す）
```cpp
// a: 各機械が製品1個に要する正の時間、k>=1
// min(a)*k が long long の範囲内に収まることを確認する。
auto check=[&](ll t){
    ll cnt=0;
    for(ll x:a){
        ll q=t/x;
        if(q>=k-cnt) return true; // 合計のオーバーフローを回避
        cnt+=q;
    }
    return false;
};
ll ans=binary_search_ok(0,*min_element(a.begin(),a.end())*k,check);
```
最大の真を探したいなら、真の境界を小さい側、偽の境界を大きい側に置く。

### 値の範囲の要素数
```cpp
sort(a.begin(),a.end());
cout<<count_in_range(a,l,r)<<"\n"; // 値 l 以上 r 以下
```

### 累積和
```cpp
PrefixSum ps(a);
cout<<ps.sum(l,r)<<"\n"; // a[l]〜a[r-1]

PrefixSum2D ps2(matrix);
cout<<ps2.sum(r1,c1,r2,c2)<<"\n";
```
たとえば0-indexの閉区間 [l,r] なら sum(l,r+1)。
1-indexで両端を含む区間 [L,R] なら sum(L-1,R)。

### いもす法
```cpp
Imos im(n);
im.add(l,r,x);                 // [l,r) に x を足す
auto a=im.build();

Imos2D im2(h,w);
im2.add(r1,c1,r2,c2,x);         // [r1,r2)×[c1,c2) に x を足す
auto a2=im2.build();
```
build() は初期値0からの総加算分を返す。初期配列がある問題ではその配列に加える。

### 座標圧縮
```cpp
Compress cx(x);
Compress cy(y);
vector<vector<ll>> cnt(cy.size(),vector<ll>(cx.size(),0));
rep(i,0,n) cnt[cy.index(y[i])][cx.index(x[i])]++;
```
圧縮した値どうしの差は元の座標差ではない。正確な距離や面積には元の値が必要。
縦横の種類数の積が大きすぎる場合は密な二次元配列を作らない。

### DP
```cpp
cout<<frog_dp(h,k)<<"\n";
cout<<(subset_sum(a,target)?"Yes":"No")<<"\n";
cout<<knapsack01(W,items)<<"\n";  // items: {重さ,価値}
```
DPは問題ごとに定義・遷移・初期値が変わるので、上のコードは典型パターンとして使う。
部分和と0-1ナップサックの逆順更新は、同じ品物を1回だけ使うために必要。

### ダブリング（次に学習する用）
```cpp
// next[v] が v の次の頂点を表す (0-index)
Doubling db(next,60);
cout<<db.jump(v,k)<<"\n"; // 0<=k<2^60
```
LOG は必要なビット数に合わせる（k=10^18程度なら60）。next は必ず有効な頂点に遷移する前提。

## 短い定型操作

```cpp
map<ll,ll> count;
for(ll x:a) count[x]++;

sort(a.begin(),a.end());
a.erase(unique(a.begin(),a.end()),a.end());

auto it=lower_bound(a.begin(),a.end(),x); // x以上の先頭
auto jt=upper_bound(a.begin(),a.end(),x); // xより大きい先頭
```

## 学習方針

まずはUnion-Find、BFS、Dijkstra、クラスカル法、二分探索、累積和、いもす法、座標圧縮を使いこなす。
次にダブリングを理解した後、トポロジカルソート・Fenwick Tree・セグメント木・LCA・数論などを習得するたびに追加する。
