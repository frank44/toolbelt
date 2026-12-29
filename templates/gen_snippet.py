#!/usr/bin/env python3
# Regenerates the VS Code snippets: "cf" from base_template.cpp, plus the "stress" and "parity" function stubs below.
# Run this whenever you edit base_template.cpp to keep the snippet in sync:
#
#     python3 templates/gen_snippet.py
#
# Writes to ~/Library/Application Support/Code/User/snippets/cpp.json (macOS VS Code).
# Then type "cf" + Tab in any .cpp file to expand the template, or "stress" / "parity" + Tab above main
# for the functions `run X.cpp stress` and `run X.cpp parity` need.

import json, os

HERE = os.path.dirname(os.path.abspath(__file__))
src = os.path.join(HERE, "base_template.cpp")
out = os.path.expanduser("~/Library/Application Support/Code/User/snippets/cpp.json")

with open(src) as f:
    lines = f.read().split("\n")
while lines and lines[-1] == "":
    lines.pop()

# In snippet bodies, '\' and '$' are special and must be escaped so they
# render literally. (JSON-level escaping of '"' and '\' is handled by json.dumps.)
def esc(line):
    return line.replace("\\", "\\\\").replace("$", "\\$")

body = [esc(l) for l in lines]

# Drop the final cursor ($0) into the empty solve() body.
for i, l in enumerate(body):
    if l.strip() == "void solve() {" and i + 1 < len(body) and body[i + 1].strip() == "":
        body[i + 1] = "    $0"
        break

# Working examples for "print the sum of n numbers": overwrite them with the real problem.
STRESS = r"""
void genStressTest() {      // one max-size case, exactly what solve() reads
    int n = 200000;
    cout << n << "\n";
    for (int i=0; i<n; i++) {
        cout << rand(1, 1000000000) << " ";
    }
}
""".strip().split("\n")

PARITY = r"""
void genParityTests() {     // one small random case per call, exactly what solve() reads
    int n = rand(1, 6);
    cout << n << "\n";
    for (int i=0; i<n; i++) {
        cout << rand(0, 9) << " ";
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
""".strip().split("\n")

snippet = {
    "competitive programming base template": {
        "prefix": "cf",
        "body": body,
        "description": "Base C++ template (debug macros + single-test main)",
    },
    "stress test function": {
        "prefix": "stress",
        "body": [esc(l) for l in STRESS],
        "description": "Generator for `run X.cpp stress`",
    },
    "parity test functions": {
        "prefix": "parity",
        "body": [esc(l) for l in PARITY],
        "description": "Generator + brute force for `run X.cpp parity`",
    },
}

with open(out, "w") as f:
    f.write(json.dumps(snippet, indent=4) + "\n")
print("wrote:", out)
