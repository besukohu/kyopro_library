#!/usr/bin/env python3
"""手動 verify（AtCoder / Codeforces などに手で提出したもの）の記録を管理する。

記録ファイルは verify/manual/ 以下に置く。AC したコードの先頭に次のコメントを書く:

    // manual-verify: url https://atcoder.jp/contests/abc999/tasks/abc999_f
    // manual-verify: submission https://atcoder.jp/contests/abc999/submissions/12345678
    // manual-verify: verdict AC (max 812 ms / TL 2000 ms)
    // manual-verify: tags 木DP, 全方位木DP
    // manual-verify: date 2026-11-27
    // manual-verify: hash 0123456789abcdef
    // competitive-verifier: DISPLAY no-index

- strength : 省略可。テストが弱そうな問題にだけ `// manual-verify: strength weak` と書く
             （strong / weak。書かなければ普通扱い）
- date, hash は `stamp` サブコマンドが書き込む（手で書かない）
- hash は「この記録ファイルが include しているライブラリ（推移的に）」の内容のハッシュ。
  ライブラリを書き換えるとずれるので、`check` で「要再提出」として検出できる。

使い方:
    python3 scripts/manual_verify.py new verify/manual/atcoder/abc999_f.cpp --url URL
    python3 scripts/manual_verify.py stamp verify/manual/atcoder/abc999_f.cpp --submission URL
    python3 scripts/manual_verify.py check [--strict]
    python3 scripts/manual_verify.py index [-o FILE]
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANUAL_DIR = ROOT / "verify" / "manual"
SOURCE_SUFFIXES = {".cpp", ".hpp", ".cc", ".h"}

META_RE = re.compile(r"^\s*//\s*manual-verify:\s*([A-Za-z_]+)\s*(.*?)\s*$")
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
KEY_ORDER = ["url", "submission", "verdict", "tags", "strength", "date", "hash"]
REQUIRED = ["url", "submission", "verdict"]
STRENGTHS = {"strong", "normal", "weak"}
HASH_LEN = 16


# ---------------------------------------------------------------- dependencies


def resolve_include(name: str, from_file: Path) -> Path | None:
    """#include "name" を解決する（ファイルと同じディレクトリ → リポジトリルートの順）。"""
    for base in (from_file.parent, ROOT):
        cand = (base / name).resolve()
        if cand.is_file():
            return cand
    return None


def dependencies(path: Path) -> list[Path]:
    """path が推移的に include しているリポジトリ内のファイル（path 自身は除く）。"""
    seen: set[Path] = set()
    stack = [path.resolve()]
    while stack:
        cur = stack.pop()
        for line in cur.read_text(encoding="utf-8").splitlines():
            m = INCLUDE_RE.match(line)
            if not m:
                continue
            dep = resolve_include(m.group(1), cur)
            if dep is not None and dep not in seen and dep != path.resolve():
                seen.add(dep)
                stack.append(dep)
    return sorted(seen, key=rel)


def rel(p: Path) -> str:
    return p.resolve().relative_to(ROOT).as_posix()


def deps_hash(deps: list[Path]) -> str:
    h = hashlib.sha256()
    for d in deps:
        h.update(rel(d).encode())
        h.update(b"\0")
        h.update(d.read_bytes())
        h.update(b"\0")
    return h.hexdigest()[:HASH_LEN]


# ---------------------------------------------------------------- records


@dataclass
class Record:
    path: Path
    meta: dict[str, str] = field(default_factory=dict)

    @classmethod
    def load(cls, path: Path) -> "Record":
        meta: dict[str, str] = {}
        for line in path.read_text(encoding="utf-8").splitlines():
            m = META_RE.match(line)
            if m:
                meta[m.group(1).lower()] = m.group(2)
        return cls(path, meta)

    @property
    def tags(self) -> list[str]:
        raw = self.meta.get("tags", "")
        return [t.strip() for t in re.split(r"[,、]", raw) if t.strip()]

    def status(self) -> tuple[str, str]:
        """(状態, 補足) を返す。状態は OK / STALE / UNSTAMPED / INCOMPLETE。"""
        missing = [k for k in REQUIRED if not self.meta.get(k)]
        if missing:
            return "INCOMPLETE", "未記入: " + ", ".join(missing)
        if not self.meta.get("hash"):
            return "UNSTAMPED", "stamp していない"
        cur = deps_hash(dependencies(self.path))
        if cur != self.meta["hash"]:
            return "STALE", f"記録 {self.meta['hash']} / 現在 {cur}"
        return "OK", ""


def manual_files() -> list[Path]:
    if not MANUAL_DIR.is_dir():
        return []
    return sorted(p for p in MANUAL_DIR.rglob("*") if p.suffix in SOURCE_SUFFIXES and p.is_file())


def set_meta(path: Path, updates: dict[str, str]) -> None:
    """記録ファイルのメタデータ行を更新する（無ければ既存のメタデータ行の後ろ、または先頭に追加）。"""
    lines = path.read_text(encoding="utf-8").splitlines(keepends=True)
    remaining = dict(updates)
    last_meta = -1
    for i, line in enumerate(lines):
        m = META_RE.match(line)
        if not m:
            continue
        last_meta = i
        key = m.group(1).lower()
        if key in remaining:
            lines[i] = f"// manual-verify: {key} {remaining.pop(key)}\n"
    new_lines = [f"// manual-verify: {k} {v}\n" for k, v in sorted(remaining.items(), key=lambda kv: key_rank(kv[0]))]
    lines[last_meta + 1 : last_meta + 1] = new_lines
    path.write_text("".join(lines), encoding="utf-8")


def key_rank(key: str) -> int:
    return KEY_ORDER.index(key) if key in KEY_ORDER else len(KEY_ORDER)


# ---------------------------------------------------------------- commands


def cmd_new(args: argparse.Namespace) -> int:
    path = Path(args.file)
    if path.exists():
        print(f"{path} は既に存在します", file=sys.stderr)
        return 1
    path.parent.mkdir(parents=True, exist_ok=True)
    header = [
        f"// manual-verify: url {args.url}",
        "// manual-verify: submission ",
        "// manual-verify: verdict AC",
        f"// manual-verify: tags {args.tags or ''}".rstrip(),
    ]
    if args.strength:
        header.append(f"// manual-verify: strength {args.strength}")
    header += [
        "// competitive-verifier: DISPLAY no-index",
        "",
    ]
    path.write_text("\n".join(header) + "\n", encoding="utf-8")
    print(f"作成しました: {path}")
    print("AC したコードを貼り付けて提出 URL を書いたら、stamp を実行してください。")
    return 0


def cmd_stamp(args: argparse.Namespace) -> int:
    for f in args.files:
        path = Path(f)
        updates = {
            "hash": deps_hash(dependencies(path)),
            "date": args.date or datetime.date.today().isoformat(),
        }
        if args.submission:
            updates["submission"] = args.submission
        if args.verdict:
            updates["verdict"] = args.verdict
        set_meta(path, updates)
        deps = ", ".join(rel(d) for d in dependencies(path)) or "(なし)"
        print(f"stamp: {f}  hash={updates['hash']}  依存: {deps}")
    return 0


def cmd_check(args: argparse.Namespace) -> int:
    files = manual_files()
    if not files:
        print("手動 verify の記録はありません (verify/manual/)")
        return 0
    bad = 0
    gha = args.github
    for p in files:
        r = Record.load(p)
        st, note = r.status()
        print(f"{st:<10} {rel(p)}" + (f"  ({note})" if note else ""))
        if st != "OK":
            bad += 1
            if gha:
                level = "warning" if st != "INCOMPLETE" else "error"
                print(f"::{level} file={rel(p)}::{st}: {note or '要再提出'}")
        if r.meta.get("strength") and r.meta["strength"] not in STRENGTHS:
            print(f"  strength は {sorted(STRENGTHS)} のどれかにしてください: {r.meta['strength']}")
    print(f"\n{len(files)} 件中 {len(files) - bad} 件 OK")
    return 1 if (args.strict and bad) else 0


def cmd_index(args: argparse.Namespace) -> int:
    records = [Record.load(p) for p in manual_files()]
    by_tag: dict[str, list[Record]] = {}
    for r in records:
        for t in r.tags or ["(タグなし)"]:
            by_tag.setdefault(t, []).append(r)

    mark = {"OK": "✅", "STALE": "⚠️ 要再提出", "UNSTAMPED": "❔ 未 stamp", "INCOMPLETE": "❌ 未記入あり"}
    out = ["# 手動 verify 一覧", "", f"{len(records)} 件", ""]
    for tag in sorted(by_tag, key=lambda t: (t == "(タグなし)", t)):
        out += [f"## {tag}", "", "| 問題 | 状態 | 強さ | 依存ライブラリ | 記録 |", "|---|---|---|---|---|"]
        for r in by_tag[tag]:
            st, _ = r.status()
            url = r.meta.get("url", "")
            sub = r.meta.get("submission", "")
            deps = "<br>".join(f"`{rel(d)}`" for d in dependencies(r.path) if rel(d) != "src/base.hpp")
            out.append(
                f"| [{url.rstrip('/').split('/')[-1] or rel(r.path)}]({url}) | {mark[st]} | {r.meta.get('strength', '')} "
                f"| {deps} | [提出]({sub}) `{rel(r.path)}` |"
            )
        out.append("")
    text = "\n".join(out)
    if args.output:
        Path(args.output).write_text(text, encoding="utf-8")
    else:
        print(text)
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("new", help="記録ファイルの雛形を作る")
    p.add_argument("file")
    p.add_argument("--url", required=True, help="問題の URL")
    p.add_argument("--tags", help="カンマ区切りのタグ")
    p.add_argument("--strength", choices=sorted(STRENGTHS), help="省略可（テストが弱そうなときだけ weak を指定）")
    p.set_defaults(func=cmd_new)

    p = sub.add_parser("stamp", help="提出後に実行: 依存ライブラリのハッシュと日付を書き込む")
    p.add_argument("files", nargs="+")
    p.add_argument("--submission", help="提出 URL")
    p.add_argument("--verdict", help='例: "AC (max 812 ms / TL 2000 ms)"')
    p.add_argument("--date", help="既定は今日")
    p.set_defaults(func=cmd_stamp)

    p = sub.add_parser("check", help="記録が古くなっていないか調べる")
    p.add_argument("--strict", action="store_true", help="OK でないものがあれば exit 1")
    p.add_argument("--github", action="store_true", help="GitHub Actions の注釈を出力する")
    p.set_defaults(func=cmd_check)

    p = sub.add_parser("index", help="タグごとの一覧 (Markdown) を出力する")
    p.add_argument("-o", "--output")
    p.set_defaults(func=cmd_index)

    args = ap.parse_args()
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main())
