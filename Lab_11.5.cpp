// Lab_11.5.cpp 

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

struct Airplane {
    char type[50];
    int freeSeats;
    double ticketPrice;
};

struct Flight {
    char flightNumber[20];
    char date[15]; 
};

struct FlightRecord {
    Airplane plane;
    Flight flight;
};

void GetValidInt(int& val) {
    while (!(cin >> val)) {
        cin.clear();
        while (cin.get() != '\n') continue;
        cout << "Помилка! Введіть ціле число: ";
    }
}

void GetValidDouble(double& val) {
    while (!(cin >> val)) {
        cin.clear();
        while (cin.get() != '\n') continue;
        cout << "Помилка! Введіть дійсне число: ";
    }
}

void WriteArrayToFile(const char* filename, const FlightRecord* arr, int size) {
    ofstream fout(filename, ios::binary);
    if (!fout) { cerr << "Помилка створення файлу!\n"; return; }

    for (int i = 0; i < size; i++) {
        fout.write((char*)&arr[i], sizeof(FlightRecord));
    }
}

void PrintFile(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) { cerr << "Файл не знайдено або порожній!\n"; return; }

    fin.seekg(0, ios::end);
    if (fin.tellg() == 0) { cout << "Файл порожній!\n"; return; }
    fin.seekg(0, ios::beg);

    int width = 94;
    cout << "\n" << string(width, '=') << "\n";
    cout << "| " << left << setw(4) << "Поз."
        << " | " << left << setw(15) << "Тип літака"
        << " | " << right << setw(12) << "Вільні місця"
        << " | " << right << setw(12) << "Ціна квитка"
        << " | " << left << setw(15) << "Номер рейсу"
        << " | " << left << setw(12) << "Дата польоту" << " |\n";
    cout << string(width, '-') << "\n";

    FlightRecord rec;
    int pos = 0;
    while (fin.read((char*)&rec, sizeof(FlightRecord))) {
        cout << "| " << left << setw(4) << pos++
            << " | " << left << setw(15) << rec.plane.type
            << " | " << right << setw(12) << rec.plane.freeSeats
            << " | " << right << setw(12) << fixed << setprecision(2) << rec.plane.ticketPrice
            << " | " << left << setw(15) << rec.flight.flightNumber
            << " | " << left << setw(12) << rec.flight.date << " |\n";
    }
    cout << string(width, '=') << "\n\n";
}

void AppendToFile(const char* filename) {
    ofstream fout(filename, ios::binary | ios::app);
    if (!fout) return;

    FlightRecord rec;
    cout << "Введіть тип літака: "; cin >> rec.plane.type;
    cout << "Кількість вільних місць: "; GetValidInt(rec.plane.freeSeats);
    cout << "Вартість квитка: "; GetValidDouble(rec.plane.ticketPrice);
    cout << "Номер рейсу: "; cin >> rec.flight.flightNumber;
    cout << "Дата польоту (ДД.ММ.РРРР): "; cin >> rec.flight.date;

    fout.write((char*)&rec, sizeof(FlightRecord));
    cout << "-> Запис успішно додано!\n";
}

void ReplaceInFile(const char* filename, int index) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) return;

    f.seekg(0, ios::end);
    int count = static_cast<int>(f.tellg() / sizeof(FlightRecord));
    if (index < 0 || index >= count) {
        cout << "Помилка: запису з таким індексом не існує!\n";
        return;
    }

    FlightRecord rec;
    cout << "--- Введення нових даних для позиції " << index << " ---\n";
    cout << "Введіть тип літака: "; cin >> rec.plane.type;
    cout << "Кількість вільних місць: "; GetValidInt(rec.plane.freeSeats);
    cout << "Вартість квитка: "; GetValidDouble(rec.plane.ticketPrice);
    cout << "Номер рейсу: "; cin >> rec.flight.flightNumber;
    cout << "Дата польоту: "; cin >> rec.flight.date;

    f.seekp(index * sizeof(FlightRecord));
    f.write((char*)&rec, sizeof(FlightRecord));
    cout << "-> Дані успішно замінено!\n";
}

void DeleteFromFile(const char* filename, int index) {
    ifstream fin(filename, ios::binary);
    if (!fin) return;

    fin.seekg(0, ios::end);
    int count = static_cast<int>(fin.tellg() / sizeof(FlightRecord));
    if (index < 0 || index >= count) {
        cout << "Помилка: запису з таким індексом не існує!\n";
        return;
    }
    fin.seekg(0, ios::beg);

    const char* tempFile = "temp.bin";
    ofstream fout(tempFile, ios::binary);

    FlightRecord rec;
    int currentPos = 0;
    while (fin.read((char*)&rec, sizeof(FlightRecord))) {
        if (currentPos != index) {
            fout.write((char*)&rec, sizeof(FlightRecord));
        }
        currentPos++;
    }

    fin.close();
    fout.close();

    remove(filename);
    rename(tempFile, filename);
    cout << "-> Запис успішно видалено!\n";
}

int FindFlightsWithFreeSeats(const char* filename, char outFlightNumbers[][20], int maxResults) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;

    int foundCount = 0;
    FlightRecord rec;
    while (fin.read((char*)&rec, sizeof(FlightRecord)) && foundCount < maxResults) {
        if (rec.plane.freeSeats > 0) {
            strcpy(outFlightNumbers[foundCount], rec.flight.flightNumber);
            foundCount++;
        }
    }
    return foundCount;
}

int FindPlanesAndFlightsByDate(const char* filename, const char* targetDate, char outTypes[][50], char outFlightNumbers[][20], int maxResults) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;

    int foundCount = 0;
    FlightRecord rec;
    while (fin.read((char*)&rec, sizeof(FlightRecord)) && foundCount < maxResults) {
        if (strcmp(rec.flight.date, targetDate) == 0) {
            strcpy(outTypes[foundCount], rec.plane.type);
            strcpy(outFlightNumbers[foundCount], rec.flight.flightNumber);
            foundCount++;
        }
    }
    return foundCount;
}

void SortFileByDateAndPrice(const char* filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) return;

    f.seekg(0, ios::end);
    int count = static_cast<int>(f.tellg() / sizeof(FlightRecord));
    if (count < 2) return;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            FlightRecord r1, r2;
            f.seekg(j * sizeof(FlightRecord));
            f.read((char*)&r1, sizeof(FlightRecord));
            f.read((char*)&r2, sizeof(FlightRecord));

            bool swapNeeded = false;
            int dateCmp = strcmp(r1.flight.date, r2.flight.date);

            if (dateCmp > 0) {
                swapNeeded = true;
            }
            else if (dateCmp == 0) {
                if (r1.plane.ticketPrice > r2.plane.ticketPrice) {
                    swapNeeded = true;
                }
            }

            if (swapNeeded) {
                f.seekp(j * sizeof(FlightRecord));
                f.write((char*)&r2, sizeof(FlightRecord));
                f.write((char*)&r1, sizeof(FlightRecord));
            }
        }
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char filename[100];
    cout << "Введіть ім'я файлу (наприклад, flights.bin): ";
    cin >> filename;

    ofstream checkFile(filename, ios::app);
    checkFile.close();

    int choice;
    do {
        cout << "\n--- МЕНЮ (Авіарейси) ---\n";
        cout << "1. Створити файл з базового масиву (перезапис!)\n";
        cout << "2. Вивести вміст файлу на екран\n";
        cout << "3. Доповнити файл новим записом\n";
        cout << "4. Замінити запис у файлі за позицією\n";
        cout << "5. Видалити запис з файлу за позицією\n";
        cout << "------------------------------------------\n";
        cout << "6. Запит 1: Номери рейсів, де є вільні місця\n";
        cout << "7. Запит 2: Типи літаків і рейси на задану дату\n";
        cout << "8. Запит 3: Відсортувати файл за датою та ціною квитка\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        GetValidInt(choice);

        switch (choice) {
        case 1: {
            FlightRecord arr[3] = {
                { {"Boeing-737", 12, 1500.50}, {"B737-Kyiv", "25.10.2026"} },
                { {"Airbus-A320", 0, 1200.00}, {"A320-Lviv", "25.10.2026"} },
                { {"Embraer-190", 5, 950.00},  {"E190-Odesa", "26.10.2026"} }
            };
            WriteArrayToFile(filename, arr, 3);
            cout << "-> Файл успішно перезаписано початковим масивом (3 записи).\n";
            break;
        }
        case 2:
            PrintFile(filename);
            break;
        case 3:
            AppendToFile(filename);
            break;
        case 4: {
            int pos;
            cout << "Введіть позицію (№) запису для заміни: "; GetValidInt(pos);
            ReplaceInFile(filename, pos);
            break;
        }
        case 5: {
            int pos;
            cout << "Введіть позицію (№) запису для видалення: "; GetValidInt(pos);
            DeleteFromFile(filename, pos);
            break;
        }
        case 6: {
            char results[100][20];
            int count = FindFlightsWithFreeSeats(filename, results, 100);
            if (count == 0) cout << "-> Немає рейсів із вільними місцями.\n";
            else {
                cout << "\n--- Рейси з вільними місцями ---\n";
                for (int i = 0; i < count; i++) cout << "- " << results[i] << "\n";
            }
            break;
        }
        case 7: {
            char searchDate[15];
            cout << "Введіть дату для пошуку (ДД.ММ.РРРР): "; cin >> searchDate;

            char types[100][50];
            char flights[100][20];
            int count = FindPlanesAndFlightsByDate(filename, searchDate, types, flights, 100);

            if (count == 0) cout << "-> На цю дату рейсів не знайдено.\n";
            else {
                cout << "\n--- Рейси на " << searchDate << " ---\n";
                for (int i = 0; i < count; i++) {
                    cout << "Літак: " << left << setw(15) << types[i]
                        << " | Рейс: " << flights[i] << "\n";
                }
            }
            break;
        }
        case 8:
            SortFileByDateAndPrice(filename);
            cout << "-> Файл успішно відсортовано (за датою, а в межах дати - за зростанням ціни).\n";
            break;
        case 0:
            cout << "Завершення роботи...\n";
            break;
        default:
            cout << "Помилка! Невірний пункт меню.\n";
        }
    } while (choice != 0);

    return 0;
}