#include <iostream>
#include <iomanip>

using namespace std;

void printLong(unsigned int value) {
    int order = sizeof(unsigned int) * 8;
    unsigned int mask = 1 << (order - 1);
    for (int i = 0; i < order; i++) {
        if (value & (mask >> i)) {
            cout << "1";
        }
        else {
            cout << "0";
        }

        if ((i + 1) % 8 == 0 && i != 0) {
            cout << " ";
        }
    }
    cout << endl;
}

unsigned int bitSwapLong(unsigned long value, int numberBit, int count) {
    int totalBits = sizeof(unsigned int) * 8;

    unsigned int result = value;

    if (numberBit <= 0 || (numberBit + count * 2) > totalBits) {
        cout << "Невозможность операции, попробуйте ещё" << '\n';
        r
    }
    else {

        for (int i = 0; i < count; ++i) {
            int bit1Idx = numberBit + (i * 2);
            int bit2Idx = bit1Idx + 1;

            unsigned long bit1 = (value >> bit1Idx) & 1;
            unsigned long bit2 = (value >> bit2Idx) & 1;

            if (bit1 != bit2) {
                unsigned int mask = (1U << bit1Idx) | (1U << bit2Idx);
                value ^= mask;
            }

        }
    }

    return value;
}

float bitSwapFloat(float value, int numberBit, int count) {
    union {
        float f;
        unsigned int u;
    } converter;

    converter.f = value;
    unsigned int mirrored = bitSwapLong(converter.u, numberBit, count);
    converter.u = mirrored;
    return converter.f;
}

int main() {
    setlocale(LC_ALL, "Russian");
    int userChoice;

    union {
        int tool;
        float numbF;
    } intFloatUnion;

    unsigned long ourValue;
    int order = sizeof(unsigned long) * 8;
    int orderFloat = sizeof(float) * 8;
    unsigned int mask;
    int ourValueFloat;
    int numberBit;
    int counter;
    float resultFloat;
    unsigned int resultLong;
    while (true) {
        cout << "\n\nВариант 7: Какое задание хотите решать?\n1. Представление unsigned long\n2. Представление float\n0) Выход\n";
        cin >> userChoice;
        
        if (userChoice == 0) {
            cout << "Работа завершена" << endl;
            break;
        }

        if (userChoice == 1) {
            cout << "\nДвоичное представление в памяти unsigned long\n";

            cout << "\n\nВведите число строго больше 0, которое вы хотите представить в двоичном виде: ";
            cin >> ourValue;

            cout << "\nЧисло " << ourValue << " в двоичном виде памяти будет выглядеть так:\n\n";
            printLong(ourValue);

            cout << "\nТеперь выполним перестановку:\nВведите первый разряд: ";
            cin >> numberBit;

            cout << "\nВведите количество пар: ";
            cin >> counter;

            resultLong = bitSwapLong(ourValue, numberBit, counter);
            cout << "\nРезультат после перестановки:";
            cout << "\nДесятичный вид: " << resultLong;
            cout << "\nДвоичный вид:\n";
            printLong(resultLong);

        }
        if (userChoice == 2) {
            cout << "\nДвоичное представление в памяти float\n";

            cout << "\n\nВведите число, которое вы хотите представить в двоичном виде: ";
            cin >> intFloatUnion.numbF;
            ourValueFloat = intFloatUnion.tool;
            cout << "\nЧисло " << intFloatUnion.numbF << " в двоичном виде будет выглядеть так:\n\n";

            mask = 1 << (orderFloat - 1);

            for (int i(0); i < orderFloat; i++){
                if (ourValueFloat & (mask >> i)) {
                    if (i == 0) {
                        cout << "\033[33m1\033[0m";
                    }
                    else if (i > 0 && i < 9) {
                        cout << "\033[36m1\033[0m";
                    }
                    else {
                        cout << "\033[0m1";
                    }
                }
                else {
                    if (i == 0) {
                        cout << "\033[33m0\033[0m";
                    }
                    else if (i > 0 && i < 9) {
                        cout << "\033[36m0\033[0m";
                    }
                    else {
                        cout << "\033[0m0";
                    }
                }

            }
            cout << "\nТеперь выполним перестановку:\nВведите первый разряд: ";
            cin >> numberBit;

            cout << "\nВведите количество перестановок: ";
            cin >> counter;

            resultFloat = bitSwapLong(intFloatUnion.numbF, numberBit, counter);
            cout << "\nРезультат после перестановки:";
            cout << "\nДесятичный вид: " << setprecision(10) << resultFloat;
            cout << "\nДвоичный вид:\n";

            intFloatUnion.numbF = resultFloat;
            ourValueFloat = intFloatUnion.tool;
            for (int i(0); i < orderFloat; i++)
            {
                if (ourValueFloat & (mask >> i)) {
                    if (i == 0) {
                        cout << "\033[33m1\033[0m";
                    }
                    else if (i > 0 && i < 9) {
                        cout << "\033[36m1\033[0m";
                    }
                    else {
                        cout << "\033[0m1";
                    }
                }
                else {
                    if (i == 0) {
                        cout << "\033[33m0\033[0m";
                    }
                    else if (i > 0 && i < 9) {
                        cout << "\033[36m0\033[0m";
                    }
                    else {
                        cout << "\033[0m0";
                    }
                }

            }
        }
        if (userChoice < 0 || userChoice > 2) {
            cout << "Неправильно набран номер, попытайтесь ещё";
        }
    }
    return 0;
}