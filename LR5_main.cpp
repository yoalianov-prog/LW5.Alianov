#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// Оголошення функцій
int inputMenu();
int inputInt(const char *msg, int lo, int hi);
double inputDouble(const char *msg, double lo, double hi);
bool inFigure(double x, double y, double r1, double r2, double a);
void task1(); // завдання 1: кількість точок у фігурі
void task2(); // завдання 2: сума ряду
void task3(); // завдання 3: дослідження ряду на збіжність

int main()
{
    int menu;

    do // повторювати меню, поки не введено -1
    {
        cout << "Laboratory work 5" << endl;
        cout << "1 - Task 1 (points in figure)" << endl;
        cout << "2 - Task 2 (sum of series)" << endl;
        cout << "3 - Task 3 (series convergence)" << endl;
        cout << "-1 - Exit" << endl;
        menu = inputMenu();

        // Вибір завдання
        switch (menu)
        {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case -1: cout << "Exit ..." << endl; break;
        default: cout << "Wrong task!" << endl;
        }
        cout << endl;
    } while (menu != -1);
    return 0;
}

// Введення номера завдання
int inputMenu()
{
    int m;

    cout << "Task number: ";
    cin >> m;
    if (!cin)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    return m;
}

// Введення цілого числа від lo до hi
int inputInt(const char *msg, int lo, int hi)
{
    int v;
    bool ok;

    do
    {
        cout << msg;
        cin >> v;
        if (!cin)
        {
            cin.clear();
            cin.ignore(10000, '\n');
            ok = false;
        }
        else
            ok = (v >= lo && v <= hi);
        if (!ok)
            cout << "Wrong value! Enter an integer from " << lo << " to " << hi << endl;
    } while (!ok);
    return v;
}

// Введення дійсного числа від lo до hi
double inputDouble(const char *msg, double lo, double hi)
{
    double v;
    bool ok;

    do
    {
        cout << msg;
        cin >> v;
        if (!cin)
        {
            cin.clear();
            cin.ignore(10000, '\n');
            ok = false;
        }
        else
            ok = (v >= lo && v <= hi);
        if (!ok)
            cout << "Wrong value! Enter a number from " << lo << " to " << hi << endl;
    } while (!ok);
    return v;
}

// Варіант 6: чи потрапляє точка у фігуру (коло r2 без двох кіл r1)
bool inFigure(double x, double y, double r1, double r2, double a)
{
    double c = a / sqrt(2.0);

    if (x * x + y * y > r2 * r2)
        return false;
    if ((x + c) * (x + c) + (y - c) * (y - c) <= r1 * r1)
        return false;
    if ((x - c) * (x - c) + (y + c) * (y + c) <= r1 * r1)
        return false;
    return true;
}

void task1()
{
    double r1, r2, a, x, y;
    int n, count = 0;

    cout << "Task 1. r1 - small circles, r2 - big circle, a - distance to centers" << endl;
    r1 = inputDouble("r1 = ", 0.1, 100);
    r2 = inputDouble("r2 = ", 0.1, 100);
    a = inputDouble("a = ", 0, 100);
    if (a + r1 > r2)
    {
        cout << "Wrong data! Small circles must be inside the big one (a + r1 <= r2)." << endl;
        return;
    }
    n = inputInt("n (number of points) = ", 1, 100);

    for (int i = 1; i <= n; i++) // цикл по точках
    {
        cout << "Point " << i << ":" << endl;
        x = inputDouble("  x = ", -100, 100);
        y = inputDouble("  y = ", -100, 100);
        if (inFigure(x, y, r1, r2, a))
            count++;
    }
    cout << "Points in figure: " << count << endl;
}

// Варіант 13: сума (x^k + 1) / (k - 1)!
void task2()
{
    double x, xk = 1, fact = 1, u, sum = 0; // xk = x^k, fact = (k-1)!
    int n;

    cout << defaultfloat << setprecision(10);
    cout << "Task 2. S = sum of (x^k + 1) / (k-1)!, k = 1..n" << endl;
    x = inputDouble("x = ", -100, 100);
    n = inputInt("n = ", 1, 100);

    for (int k = 1; k <= n; k++) // цикл по k
    {
        xk = xk * x;
        if (k > 1)
            fact = fact * (k - 1);
        u = (xk + 1) / fact;
        sum = sum + u;
        if (k % 4 == 0) // кожен 4-й елемент
            cout << "u(" << k << ") = " << u << endl;
    }
    cout << "Sum = " << sum << endl;
}

// Варіант 12: ряд n! * e^n / n^sqrt(n)
void task3()
{
    const double eps = 1e-5; // мала величина для збіжного ряду
    const double g = 1e5;    // велика величина для розбіжного ряду
    int n = 1;
    double fact = 1, u, sum;

    cout << fixed << setprecision(15);
    cout << "Task 3. u(n) = n! * e^n / n^sqrt(n)" << endl;
    u = exp(1.0);
    sum = u;
    cout << "n = " << n << ", u = " << u << ", sum = " << sum << endl;

    while (fabs(u) >= eps && fabs(u) <= g) // цикл з передумовою
    {
        n++;
        fact = fact * n;
        u = fact * exp((double)n) / pow((double)n, sqrt((double)n));
        sum = sum + u;
        cout << "n = " << n << ", u = " << u << ", sum = " << sum << endl;
    }

    if (fabs(u) > g)
        cout << "Series diverges: |u| > g (g = 100000)" << endl;
    else
        cout << "Series converges: |u| < eps, sum = " << sum << endl;
}
