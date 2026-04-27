#include <iostream>
#include <cassert>
using namespace std;
class Fraction {
private:
    int _numerator;
    int _denominator;
public:
    Fraction(int num, int den) {
        _numerator = num;
        _denominator = (den == 0) ? 1 : den;
        Simplify();
    }
    void Simplify() {
        int n = (_numerator < 0) ? -_numerator : _numerator;
        int d = (_denominator < 0) ? -_denominator : _denominator;
        int limit = (n < d) ? n : d;
        for (int i = limit; i >= 2; i--) {
            if (_numerator % i == 0 && _denominator % i == 0) {
                _numerator /= i;
                _denominator /= i;
            }
        }
    }
    Fraction Multiply(const Fraction& other) {
        return Fraction(_numerator * other._numerator, _denominator * other._denominator);
    }
    Fraction Add(const Fraction& other) {
        int n = (_numerator * other._denominator) + (_denominator * other._numerator);
        int d = _denominator * other._denominator;
        return Fraction(n, d);
    }
    Fraction Minus(const Fraction& other) {
        int n = (_numerator * other._denominator) - (_denominator * other._numerator);
        int d = _denominator * other._denominator;
        return Fraction(n, d);
    }
    Fraction Divide(const Fraction& other) {
        int n = _numerator * other._denominator;
        int d = _denominator * other._numerator;
        return Fraction(n, d);
    }
    void Print() { cout << _numerator << "/" << _denominator << endl; }
};

class Point {
private:
    int _x;
    int _y;
public:
    Point() {
        _x = 0;
        _y = 0;
    }
    Point(int x, int y) {
        _x = x;
        _y = y;
    }
    int getX() { return _x; }
    int getY() { return _y; }
    void setX(int x) { _x = x; }
    void setY(int y) { _y = y; }
    void print() { cout << "Point(" << _x << ", " << _y << ")" << endl; }
};

class Counter {
private:
    int _min;
    int _max;
    int _currentValue;
public:
    Counter(int min, int max) {
        assert(min < max && "Min maxdan kicik olmalidir!");
        _min = min;
        _max = max;
        _currentValue = min;
    }
    void increment() {
        if (_currentValue >= _max) _currentValue = _min;
        else _currentValue++;
    }
    void decrement() {
        if (_currentValue <= _min) _currentValue = _max;
        else _currentValue--;
    }
    int getCurrent() { return _currentValue; }
};

int main() {
    Counter c(1, 10);
    c.increment();
    c.increment();
    c.decrement();
    cout << "Counter: " << c.getCurrent() << endl;
    Point p(3, 7);
    p.setX(9);
    p.print();
    Fraction f1(3, 6);
    Fraction f2(1, 4);
    cout << "3/6 + 1/4 = ";
    f1.Add(f2).Print();

    cout << "3/6 - 1/4 = ";
    f1.Minus(f2).Print();

    cout << "3/6 * 1/4 = ";
    f1.Multiply(f2).Print();

    cout << "3/6 / 1/4 = ";
    f1.Divide(f2).Print();

    return 0;
}