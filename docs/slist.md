# Singly Linked List（単方向連結リスト）

ヘッダ：`include/collections/slist.h`

## 概念

各ノードが「次のノード」へのポインタだけを持つ連結リスト。
先頭（`head`）から順にたどることはできるが、逆向きにはたどれない。

このライブラリのリストは**侵入型**で、ノード（`SListNode`）を要素の構造体に埋め込んで使う。
リストはノード同士をつなぐだけで、メモリの確保はしない。ノードから要素に戻るには `container_of` を使う。

```c
typedef struct Item {
    int value;
    SListNode node;
} Item;
```

## 図

```
list.head
   │
   ▼
┌───────┐    ┌───────┐    ┌───────┐
│ Item  │    │ Item  │    │ Item  │
│ node ─┼───▶│ node ─┼───▶│ node ─┼───▶ nullptr
└───────┘    └───────┘    └───────┘
```

先頭に追加（push_front）：

```
新しいノードの next に今の head を入れ、head を新しいノードにする
head ─▶ [new] ─▶ [A] ─▶ [B] ─▶ nullptr
```

## 計算量

| 操作 | 計算量 |
| --- | --- |
| 先頭に追加 / 先頭を取り出す | O(1) |
| 指定したノードの後ろに追加 / 後ろを取り除く | O(1) |
| 任意のノードを取り除く（`slist_remove`） | O(n)：1 つ前のノードを探す必要がある |
| 含まれているか調べる / 逆順にする | O(n) |
| 要素数（`len`） | O(1)：操作のたびに数えている |

## 長所と短所

**長所**
- ノードがポインタ 1 つだけで、最も小さい
- 先頭への出し入れが O(1) で、スタック（LIFO）として使える
- 侵入型なので、要素の確保とは独立に使える

**短所**
- 1 つ前のノードが分からないので、任意のノードの削除は O(n)
- 末尾への追加も O(n)（末尾のポインタを別に持てば O(1) にできる）
- ノードがメモリ上に散らばるので、配列よりキャッシュ効率が悪い

## 用途

- **フリーリスト**：Pool Allocator の空きブロックの管理は、まさに侵入型の単方向リスト
- **ハッシュ表のチェイン**：同じバケットに入った要素をつなぐ（Linux の `hlist`）
- **ロックフリーのスタック**：先頭のポインタ 1 つを原子的に書き換えるだけで push / pop できる
- **コンパイラ**：引数リストや文のリストなど、作った順の逆でもよい列

## 実例

- Linux カーネル：`hlist_head` / `hlist_node`（ハッシュ表用の単方向リスト）、`llist`（ロックフリーの単方向リスト）
- Windows カーネル：`SLIST_HEADER`（Interlocked Singly Linked List）
- BSD：`<sys/queue.h>` の `SLIST`

## API

| 関数 / マクロ | 説明 |
| --- | --- |
| `void slist_init(SList *list)` | 空のリストにする |
| `bool slist_is_empty(const SList *list)` | 空なら `true` |
| `bool slist_contains(const SList *list, const SListNode *node)` | `node` がリストに入っていれば `true`。O(n) |
| `void slist_push_front(SList *list, SListNode *node)` | 先頭に追加する |
| `SListNode *slist_pop_front(SList *list)` | 先頭を取り出す。空なら `nullptr` |
| `void slist_insert_after(SList *list, SListNode *pos, SListNode *node)` | `pos` の後ろに `node` を追加する |
| `SListNode *slist_remove_after(SList *list, SListNode *pos)` | `pos` の後ろのノードを取り除いて返す。なければ `nullptr` |
| `bool slist_remove(SList *list, SListNode *node)` | `node` を取り除く。入っていなければ `false`。O(n) |
| `void slist_reverse(SList *list)` | 順序を逆にする |
| `slist_for_each(it, list)` | 先頭から順に `SListNode *it` を回す `for` 文 |

**契約**（破ると `assert` で止まる）
- `list` と、渡すノードは `nullptr` でないこと
- 追加するノードは、まだこのリストに入っていないこと（二重に入れると、リストが輪になって終わらなくなる）
- `pos` は、このリストに入っているノードであること

デバッグビルドでは、追加のたびに「すでに入っていないか」をリストをたどって確かめるので、追加も O(n) になる。

**取り除いたノード**：`next` を `nullptr` に戻す。取り除いたノードを別のリストに入れ直してよい。

**`slist_for_each` の中での削除**：ループ変数 `it` のノードを取り除くと、`it->next` が `nullptr` になり、そこでループが終わってしまう。
たどりながら取り除くときは、先に次のノードを変数に取っておく。

## 実装メモ

- **ポインタのポインタで削除する**：`slist_remove` は、「1 つ前のノードの `next`」または「`head`」を指すポインタ（`SListNode **link`）を持ちながらたどる。見つけたら `*link = node->next;` の 1 行でつなぎ替える。先頭の削除と途中の削除を、場合分けなしで同じコードで扱える
- **逆順にする**：`prev`・`cur`・`next` の 3 つのポインタで、各ノードの `next` を 1 つ前に向け直していく。O(n) で、追加のメモリを使わない
- **`len` を持つ**：要素数を毎回数えると O(n) になるので、追加・削除のたびに増減させる
- **侵入型なので確保しない**：ノードの置き場所（スタック上、配列、Pool など）とライフタイムは使う側が管理する。リストに入ったまま要素を解放すると、リストが解放済みのメモリを指すことになる