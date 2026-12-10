## cuno の改善点

### cuno lint --fix でパッケージ自身のヘッダも直してほしい

ヘッダの中のマクロで `bugprone-macro-parentheses` の警告が出た。

```
include/collections/slist.h:25:50: warning: macro argument should be enclosed in parentheses [bugprone-macro-parentheses]
```

clang-tidy は自動修正（fix-it）を示しているが、`cuno lint --fix` は何も直さない。
仕様では `--fix` はソースファイルだけを直し、ヘッダは書き換えない（`include-dirs` の他人のヘッダを書き換えないため）。

しかし、`include/<パッケージ名>/` は cuno 自身が決めているパッケージの公開ヘッダの場所なので、
パスを正規化して比べれば「パッケージ自身のヘッダか」は正規表現なしで確実に判定できるはず。
ヘッダオンリーのマクロやインライン関数を多く書くライブラリでは、ヘッダの指摘こそ直したい。

expected:

`cuno lint --fix` が、パッケージ自身の `include/` 以下のヘッダの指摘も直す。
`include-dirs` で読み込んだ外部のヘッダは、今まで通り書き換えない。

```
$ cuno lint
D:\dev\c\collections\include\collections/slist.h:25:50: warning: macro argument should be enclosed in parentheses [bugprone-macro-parentheses]
   25 | #define slist_for_each(it, list) for (SListNode *it = (list)->head; it != nullptr; it = it->next)
      |                                                  ^
      |                                                  ( )
D:\dev\c\collections\include\collections/slist.h:25:69: warning: macro argument should be enclosed in parentheses [bugprone-macro-parentheses]
   25 | #define slist_for_each(it, list) for (SListNode *it = (list)->head; it != nullptr; it = it->next)
      |                                                                     ^
      |                                                                     ( )
D:\dev\c\collections\include\collections/slist.h:25:84: warning: macro argument should be enclosed in parentheses [bugprone-macro-parentheses]
   25 | #define slist_for_each(it, list) for (SListNode *it = (list)->head; it != nullptr; it = it->next)
      |                                                                                    ^
      |                                                                                    ( )
D:\dev\c\collections\include\collections/slist.h:25:89: warning: macro argument should be enclosed in parentheses [bugprone-macro-parentheses]
   25 | #define slist_for_each(it, list) for (SListNode *it = (list)->head; it != nullptr; it = it->next)
      |                                                                                         ^ 
      |                                                                                         ( )
      Linted 3 files: 4 warnings, 0 errors
```