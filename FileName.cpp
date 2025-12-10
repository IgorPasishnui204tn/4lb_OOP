#include <iostream>
#include <string>
using namespace std;

class Goods {
private:
    string name;
    string date;
    double price;
    int count;
    int invoice;

public:
    Goods() {
        name = "";
        date = "";
        price = 0.0;
        count = 0;
        invoice = 0;
        cout << "Конструктор за замовчуванням" << endl;
    }

    Goods(string n, string d, double p, int c, int inv) {
        name = n;
        date = d;
        price = p;
        count = c;
        invoice = inv;
        cout << "Конструктор з параметрами" << endl;
    }

    Goods(const Goods& other) {
        name = other.name;
        date = other.date;
        price = other.price;
        count = other.count;
        invoice = other.invoice;
        cout << "Конструктор копiювання" << endl;
    }

    ~Goods() {
        cout << "Деструктор викликано" << endl;
    }

    double cost() const {
        return price * count;
    }

    // --- ОПЕРАТОРИ ---

    // 1. Збільшення кількості товару
    Goods operator+(int value) const {
        Goods temp(*this);
        temp.count += value;
        return temp;
    }

    // 2. Зменшення кількості товару
    Goods operator-(int value) const {
        Goods temp(*this);
        if (temp.count >= value)
            temp.count -= value;
        return temp;
    }

    // 3. Порівняння товарів (за назвою та ціною)
    bool operator==(const Goods& g) const {
        return name == g.name && price == g.price;
    }

    // 4. Виведення у потік
    friend ostream& operator<<(ostream& out, const Goods& g) {
        out << "Goods(" << g.name << ", " << g.date
            << ", " << g.price << ", "
            << g.count << ", " << g.invoice
            << ", total=" << g.cost() << ")";
        return out;
    }

    // 5. Введення у потік
    friend istream& operator>>(istream& in, Goods& g) {
        in >> g.name >> g.date >> g.price >> g.count >> g.invoice;
        return in;
    }
};


int main() {
    setlocale(LC_ALL, "ukr");

    cout << "\n=== Створюємо g1 ===\n";
    Goods g1("TV", "2025-01-01", 12000, 3, 15);

    cout << "\n=== Створюємо g2 ===\n";
    Goods g2("TV", "2025-01-01", 12000, 1, 15);

    cout << "\nВиведення g1:\n" << g1 << endl;

    cout << "\nЗбiльшуємо кількість g1 на 5 через оператор +\n";
    g1 = g1 + 5;
    cout << g1 << endl;

    cout << "\nЗменшуємо кількість g1 на 2 через оператор -\n";
    g1 = g1 - 2;
    cout << g1 << endl;

    cout << "\nПорiвнюємо g1 та g2 через == :\n";
    if (g1 == g2)
        cout << "g1 i g2 однаковi (назва i цiна збiгаються)\n";
    else
        cout << "g1 i g2 рiзнi\n";

    cout << "\n=== Введення нового товару g3 через >> ===\n";
    Goods g3;
    cout << "Введiть назва дата ціна кількість накладна:\n";
    cin >> g3;

    cout << "\nВведений товар:\n" << g3 << endl;

    cout << "\n=== Кiнець ЛР4 ===\n";
    return 0;
}
