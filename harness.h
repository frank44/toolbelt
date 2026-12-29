// Harness for `run X.cpp parity` (solve vs solveBrute on genParityTests cases) and `run X.cpp stress` (time solve on genStressTest).
// The runner includes X.cpp first (with its main renamed), then this file, and formats what report() sends it.
void report(const vector<string>& fields) {
    for (auto& field : fields) {
        cout << field << '\x1e';
    }
    cout << flush;
    exit(0);
}
bool readFailed = false;     // did the last run read past the end of its input?
string capture_io(auto f, const string& in) {      // run f with cin = in, return what it printed
    istringstream is(in);
    ostringstream os;
    cin.clear();
    auto* oldIn = cin.rdbuf(is.rdbuf());
    auto* oldOut = cout.rdbuf(os.rdbuf());
    f();
    readFailed = cin.fail();        // check now: swapping rdbuf back clears it
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    return os.str();
}
// Judges ignore trailing whitespace, so drop it from every line and from the end.
string trimmed(const string& s) {
    string res, line;
    istringstream is(s);
    while (getline(is, line)) {
        line.erase(line.find_last_not_of(" \r\t") + 1);
        res += line + "\n";
    }
    res.erase(res.find_last_not_of("\n") + 1);
    return res;
}
// Run f on a generated case; stop if it reads more than the generator printed.
string run_case(auto f, const string& in) {
    string out = capture_io(f, in);
    if (readFailed) {
        report({"BADGEN", "the code tried to read more than this case has", in});
    }
    return trimmed(out);
}
string make_case(auto gen) {
    string in = capture_io(gen, "");
    if (trimmed(in).empty()) {
        report({"BADGEN", "it printed nothing", ""});
    }
    return in;
}
int main(int, char** argv) {
    ENGINE.seed(stoull(argv[2]));   // same seed = same cases, so a fix is checked on the case that failed
#ifdef STRESS
    string in = make_case(genStressTest);
    auto start = chrono::steady_clock::now();
    string out = run_case(solve, in);
    report({"TIME", to_string(chrono::duration<double>(chrono::steady_clock::now() - start).count()), out});
#else
    string bestIn, bestGot, bestWant;
    int bad = 0;
    for (int i=1; i<=5000; i++) {
        string in = make_case(genParityTests);
        ofstream(argv[1]) << in;                    // so the runner can show the input if solve() crashes
        string want = run_case(solveBrute, in), got = run_case(solve, in);
        if (got != want && (bad++ == 0 || size(in) < size(bestIn))) {
            bestIn = in, bestGot = got, bestWant = want;
        }
    }
    if (bad) {
        report({"MISMATCH", to_string(bad), bestIn, bestGot, bestWant});
    }
    report({"MATCH"});
#endif
}
