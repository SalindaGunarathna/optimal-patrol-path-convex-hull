#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Point {
    long double x;
    long double y;
};

bool operator<(const Point& a, const Point& b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    return a.y < b.y;
}

bool operator==(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

long double cross(const Point& o, const Point& a, const Point& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

long double distanceBetween(const Point& a, const Point& b) {
    const long double dx = a.x - b.x;
    const long double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

vector<Point> convexHull(vector<Point>& points) {
    sort(points.begin(), points.end());
    points.erase(unique(points.begin(), points.end()), points.end());

    if (points.size() <= 1) {
        return points;
    }

    vector<Point> hull;
    hull.reserve(points.size() * 2);

    for (const Point& point : points) {
        while (hull.size() >= 2 &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], point) <= 0) {
            hull.pop_back();
        }
        hull.push_back(point);
    }

    const size_t lowerSize = hull.size();

    for (size_t i = points.size() - 1; i > 0; --i) {
        const Point& point = points[i - 1];
        while (hull.size() > lowerSize &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], point) <= 0) {
            hull.pop_back();
        }
        hull.push_back(point);
    }

    hull.pop_back();
    return hull;
}

long double computePerimeter(const vector<Point>& hull) {
    if (hull.size() <= 1) {
        return 0.0L;
    }

    long double total = 0.0L;
    for (size_t i = 0; i < hull.size(); ++i) {
        total += distanceBetween(hull[i], hull[(i + 1) % hull.size()]);
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> points;
    points.reserve(static_cast<size_t>(4) * n);

    for (int i = 0; i < n; ++i) {
        long double x1;
        long double y1;
        long double x2;
        long double y2;
        cin >> x1 >> y1 >> x2 >> y2;

        const long double left = min(x1, x2);
        const long double right = max(x1, x2);
        const long double bottom = min(y1, y2);
        const long double top = max(y1, y2);

        points.push_back({left, bottom});
        points.push_back({left, top});
        points.push_back({right, bottom});
        points.push_back({right, top});
    }

    const vector<Point> hull = convexHull(points);
    const long double answer = computePerimeter(hull);

    cout << fixed << setprecision(12) << answer << '\n';

    return 0;
}
