#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    vector<pair<int,int>> v;
    for (int i = 0; i < n; i++) {
        v.push_back({A[i], i});
    }


    sort(v.begin(), v.end(), greater<>());

    long long specialty = 0;
    int processedGreater = 0;

    int i = 0;
    while (i < n) {
        int j = i;

        
        while (j < n && v[j].first == v[i].first)
            j++;

        
        for (int t = i; t < j; t++) {
            if (processedGreater >= k) {
                specialty += v[t].first;
            }
        }

        
        processedGreater += (j - i);
        i = j;
    }

    cout << specialty;
    return 0;
}
