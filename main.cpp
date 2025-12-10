#include <iostream>
#include <cmath>
using namespace std;
class Triangle {
public:
    virtual double sideA() const = 0;
    virtual double sideB() const = 0;
    virtual double sideC() const = 0;
    // Площа за формулою Герона
    double area() const {
        double a = sideA(), b = sideB(), c = sideC();
        double p = (a + b + c) / 2;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }
    // Медіана до сторони a
    double medianToA() const {
        double a = sideA(), b = sideB(), c = sideC();
        return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
    }
    // Медіана до сторони b
    double medianToB() const {
        double a = sideA(), b = sideB(), c = sideC();
        return 0.5 * sqrt(2 * a * a + 2 * c * c - b * b);
    }
    // Медіана до сторони c
    double medianToC() const {
        double a = sideA(), b = sideB(), c = sideC();
        return 0.5 * sqrt(2 * a * a + 2 * b * b - c * c);
    }
    // Середня лінія, паралельна стороні a
    double midlineParallelToA() const {
        return sideA() / 2.0;
    }
    virtual ~Triangle() {}
};
// 1. Реалізація трикутника за трьома вершинами
class TriangleByPoints : public Triangle {
private:
    double x1, y1, x2, y2, x3, y3;
    double dist(double x1, double y1, double x2, double y2) const {
        return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    }
public:
    TriangleByPoints(double X1, double Y1,
        double X2, double Y2,
        double X3, double Y3)
        : x1(X1), y1(Y1), x2(X2), y2(Y2), x3(X3), y3(Y3) {
    }
    double sideA() const override { return dist(x2, y2, x3, y3); }
    double sideB() const override { return dist(x1, y1, x3, y3); }
    double sideC() const override { return dist(x1, y1, x2, y2); }
};
// 1. Реалізація трикутника за трьома сторонами
class TriangleBySides : public Triangle {
protected:
    double a, b, c;
public:
    TriangleBySides(double A, double B, double C) : a(A), b(B), c(C) {}

    double sideA() const override { return a; }
    double sideB() const override { return b; }
    double sideC() const override { return c; }
};
// 2. Конструктор трикутника за трьома медіанами
class TriangleByMedians : public TriangleBySides {
public:
    // m1 — медіана до сторони a
    // m2 — медіана до сторони b
    // m3 — медіана до сторони c
    TriangleByMedians(double m1, double m2, double m3)
        : TriangleBySides(0, 0, 0)
    {
        // Формула зворотна до формули медіани:
        // a = sqrt(2*(m2^2 + m3^2) - m1^2) / 2
        a = sqrt(2 * (m2 * m2 + m3 * m3) - m1 * m1);
        b = sqrt(2 * (m1 * m1 + m3 * m3) - m2 * m2);
        c = sqrt(2 * (m1 * m1 + m2 * m2) - m3 * m3);
    }
};

// 4. Ієрархія прямокутного трикутника
class RightTriangle : public TriangleBySides {
public:
    RightTriangle(double a_, double b_, double c_) :
        TriangleBySides(a_, b_, c_)
    {
    }
    // Радіус вписаного кола: r = (a + b - c) / 2 для прямокутного
    double inradius() const {
        return (a + b - c) / 2.0;
    }
    // Радіус описаного кола: R = c / 2 (гіпотенуза / 2)
    double circumradius() const {
        return c / 2.0;
    }
};
// Демонстрація
int main() {
    TriangleByPoints T1(0, 0, 3, 0, 0, 4);
    cout << Sides by points: 
        << T1.sideA() <<  
        << T1.sideB() <<  
        << T1.sideC() << endl;

    cout << Median to side c:  << T1.medianToC() << endl;
    cout << Midline parallel to side c:  << T1.midlineParallelToA() << endl;

    RightTriangle R(3, 4, 5);
    cout << Inradius:  << R.inradius() << endl;
    cout << Circumradius:  << R.circumradius() << endl;

    return 0;
