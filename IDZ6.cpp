#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

struct P {
    double x, y;
    P(double x = 0, double y = 0) : x(x), y(y) {}
};

double dis(const P& p1, const P& p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

int ori(const P& p, const P& q, const P& r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0.0) return 0;
    return (val > 0) ? 1 : 2;
}

bool o(const P& p, const P& q, const P& r) {
    return (q.x <= max(p.x, r.x)) && (q.x >= min(p.x, r.x)) &&
        (q.y <= max(p.y, r.y)) && (q.y >= min(p.y, r.y));
}

bool d(const P& p1, const P& q1, const P& p2, const P& q2) {
    int o1 = ori(p1, q1, p2);
    int o2 = ori(p1, q1, q2);
    int o3 = ori(p2, q2, p1);
    int o4 = ori(p2, q2, q1);

    if (o1 != o2 && o3 != o4)
        return true;

    if (o1 == 0 && o(p1, p2, q1)) return true;
    if (o2 == 0 && o(p1, q2, q1)) return true;
    if (o3 == 0 && o(p2, p1, q2)) return true;
    if (o4 == 0 && o(p2, q1, q2)) return true;

    return false;
}

int main() {
    setlocale(LC_ALL, "Russian");
    double mx, my, nx, ny, ax, ay, bx, by;

    cout << "Введите координаты точки M (x y): ";
    cin >> mx >> my;
    cout << "Введите координаты точки N (x y): ";
    cin >> nx >> ny;
    cout << "Введите координаты точки A (x y): ";
    cin >> ax >> ay;
    cout << "Введите координаты точки B (x y): ";
    cin >> bx >> by;

    P M(mx, my), N(nx, ny), A(ax, ay), B(bx, by);

    bool blocked = d(M, N, A, B);

    if (!blocked) {
        double direct = dis(M, N);
        cout << "\nПрямой путь не пересекает отрезок AB." << endl;
        cout << "Кратчайший путь: " << direct << endl;
    }
    else {
        double viaA = dis(M, A) + dis(A, N);
        double viaB = dis(M, B) + dis(B, N);
        double shortest = min(viaA, viaB);

        cout << "\nПрямой путь пересекает отрезок AB " << endl;
        cout << "Путь через A: " << viaA << endl;
        cout << "Путь через B: " << viaB << endl;
        cout << "Кратчайший допустимый путь: " << shortest << endl;
    }

    return 0;
}