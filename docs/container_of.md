# container_of（メンバから構造体を逆算する）

ヘッダ：`include/collections/container_of.h`

## 概念

構造体の中のメンバを指すポインタから、その構造体全体の先頭を指すポインタを求めるマクロ。
「メンバのアドレス − 構造体の先頭からメンバまでの距離」を計算するだけである。

侵入型のデータ構造（連結リストなど）では、リストがつなぐのは要素の中に埋め込まれたノードであり、要素そのものではない。
リストをたどって得られるのはノードのポインタなので、要素を取り出すには `container_of` で逆算する。

## 図

```
Enemy（構造体の先頭）
|  hp  |  speed  |  link  |  name ...  |
^                ^
|                └ &enemy.link（リストが持っているポインタ）
└ container_of(&enemy.link, Enemy, link)

距離 = offsetof(Enemy, link)
先頭 = (unsigned char *)&enemy.link - offsetof(Enemy, link)
```

## offsetof

`offsetof(型, メンバ)` は `<stddef.h>` のマクロで、構造体の先頭からメンバまでのバイト数を返す。
コンパイル時に決まる定数で、パディングも含めた実際の配置を反映する。

## 使い方

```c
typedef struct Enemy {
    int hp;
    ListNode node;
} Enemy;

ListNode *n = ...;                           // リストから得たノード
Enemy *enemy = container_of(n, Enemy, node); // ノードを含む Enemy
```

1 つの構造体に複数のノードを埋め込めば、同じ要素を複数のリストに同時に入れられる。
どのノードから逆算するかは、3 つ目の引数（メンバ名）で指定する。

## 型の検査

マクロの中の `1 ? (ptr) : &((type *)nullptr)->member` は、型の検査のためだけにある。

- 条件演算子は、`1`（常に真）なので `ptr` の値しか使わない。`&((type *)nullptr)->member` の側は評価されない（`nullptr` を参照外しすることはない）
- ただし、条件演算子の 2 つの選択肢は型がそろっている必要がある。`ptr` の型と `member` の型が違うと、コンパイラが `pointer type mismatch` を報告する
- そのため、`int *` を `Link` のメンバとして逆算するような取り違えは、コンパイルエラーになる（`-Werror` のため）

Linux カーネルの `container_of` も、同じ目的で型を検査している（実装は GCC 拡張を使う）。

## 用途

- 侵入型の連結リスト（このライブラリの Singly / Doubly Linked List）
- 侵入型の木やハッシュ表（Linux の `rb_node`、`hlist_node`）
- コールバックで渡されたメンバのポインタから、それを持つオブジェクトに戻る処理

## 実装メモ

- **`unsigned char *` にしてから引く**：ポインタの引き算は「要素の大きさ」単位なので、1 バイト単位で計算するには `unsigned char *` に変換する
- **const は外れる**：`const` のメンバを渡しても、結果は `type *`（const なし）になる。読み取り専用で使うときは、呼び出し側で `const` を付けて受ける
- **名前の衝突**：`container_of` は一般的な名前なので、他のライブラリ（Linux のヘッダなど）と同時に読み込むと衝突する可能性がある
- **静的解析の誤検知**：clang-tidy の `clang-analyzer-security.ArrayBound` は、ポインタの範囲をメンバ単位で追跡するので、メンバから構造体の先頭へ戻る計算を範囲外アクセスと判定する。戻った先は同じオブジェクトの中なので問題ない。このリポジトリでは、このチェックを `Cuno.toml` の `[lint] allow` で無効にしている