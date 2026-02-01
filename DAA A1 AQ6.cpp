#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cfloat>
#include <iomanip>

using namespace std;

struct Point {
    double x, y;
};

double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) +
                (a.y - b.y) * (a.y - b.y));
}

double bruteForce(vector<Point>& pts, int l, int r) {
    double minDist = DBL_MAX;
    for (int i = l; i <= r; i++) {
        for (int j = i + 1; j <= r; j++) {
            minDist = min(minDist, distance(pts[i], pts[j]));
        }
    }
    return minDist;
}

double stripClosest(vector<Point>& strip, double d) {
    sort(strip.begin(), strip.end(),
         [](Point a, Point b) { return a.y < b.y; });

    double minDist = d;
    int n = strip.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n && (strip[j].y - strip[i].y) < minDist; j++) {
            minDist = min(minDist, distance(strip[i], strip[j]));
        }
    }
    return minDist;
}

double closestUtil(vector<Point>& pts, int l, int r) {
    if (r - l <= 3)
        return bruteForce(pts, l, r);

    int mid = (l + r) / 2;
    Point midPoint = pts[mid];

    double dl = closestUtil(pts, l, mid);
    double dr = closestUtil(pts, mid + 1, r);

    double d = min(dl, dr);

    vector<Point> strip;
    for (int i = l; i <= r; i++) {
        if (abs(pts[i].x - midPoint.x) < d)
            strip.push_back(pts[i]);
    }

    return min(d, stripClosest(strip, d));
}

double closestPair(vector<Point>& pts) {
    sort(pts.begin(), pts.end(),
         [](Point a, Point b) { return a.x < b.x; });

    return closestUtil(pts, 0, pts.size() - 1);
}

int main() {
    vector<Point> pts = {
        {9,3}, {2,6}, {15,3}, {5,1},
        {1,2}, {12,4}, {7,2}, {4,7},
        {16,5}, {3,3}, {10,5}, {6,4},
        {14,6}, {8,6}, {11,1}, {13,2}
    };

    cout << fixed << setprecision(4);
    cout << "Minimum distance = " << closestPair(pts);

    return 0;
}
