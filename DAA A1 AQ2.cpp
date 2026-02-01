#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxGoodSubsequence(vector<int>& A, int N) {
    sort(A.begin(), A.end());

    int l = 0;
    int ans = 0;

    for (int r = 0; r < N; r++) {
        while (A[r] - A[l] > 10) {
            l++;
        }
        ans = max(ans, r - l + 1);
    }

    return ans;
}

int main() {
    int N;
    cin >> N;

    vector<int> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }

    cout << maxGoodSubsequence(A, N);
    return 0;
}
