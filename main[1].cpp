#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

struct Xona {
    int raqam;
    int narx;
    string mehmon;
};

struct ChiqishSignali {};

string boshJoyniOlibTashla(const string& s) {
    size_t bosh = s.find_first_not_of(" \t\r\n");
    if (bosh == string::npos) return "";
    size_t oxir = s.find_last_not_of(" \t\r\n");
    return s.substr(bosh, oxir - bosh + 1);
}

string qatorOlish() {
    string qator;
    if (!getline(cin, qator)) {
        throw ChiqishSignali();
    }
    return boshJoyniOlibTashla(qator);
}

int sonOlish() {
    string qator = qatorOlish();
    if (qator.empty()) {
        throw runtime_error("Son kiriting!");
    }
    size_t pos = 0;
    int son = 0;
    try {
        son = stoi(qator, &pos);
    } catch (...) {
        throw runtime_error("Son kiriting!");
    }
    if (pos != qator.size()) {
        throw runtime_error("Son kiriting!");
    }
    return son;
}

int oraliqdaSonOlish(int minVal, int maxVal) {
    int son = sonOlish();
    if (son < minVal || son > maxVal) {
        throw runtime_error("Son " + to_string(minVal) + " dan " + to_string(maxVal) + " gacha bo'lishi kerak!");
    }
    return son;
}

void royxat(const vector<Xona>& xonalar) {
    for (size_t i = 0; i < xonalar.size(); i++) {
        cout << "Xona " << xonalar[i].raqam << " | " << xonalar[i].narx << " so'm/kecha | ";
        if (xonalar[i].mehmon.empty()) {
            cout << "BO'SH\n";
        } else {
            cout << "Band: " << xonalar[i].mehmon << "\n";
        }
    }
}

void band(vector<Xona>& xonalar) {
    cout << "Xona raqami (101-108):\n";
    int raqam = sonOlish();
    if (raqam < 101 || raqam > 108) {
        throw runtime_error("Bunday xona yo'q!");
    }

    cout << "Mehmon ismi:\n";
    string mehmon = qatorOlish();

    int idx = raqam - 101;
    if (!xonalar[idx].mehmon.empty()) {
        throw runtime_error("Bu xona allaqachon band!");
    }
    if (mehmon.empty()) {
        throw runtime_error("Mehmon ismini kiriting!");
    }

    xonalar[idx].mehmon = mehmon;
    cout << "Xona band qilindi.\n";
}

void bosh(vector<Xona>& xonalar) {
    cout << "Xona raqami (101-108):\n";
    int raqam = sonOlish();
    if (raqam < 101 || raqam > 108) {
        throw runtime_error("Bunday xona yo'q!");
    }

    int idx = raqam - 101;
    if (xonalar[idx].mehmon.empty()) {
        throw runtime_error("Bu xona zaten bo'sh!");
    }

    xonalar[idx].mehmon = "";
    cout << "Xona bo'shatildi.\n";
}

void daromad(const vector<Xona>& xonalar) {
    int bandSoni = 0;
    int jamiDaromad = 0;

    for (size_t i = 0; i < xonalar.size(); i++) {
        if (!xonalar[i].mehmon.empty()) {
            bandSoni++;
            jamiDaromad += xonalar[i].narx;
        }
    }

    cout << "Band xonalar: " << bandSoni << "/8\n";
    cout << "Bir kecha daromadi: " << jamiDaromad << " so'm\n";
}

void menyuChiqar() {
    cout << "\n--- Mehmonxona boshqaruvi ---\n";
    cout << "1. Xonalar ro'yxati\n";
    cout << "2. Band qilish\n";
    cout << "3. Bo'shatish\n";
    cout << "4. Bir kecha daromadi\n";
    cout << "0. Chiqish\n";
    cout << "Tanlang:\n";
}

int main() {
    vector<Xona> xonalar(8);
    for (int i = 0; i < 8; i++) {
        xonalar[i].raqam = 101 + i;
        xonalar[i].narx = (i < 4) ? 200000 : 350000;
        xonalar[i].mehmon = "";
    }

    while (true) {
        try {
            menyuChiqar();
            int tanlov = oraliqdaSonOlish(0, 4);

            if (tanlov == 0) {
                break;
            } else if (tanlov == 1) {
                royxat(xonalar);
            } else if (tanlov == 2) {
                band(xonalar);
            } else if (tanlov == 3) {
                bosh(xonalar);
            } else if (tanlov == 4) {
                daromad(xonalar);
            }
        } catch (const ChiqishSignali&) {
            break;
        } catch (const exception& e) {
            cout << "Xato: " << e.what() << "\n";
        }
    }

    return 0;
}
