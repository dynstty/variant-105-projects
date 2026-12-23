#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
using namespace std;

double contrib, startAge, retireAge, retRate, infl, income, payoutYears;
bool hasIncome, hasPayout;
int years;
double fv, monthly, replRatio, suff;

void oshibka(const char* s) {
    cout << "\nОшибка: " << s << "\n";
    exit(0);
}

double chislo(double a, double b) {
    double x;
    if (!(cin >> x)) oshibka("введено не число");
    if (x < a || x > b) oshibka("число вне допустимого диапазона");
    return x;
}

void raschet() {
    years = (int)round(retireAge - startAge);
    if (years < 1) years = 1;

    if (fabs(retRate - infl) < 1e-9) {
        fv = contrib * years * pow(1.0 + retRate, years - 1);
    } else {
        fv = contrib * (pow(1.0 + retRate, years) - pow(1.0 + infl, years)) / (retRate - infl);
    }

    double m = hasPayout ? payoutYears : 20.0;
    double annualPension = 0;
    if (fabs(retRate) < 1e-9 || retRate <= -1.0 + 1e-9) {
        annualPension = fv / m;
    } else {
        annualPension = fv * retRate / (1.0 - pow(1.0 + retRate, -m));
    }
    monthly = annualPension / 12.0;

    double inc = hasIncome ? income : (contrib * 12.0);
    replRatio = (inc > 1e-9) ? ((monthly * 12.0) / inc * 100.0) : 0.0;
    suff = replRatio / 75.0 * 100.0;
}

int main() {
    system("chcp 65001 > nul");

    cout << "Ежегодный взнос (0.01 - 1000000000): ";
    contrib = chislo(0.01, 1e9);

    cout << "Возраст начала накоплений (18 - 70): ";
    startAge = chislo(18, 70);

    cout << "Возраст выхода на пенсию (55 - 85): ";
    retireAge = chislo(55, 85);
    if (retireAge <= startAge) oshibka("возраст выхода должен быть больше возраста начала");

    cout << "Ожидаемая доходность, доля (от -1 до 5): ";
    retRate = chislo(-1.0, 5.0);

    cout << "Индексация взносов / инфляция, доля (от -0.1 до 2): ";
    infl = chislo(-0.1, 2.0);

    cout << "Указать текущий годовой доход? (1 - да, 0 - нет): ";
    double flag1 = chislo(0, 1);
    if (flag1 != (int)flag1) oshibka("нужно ввести 0 или 1");
    hasIncome = ((int)flag1 == 1);
    if (hasIncome) {
        cout << "Текущий годовой доход (0 - 1000000000000): ";
        income = chislo(0, 1e12);
    }

    cout << "Указать срок выплаты пенсии? (1 - да, 0 - по умолчанию 20 лет): ";
    double flag2 = chislo(0, 1);
    if (flag2 != (int)flag2) oshibka("нужно ввести 0 или 1");
    hasPayout = ((int)flag2 == 1);
    if (hasPayout) {
        cout << "Срок выплаты, лет (1 - 50): ";
        payoutYears = chislo(1, 50);
    }

    raschet();

    cout << fixed << setprecision(0);
    cout << "\nСрок накопления: " << years << " лет\n";
    cout << "Накопленная сумма: " << fv << "\n";
    cout << "Ежемесячная пенсия: " << monthly << "\n";
    cout << setprecision(1);
    cout << "Коэффициент замещения: " << replRatio << "%\n";
    cout << "Достаточность накоплений: " << suff << "%\n";
    cout << "Оценка: " << (suff >= 100.0 ? "достаточно" : "недостаточно") << "\n";
    return 0;
}
