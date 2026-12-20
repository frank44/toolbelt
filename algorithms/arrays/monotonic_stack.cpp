#include <bits/stdc++.h>
using namespace std;

/*
    Monotonic stack: index of the nearest strictly smaller / greater element, O(n)

    prevSmaller(a)[i] = closest j < i with a[j] < a[i], or -1
    nextSmaller(a)[i] = closest j > i with a[j] < a[i], or n
    prevGreater(a)[i] = closest j < i with a[j] > a[i], or -1
    nextGreater(a)[i] = closest j > i with a[j] > a[i], or n
*/
vector<int> prevSmaller(vector<int>& a) {
    int n = a.size();
    vector<int> res(n);
    vector<int> stk;
    for (int i = 0; i < n; i++) {
        while (!stk.empty() && a[stk.back()] >= a[i]) {
            stk.pop_back();
        }
        res[i] = stk.empty() ? -1 : stk.back();
        stk.push_back(i);
    }
    return res;
}

vector<int> nextSmaller(vector<int>& a) {
    int n = a.size();
    vector<int> res(n);
    vector<int> stk;
    for (int i = n - 1; i >= 0; i--) {
        while (!stk.empty() && a[stk.back()] >= a[i]) {
            stk.pop_back();
        }
        res[i] = stk.empty() ? n : stk.back();
        stk.push_back(i);
    }
    return res;
}

vector<int> prevGreater(vector<int>& a) {
    int n = a.size();
    vector<int> res(n);
    vector<int> stk;
    for (int i = 0; i < n; i++) {
        while (!stk.empty() && a[stk.back()] <= a[i]) {
            stk.pop_back();
        }
        res[i] = stk.empty() ? -1 : stk.back();
        stk.push_back(i);
    }
    return res;
}

vector<int> nextGreater(vector<int>& a) {
    int n = a.size();
    vector<int> res(n);
    vector<int> stk;
    for (int i = n - 1; i >= 0; i--) {
        while (!stk.empty() && a[stk.back()] <= a[i]) {
            stk.pop_back();
        }
        res[i] = stk.empty() ? n : stk.back();
        stk.push_back(i);
    }
    return res;
}
