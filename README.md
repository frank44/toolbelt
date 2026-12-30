# 🧰 toolbelt

Personal competitive programming kit: a fast local C++ test runner, a contest template with a VS Code snippet, and a library of prewritten algorithms and data structures.

## 🗂️ Layout

```
test_runner.py            # compile + run a solution against sample cases; parity and stress tests
harness.h                 # the loop, timing and I/O capture behind parity / stress (never included by hand)
cc_listen.py              # Competitive Companion listener: one click -> problem folder with samples
cc_manual.py              # same folders by hand for unsupported judges: new (scaffold), grab (samples from clipboard)
templates/
  base_template.cpp       # contest template (single-test main, includes debug.h under LOCAL)
  debug.h                 # debug()/trace() macros; local only, judges never see it
  gen_snippet.py          # writes the VS Code snippets: cf (the template), stress, parity
algorithms/               # DP, graph theory, math, arrays
data_structures/          # Fenwick tree, sparse tables, trie, union-find, LCA, ...
setup/                    # new-machine setup: shell aliases, VS Code keybindings, setup.sh
```

## 💻 New machine

```bash
git clone https://github.com/frank44/toolbelt.git ~/Documents/programming/toolbelt
~/Documents/programming/toolbelt/setup/setup.sh
```

The script is safe to re-run. It installs GCC and Python through Homebrew if missing, makes `~/.zshrc` source [setup/aliases.zsh](setup/aliases.zsh) (`run`, `listen`, `new`, `grab`, `cc`, `chk`, `judge`, `g++23`), installs the VS Code keybindings from [setup/keybindings.json](setup/keybindings.json) (`Cmd+'` runs the active file, `Cmd+Enter` runs it in compare mode) and regenerates the snippets (`cf`, `stress`, `parity`). It then lists the two manual steps: VS Code's `code` shell command and the Competitive Companion extension. If Homebrew's GCC is newer than the `CPP_COMPILER` at the top of `test_runner.py`, the script says so; update that line.

## 📥 Fetching problems

Install the [Competitive Companion](https://github.com/jmerle/competitive-companion) browser extension, then leave this running during a contest:

```bash
python3 cc_listen.py
```

Click the extension icon on a problem page (or a contest page to grab every problem at once). Each problem becomes a folder under `~/Documents/programming/contest/`, with the solution named after the problem:

```
~/Documents/programming/contest/cf_round_987_div_2/A/A.cpp        # base_template.cpp + a header comment: name, URL, time/memory limit
                                           input.txt    # sample inputs, ~~~ separated
                                           output.txt   # expected outputs, ~~~ separated
~/Documents/programming/contest/ac_beginner_contest_380/C/C.cpp
~/Documents/programming/contest/usaco_2024_december_contest_gold/1_cow_trip/1_cow_trip.cpp
```

Judges that don't letter their problems (CodeChef) get letters when you click the contest page: `cc_start269b/A_anonymous_badges/A_anonymous_badges.cpp`, `B_faster/`, ... in the order the page lists them at that moment. The letters stay put afterwards, even though CodeChef re-sorts its page by solve count, so click the contest at the start. A problem clicked on its own has no known position and gets no letter until you click the whole contest, which renames its folder and solution (your code stays). In the other order, the problem keeps the letter it already has.

VS Code works one contest per window: every click points the current window at that problem's contest folder, so parsing a different contest switches the window to it, and the solution opens as a tab. Each contest folder gets a `.vscode/tasks.json` with two tasks on the active file: the default test task (`Run Test Task`) runs compare mode, the default build task (`Cmd+Shift+B`) runs with debug output. A folder that already exists is left alone, so hand-added cases survive a re-parse; delete it to fetch fresh samples. Port, root folder and the editor command are at the top of [cc_listen.py](cc_listen.py).

Only one contest is active at a time. A click on a different contest moves the previous one into `~/Documents/programming/contest/archive/`; if the clicked contest is already in the archive (upsolving), it is moved back instead of created again. The symlink `~/Documents/programming/contest/_current` always points at the active contest, so the submit dialog always starts from `_current/A/A.cpp` (pin it in the Finder sidebar once). Only folders the listener or `new` created (they have a `.vscode/tasks.json`) are archived.

### 🩹 Judges Competitive Companion can't parse

On an unsupported site (CALICO, one-off university judges, PDF statements) the extension fails in the browser and nothing reaches the listener. [cc_manual.py](cc_manual.py) builds the same folders by hand:

```bash
new calico_fall_26 {A..H}   # same layout, tasks.json and VS Code window as a click; empty samples
grab A                      # copy the sample input, then the sample output: appended to A/ as a case
grab A 3                    # three samples (six copies); bare `grab` uses the current folder
```

`grab` watches the clipboard, so the terminal never needs focus: stay on the statement and `Cmd+C` twice per sample. It exits after its last copy, so copying your solution later is never taken for a sample. Run it again to add another case.

## 🚀 Test runner

Sample cases live in `input.txt` next to the solution (separate multiple cases with a `~~~` line); `cc_listen.py` writes them for you, or add your own. Then, from any directory:

```bash
python3 test_runner.py A.cpp
```

- 🎯 **One case only**: `python3 test_runner.py A.cpp 2`
- ✅ **Compare mode**: append `c` to diff against `output.txt`, mismatches highlighted:

```bash
python3 test_runner.py A.cpp c
```

- ⚖️ **Judge check** (shell alias): `judge A.cpp` compile-checks with the judge's standard (`JUDGE_STD` in [setup/aliases.zsh](setup/aliases.zsh), C++17 by default) and without `LOCAL`, so C++20/23 features fail here instead of on the judge

Under the hood 🔧:
- Compiles with sanitizers + `_GLIBCXX_DEBUG`, so out-of-bounds and UB **fail a test** instead of passing silently
- Caches a precompiled header for fast incremental compiles
- Defines `LOCAL` to enable the template's `debug(...)`/`trace(...)` macros — except in compare mode, which builds without it so the output diff sees exactly what the judge will
- Times each case and cleans up binaries afterward

Compiler and flags are configured at the top of [test_runner.py](test_runner.py).

## 🔬 Parity & stress tests

Two checks beyond the samples. Each needs a function or two above `main` in the solution file; `solve()` and the template stay as they are, and the extra functions can stay in when you submit (nothing calls them).

| Command | Question | You write | Snippet |
|---|---|---|---|
| `run A.cpp parity` | Is it correct? | `genParityTests()`, `solveBrute()` | `parity` + Tab |
| `run A.cpp stress` | Is it fast enough? | `genStressTest()` | `stress` + Tab |

The snippets expand to a working example for "print the sum of `n` numbers"; overwrite it with the real problem:

```cpp
void genStressTest() {      // one max-size case, exactly what solve() reads
    int n = 200000;
    cout << n << "\n";
    for (int i=0; i<n; i++) {
        cout << rng(1, 1000000000) << " ";
    }
}

void genParityTests() {     // one small random case per call, exactly what solve() reads
    int n = rng(1, 6);
    cout << n << "\n";
    for (int i=0; i<n; i++) {
        cout << rng(0, 9) << " ";
    }
}

void solveBrute() {         // same input and output as solve(), but slow and obvious
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) {
        cin >> x;
    }

    i64 sum = 0;
    for (int x : a) {
        sum += x;
    }
    cout << sum << "\n";
}
```

A generator prints **one** test case, exactly what one call to `solve()` reads: leave out the `numTests` line.

**`parity`** runs `solve()` and `solveBrute()` on 5000 generated cases and compares what they print, ignoring trailing whitespace. If any differ, it shows the shortest failing input (this one is from a problem that reads `n`, `K` and `n` numbers):

```
Parity Test ERROR: 2430 OF 5000 CASES DO NOT MATCH! (Execution Time: 0.7612 seconds)
  Shortest failing input:
3 3
2 6 7

  Output:
>   11     (Expected: 5)
```

- 🎲 **Seed**: the same 5000 cases run every time, so a fix is checked on the case that failed. Add a number for a different set: `run A.cpp parity 7`. This relies on generators using the template's `rng(a, b)` or its engine `mt`, not the standard `rand()`.
- 💥 **Crash**: prints the input that caused it.
- 🔢 Keep the numbers small, so cases collide a lot and are easy to work by hand.
- ⚠️ Problems that accept several answers don't fit: the two outputs have to match.

**`stress`** times `solve()` on the one big case with a judge-like build, then reruns it with sanitizers, which catches the overflow that small parity cases never reach. Use the limits from the statement.

```
Stress Test Output (Execution Time: 0.0104 seconds):
65535
No overflow, out-of-bounds or other runtime errors
```

`Expected` is what `solveBrute()` printed. Both commands stop with `Bad generator` if the generator prints nothing or less than the code reads, and kill a run after 20s. Globals carry over between cases, so reset them in `solve()`, as with multiple test cases.

How it works: `test_runner.py` compiles a temporary file that includes your solution with its `main` renamed, then [harness.h](harness.h), which has its own `main`. The harness points `cin` and `cout` at strings while your functions run.

## 📝 Template & snippet

Type `cf` + Tab in any `.cpp` file to expand [base_template.cpp](templates/base_template.cpp): `i64`/`i128`/`u32`/`u64`, `ckmin`/`ckmax`, `rng(a, b)` (uniform in `[a, b]`, negatives included; the engine is `mt`, as in `shuffle(v.begin(), v.end(), mt)`), single-test `main` (uncomment one line for multitest; a debug run warns `unread input` if you forget), and the debug macros below. The macros live in [debug.h](templates/debug.h), which the template includes only under `LOCAL`: `run` puts it on the include path, and a judge never defines `LOCAL`, so the file submits as is.

### 🐛 `debug(...)`

Pretty-prints pairs, tuples, nested containers, and even `__int128`. String literals print as plain text, everything else as `name = value`:

```cpp
debug("phase 2", i, fixed);   // phase 2 i = 4, fixed = {0, 7}
```

`string` values print quoted (`s = ""` vs `s = " "`) and `char`s as `'c'` — non-printable chars print as their int value, so `vector<char>` flags show as `{0, 1, 0}`.

### 🌳 `trace(...)` / `tret(...)` — recursion tracing

Call `trace(args)` on entry. Each call prints its entry as `fn(args)` and closes itself with `└ fn(args)` when it returns — by any path, so multiple `return`s need nothing extra. Add `tret(val)` right before a `return` when you also want the value shown (`└ fn(args) = value`). Any `debug(...)` inside the call is indented to match:

```cpp
int dfs(int u, int d) {
    trace(u, d);
    int sz = 1;
    for (int v : g[u]) {
        sz += dfs(v, d + 1);
        debug("after child", v, sz);
    }
    tret(sz);
    return sz;
}
```
```
dfs(u = 0, d = 0)
│ dfs(u = 1, d = 1)
│ │ dfs(u = 3, d = 2)
│ │ └ dfs(u = 3, d = 2) = 1
│ after child v = 3, sz = 2
│ └ dfs(u = 1, d = 1) = 2
after child v = 1, sz = 3
│ dfs(u = 2, d = 1)
│ └ dfs(u = 2, d = 1) = 1
after child v = 2, sz = 4
└ dfs(u = 0, d = 0) = 4
```

Rules:
- `tret` is optional and is its own statement — it never wraps the return value. Call it on the line before the `return`. Skip it for `void`, pointer returns, or functions with many return sites; the close line still prints.
- `trace_depth(k);` traces only the top `k` call levels (for `fib(40)`-sized trees).
- Lambdas print as `λ` (they have no `__func__` name). Recursive lambdas work fine. `trace()` with no args prints `fn()`.
- Leave the calls in when you submit: without `LOCAL`, `debug`/`trace`/`tret`/`trace_depth` compile to nothing.
- On LeetCode there's no `-DLOCAL` and no `debug.h`: to debug there, paste the contents of [debug.h](templates/debug.h) in place of the `#ifdef LOCAL … #endif` block; put the block back before submitting.
- Compiling by hand with `-DLOCAL` needs `-I ~/Documents/programming/toolbelt/templates`.

After editing the template, regenerate the snippets (never edit `cpp.json` by hand; it is overwritten):

```bash
python3 templates/gen_snippet.py
```

## 📚 Library

`algorithms/` and `data_structures/` are self-contained, copy-paste-ready reference implementations — paste into a solution and adapt on the spot.
