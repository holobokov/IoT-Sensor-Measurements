//
// Created by Alexandr on 24/01/2026.
//

#ifndef UCI_H
#define UCI_H

#include "ForwardList.h"
#include "Statistics.h"
#include "TemperatureMeasurement.h"

class UCI {
private:
    // główna lista przechowywana w pamięci programu
    ForwardList<TemperatureMeasurement> measurements;

    // metody pomocnicze
    void displayOptions() {
        std::cout << "\n---------------- MENU GLOWNE ----------------" << std::endl;
        std::cout << " [1] Dodaj nowy pomiar" << std::endl;
        std::cout << " [2] Wyswietl wszystkie pomiary" << std::endl;
        std::cout << " [3] Usun/Wyczysc dane" << std::endl;
        std::cout << " [4] Sortuj liste" << std::endl;
        std::cout << " [5] Zapisz do pliku JSON" << std::endl;
        std::cout << " [6] Wczytaj z pliku JSON" << std::endl;
        std::cout << " [7] Wyswietl statystyki (Min/Max/Avg/Var)" << std::endl;
        std::cout << " [8] Szukaj pomiarow" << std::endl;
        std::cout << " [0] Wyjscie" << std::endl;
        std::cout << "---------------------------------------------" << std::endl;
    }

    void handleAddMeasurement() {
        double temp;
        std::string loc;
        int y, m, d;

        std::cout << "\n--- DODAWANIE POMIARU ---" << std::endl;

        // zabezpieczenie przed wpisaniem liter
        while (true) {
            std::cout << "Podaj temperature (np. 23.5): ";
            if (std::cin >> temp) break;
            std::cout << "Blad! Podaj liczbe." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Podaj lokalizacje (np. Kuchnia): ";
        std::getline(std::cin, loc);

        while (true) {
            std::cout << "Podaj rok: ";
            std::cin >> y;
            if (y <= 2026 && y >= 2000) break;
            std::cout << "Blad! Podaj prawdziwe dane." << std::endl;
        }
        while (true) {
            std::cout << "Podaj miesiac: ";
            std::cin >> m;
            if (m >= 1 && m <= 12) break;
            std::cout << "Blad! Podaj prawdziwe dane." << std::endl;
        }
        while (true) {
            std::cout << "Podaj dzien: ";
            std::cin >> d;
            if (d >= 1 && d <= 31) break;
            std::cout << "Blad! Podaj prawdziwe dane." << std::endl;
        }

        //tworzenie obiektu
        try {
            measurements.push_back(TemperatureMeasurement(temp, loc, y, m, d));
            std::cout << ">>> Sukces: Dodano pomiar." << std::endl;
        } catch (const std::exception &e) {
            std::cout << ">>> Blad podczas dodawania: " << e.what() << std::endl;
        }
    }


    void handleRemoveData() {
        std::cout << "\n--- USUWANIE DANYCH ---" << std::endl;
        std::cout << " [1] Usun konkretna lokalizacje" << std::endl;
        std::cout << " [2] Usun pomiary zimniejsze niz X stopni" << std::endl;
        std::cout << " [3] Usun pomiary cieplejsze niz X stopni" << std::endl;
        std::cout << " [0] Anuluj" << std::endl;

        char choice;
        std::cout << "Wybór: ";
        std::cin >> choice;

        //zapamiętujemy rozmiar przed usuwaniem
        int startSize = measurements.getSize();

        switch (choice) {
            case '1': {
                std::string loc;
                std::cout << "Podaj localizacje: ";
                std::cin >> loc;

                measurements.remove_if([&loc](const TemperatureMeasurement &m) {
                    return m.getLocation() == loc;
                });
                break;
            }
            case '2': {
                double temp;
                std::cout << "Podaj temperature: ";
                std::cin >> temp;

                measurements.remove_if([&temp](const TemperatureMeasurement &m) {
                    return m.getTemp() < temp;
                });
                break;
            }
            case '3': {
                double temp;
                std::cout << "Podaj temperature: ";
                std::cin >> temp;

                measurements.remove_if([&temp](const TemperatureMeasurement &m) {
                    return m.getTemp() > temp;
                });
                break;
            }
            case '0': {
                return;
            }
            default: {
                std::cout << "Nieznana opcja " << std::endl;
                return;
            }
        }

        int removedSize = startSize - measurements.getSize();
        if (removedSize > 0) {
            std::cout << ">>> Sukces! Usunieto " << removedSize << " elementow." << std::endl;
        } else {
            std::cout << ">>> Nie znaleziono pasujacych elementow." << std::endl;
        }
    }

    void handleSort() {
        if (measurements.getSize() < 2) {
            std::cout << "Zamalo danych do sortowania" << std::endl;
            return;
        }

        std::cout << "\n--- SORTOWANIE ---" << std::endl;
        std::cout << "1. Rosnaco (od najzimniej)" << std::endl;
        std::cout << "2. Malejaco (od najcieplej)" << std::endl;
        std::cout << "3. Rosnaco (data)" << std::endl;
        std::cout << "4. Malejaco (data)" << std::endl;

        char decision;
        std::cout << "Wybor: ";
        std::cin >> decision;

        switch (decision) {
            case '1': {
                measurements.sort([](const TemperatureMeasurement &m1, const TemperatureMeasurement &m2) {
                    return m1.getTemp() > m2.getTemp();
                });
                break;
            }
            case '2': {
                measurements.sort([](const TemperatureMeasurement &m1, const TemperatureMeasurement &m2) {
                    return m1.getTemp() < m2.getTemp();
                });
                break;
            }
            case '3': {
                measurements.sort([](const TemperatureMeasurement &m1, const TemperatureMeasurement &m2) {
                    if (m1.getYear() != m2.getYear()) return m1.getYear() > m2.getYear();
                    if (m1.getMonth() != m2.getMonth()) return m1.getMonth() > m2.getMonth();
                    return m1.getDay() > m2.getDay();
                });
                break;
            }
            case '4': {
                measurements.sort([](const TemperatureMeasurement &m1, const TemperatureMeasurement &m2) {
                    if (m1.getYear() != m2.getYear()) return m1.getYear() < m2.getYear();
                    if (m1.getMonth() != m2.getMonth()) return m1.getMonth() < m2.getMonth();
                    return m1.getDay() < m2.getDay();
                });
                break;
            }
        }
    }

    void handleStatistics() {
        Statistics stats(measurements);
        stats.printStatistics();
    }

    void handleSave() {
        std::string file;
        std::cout << "Podaj nazwe pliku (.json): ";
        std::cin >> file;

        try {
            measurements.saveJSON(file);
            std::cout << ">>> Zapisano pomyslnie do: " << file << std::endl;
        } catch (const std::exception &e) {
            std::cout << ">>> BLAD zapisu: " << e.what() << std::endl;
        }
    }

    void handleLoad() {
        std::string file;
        std::cout << "Podaj nazwe pliku (.json): ";
        std::cin >> file;

        try {
            measurements.loadJSON(file);
            std::cout << ">>> Wczytano dane. Liczba elementow: " << measurements.getSize() << std::endl;
        } catch (const std::exception &e) {
            std::cout << ">>> BLAD odczytu: " << e.what() << std::endl;
        }
    }

    void handleSearch() {
        std::cout << "\n--- WYSZUKIWANIE ---" << std::endl;
        std::cout << " [1] Szukaj po lokalizacji" << std::endl;
        std::cout << " [2] Szukaj po temperaturze (dokladnie)" << std::endl;
        std::cout << " [3] Szukaj po temperaturze (zakres)" << std::endl;
        std::cout << " [4] Szukaj po dacie" << std::endl;
        std::cout << " [0] Anuluj" << std::endl;

        char choice;
        std::cout << "Wybor: ";
        std::cin >> choice;

        switch (choice) {
            case '1': {
                std::string loc;
                std::cout << "Podaj lokalizacje: ";
                std::cin.ignore();
                std::getline(std::cin, loc);

                auto results = measurements.findAll([&loc](const TemperatureMeasurement &m) {
                    return m.getLocation() == loc;
                });

                std::cout << "\n>>> Znaleziono " << results.getSize() << " wynikow:" << std::endl;
                if (results.getSize() > 0) {
                    results.print();
                }
                break;
            }
            case '2': {
                double temp;
                std::cout << "Podaj temperature: ";
                std::cin >> temp;

                auto results = measurements.findAll([&temp](const TemperatureMeasurement &m) {
                    return m.getTemp() == temp;
                });

                std::cout << "\n>>> Znaleziono " << results.getSize() << " wynikow:" << std::endl;
                if (results.getSize() > 0) {
                    results.print();
                }
                break;
            }
            case '3': {
                double minTemp, maxTemp;
                std::cout << "Podaj temperature minimalna: ";
                std::cin >> minTemp;
                std::cout << "Podaj temperature maksymalna: ";
                std::cin >> maxTemp;

                auto results = measurements.findAll([&minTemp, &maxTemp](const TemperatureMeasurement &m) {
                    return m.getTemp() >= minTemp && m.getTemp() <= maxTemp;
                });

                std::cout << "\n>>> Znaleziono " << results.getSize() << " wynikow:" << std::endl;
                if (results.getSize() > 0) {
                    results.print();
                }
                break;
            }
            case '4': {
                int y, m, d;
                std::cout << "Podaj rok: ";
                std::cin >> y;
                std::cout << "Podaj miesiac: ";
                std::cin >> m;
                std::cout << "Podaj dzien: ";
                std::cin >> d;

                auto results = measurements.findAll([&y, &m, &d](const TemperatureMeasurement &measure) {
                    return measure.getYear() == y && measure.getMonth() == m && measure.getDay() == d;
                });

                std::cout << "\n>>> Znaleziono " << results.getSize() << " wynikow:" << std::endl;
                if (results.getSize() > 0) {
                    results.print();
                }
                break;
            }
            case '0':
                return;
            default:
                std::cout << "Nieznana opcja" << std::endl;
        }
    }

public:
    void run() {
        std::cout << "\n\n"
                << "================================================================================\n"
                << "                             Lista pomiarów z czujnika IoT                      \n"
                << "================================================================================\n"
                << std::endl;

        while (true) {
            displayOptions();

            char choice;
            std::cout << "Wybor: ";
            std::cin >> choice;

            if (choice < '0' || choice > '8') {
                std::cout << ">>> BLAD: Prosze wpisac cyfre od 0 do 8.\n";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            int input = choice - '0';

            switch (input) {
                case 0: {
                    std::cout << "\n****** Konczenie pracy programu. Do zobaczenia! ******" << std::endl;
                    return;
                }
                case 1: {
                    handleAddMeasurement();
                    break;
                }
                case 2: {
                    std::cout << "\n--- AKTUALNA LISTA POMIAROW ---" << std::endl;
                    if (measurements.getSize() == 0) {
                        std::cout << "(Lista jest pusta)" << std::endl;
                    } else {
                        measurements.print();
                    }
                    break;
                }
                case 3: {
                    handleRemoveData();
                    break;
                }
                case 4: {
                    handleSort();
                    break;
                }
                case 5: {
                    handleSave();
                    break;
                }
                case 6: {
                    handleLoad();
                    break;
                }
                case 7: {
                    handleStatistics();
                    break;
                }
                case 8: {
                    handleSearch();
                    break;
                }
                default:
                    break;
            }
        }
    }
};


#endif //UCI_H
