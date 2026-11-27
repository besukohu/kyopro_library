# verify

ライブラリ本体は `src/` にある。各ファイルは `#include <bits/stdc++.h>`・`using namespace std;`・`using ll = long long;` だけを前提にし、
ライブラリ同士の include は相対パスで書く（`#include "../data-structure/sparse_table.hpp"` など）。
コンテストで使うときは `-I kyopro_lib/src` を付ければ `#include "data-structure/segtree.hpp"` で読める。

## 自動 verify（competitive-verifier + GitHub Actions）

push すると [.github/workflows/verify.yml](../.github/workflows/verify.yml) が実行される。
結果は GitHub Pages のドキュメントに反映される。

置き場所は `verify/yosupo/`、`verify/aoj/`、`verify/unit/` など自由。ファイル名にも決まりはない（`*.test.cpp` にしておくと分かりやすい）。
ファイル中の次のコメントでテストとして扱われる。

```cpp
// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/point_add_range_sum
#include "src/data-structure/segtree.hpp"   // リポジトリのルートからのパスで書ける
```

| 属性 | 用途 |
|---|---|
| `PROBLEM <URL>` | Library Checker / AOJ / yukicoder の問題 |
| `ERROR 1e-6` | 小数出力の許容誤差 |
| `TLE 10` | 制限時間（秒） |
| `STANDALONE` | `main` を実行して exit code 0 なら AC（愚直解とのランダム比較など） |
| `LOCALCASE <dir>` | 手元の `{name}.in` / `{name}.out` で判定 |

コンパイルの設定は [.competitive-verifier/config.toml](../.competitive-verifier/config.toml) にある（`-std=c++20`、AC Library あり）。

## 手動 verify（AtCoder / Codeforces などに手で提出したもの）

`verify/manual/<サイト>/<問題>.cpp` に、AC したコードとメタデータを残す。
管理には [scripts/manual_verify.py](../scripts/manual_verify.py) を使う。

```sh
# 1. 雛形を作り、AC したコードを貼る
python3 scripts/manual_verify.py new verify/manual/atcoder/abc183_f.cpp \
    --url https://atcoder.jp/contests/abc183/tasks/abc183_f --tags "UnionFind, マージテク"

# 2. 提出して AC したら、提出 URL と依存ライブラリのハッシュを記録する
python3 scripts/manual_verify.py stamp verify/manual/atcoder/abc183_f.cpp \
    --submission https://atcoder.jp/contests/abc183/submissions/xxxxxxxx

# 3. ライブラリを変更した後に、記録が古くなっていないか確認する
python3 scripts/manual_verify.py check

# タグごとの一覧（Markdown）を出す
python3 scripts/manual_verify.py index
```

- `check` は、記録時から依存ライブラリ（推移的に include しているもの）の内容が変わっていれば `STALE`（要再提出）と表示する。
- `strength` は省略してよい。テストが弱そうな問題にだけ `// manual-verify: strength weak` と書いておくと、一覧で見分けられる。`weak` のものは STANDALONE のランダムテストで補強するとよい。
- push 時に [.github/workflows/manual-verify.yml](../.github/workflows/manual-verify.yml) が `check` を実行し、一覧を Actions の Summary に出す。失敗にはせず、warning を出すだけ。

## 手元での実行

```sh
pip install competitive-verifier
git clone --depth 1 https://github.com/atcoder/ac-library.git /tmp/ac-library
competitive-verifier oj-resolve --config .competitive-verifier/config.toml > verify_files.json
competitive-verifier verify --verify-json verify_files.json -o result.json
```

oj-resolve は `git ls-files` で対象を集めるので、新しいファイルは `git add` してから実行する。
