//
// Created by Alexandr on 29/12/2025.
//

#ifndef FORWARDLIST_H
#define FORWARDLIST_H

#include <iostream>
#include <fstream>
#include <memory>
#include <sstream>

template<typename T>
class ForwardList {
private:
    //struktura węzła
    struct Node {
        T data;
        std::unique_ptr<Node> next;

        Node(const T &val): data(val), next(nullptr) {
        }
    };

    //początek listy
    std::unique_ptr<Node> head;
    size_t size;

public:
    ForwardList(): head(nullptr), size(0) {
    }

    ~ForwardList() {
        clear();
    }

    //konstruktor przenoszący
    ForwardList(ForwardList &&other) noexcept : head(std::move(other.head)), size(other.size) {
        other.size = 0;
    }

    //konstruktor kopiujący
    ForwardList(const ForwardList &other): size(0) {
        Node *curr = other.head.get();
        while (curr) {
            push_back(curr->data);
            curr = curr->next.get();
        }
    }

    //operator przypisania przenoszącego
    ForwardList &operator=(ForwardList &&other) noexcept {
        if (this != &other) {
            head = std::move(other.head);
            size = other.size;
            other.size = 0;
        }

        return *this;
    }

    //operator przypisania kopiującego
    ForwardList &operator=(const ForwardList &other) {
        if (this != &other) {
            ForwardList temp(other); // pomocniczy obiekt
            std::swap(head, temp.head); // zamieniamy sie z temp
            std::swap(size, temp.size);
        }
        return *this;
    }

    // ============== DANE ===============

    //dodawanie elementu
    void push_back(const T &val) {
        std::unique_ptr<Node> newNode = std::make_unique<Node>(val);
        //jeśli nie ma elementów w liście
        if (!head) {
            head = std::move(newNode);
        } else { // jeśli są elementy
            Node *curr = head.get();
            while (curr->next) {
                curr = curr->next.get();
            }
            curr->next = std::move(newNode);
        }
        size++;
    }

    //zwrócić konkretny element
    T *get(int index) {
        if (!head) {
            std::cerr << "Lista jest pusta" << std::endl;
            return nullptr;
        }
        if (index >= size) {
            std::cout << "Nieprawidlowy indeks, rozmiar listy: " << size << std::endl;
            return nullptr;
        }
        Node *curr = head.get();
        for (int i = 0; i < index; i++) {
            curr = curr->next.get();
        }
        return &(curr->data);
    }

    //metoda dla znalezienia pierwszego elementu (z funkcją lambda)
    template<typename Predicate>
    T *find(Predicate predicate) {
        Node *curr = head.get();
        while (curr) {
            //jeśli jest spełniona nasza funkcja
            if (predicate(curr->data)) {
                return &(curr->data);
            }
            curr = curr->next.get();
        }
        return nullptr;
    }

    //metoda dla znalezienia wszystkich elementów (z funkcją lambda)
    template<typename Predicate>
    ForwardList<T> findAll(Predicate predicate) {
        ForwardList<T> result;
        Node *curr = head.get();
        while (curr) {
            //jeśli jest spełniona nasza funkcja
            if (predicate(curr->data)) {
                result.push_back(curr->data);
            }
            curr = curr->next.get();
        }
        return result;
    }

    //zwraca rozmiar listy
    size_t getSize() const {
        return size;
    }

    //wyświetlanie wszystkich elementów
    void print() {
        if (!head) {
            std::cout << "Lista jest pusta" << std::endl;
            return;
        }
        Node *curr = head.get();
        while (curr) {
            std::cout << curr->data << std::endl;
            curr = curr->next.get();
        }
    }

    //usuwanie wszystkich elementów
    void clear() {
        while (head) {
            head = std::move(head->next);
        }
        size = 0;
    }

    //usuwanie wybranych elementów (z funkcją lambda)
    template<typename Predicate>
    void remove_if(Predicate predicate) {
        //jeśli head jest elementem do usuwania
        while (head && predicate(head->data)) {
            head = std::move(head->next);
            size--;
        }

        if (!head) return;

        //jeśli nie head
        Node *curr = head.get();
        while (curr->next) {
            if (predicate(curr->next->data)) {
                curr->next = std::move(curr->next->next);
                size--;
            } else {
                curr = curr->next.get();
            }
        }
    }

    //iteracja po elementach
    template<typename Func>
    void forEach(Func func) {
        Node *curr = head.get();
        while (curr) {
            func(curr->data);
            curr = curr->next.get();
        }
    }

    // =========== sortowanie ===============
    //bubble sort
    void sort(bool (*predicate)(const T &, const T &)) {
        if (size < 2) return;

        bool swapped;
        do {
            swapped = false;
            Node *curr = head.get();
            while (curr->next) {
                // Porównujemy curr i curr->next
                if (predicate(curr->data, curr->next->data)) {
                    std::swap(curr->data, curr->next->data);
                    swapped = true;
                }
                curr = curr->next.get();
            }
        } while (swapped);
    }

    // ====== operacje z plikami ==========
    //zapisywanie do pliku .json
    void saveJSON(const std::string &filename) {
        std::ofstream ofs(filename);
        if (!ofs.is_open()) {
            std::cerr << "Can't open file " << filename << std::endl;
            return;
        }

        ofs << "[\n";

        Node *curr = head.get();
        while (curr) {
            //sprawdzamy czy to są typy standardowe
            if constexpr (std::is_arithmetic_v<T>) {
                ofs << curr->data;
            } else if constexpr (std::is_same_v<T, std::string>) {
                ofs << "\"" << curr->data << "\"";
            } else {
                curr->data.saveToJSON(ofs);
            }

            if (curr->next) {
                ofs << ",\n";
            }

            curr = curr->next.get();
        }

        ofs << "\n]\n";
        ofs.close();
    }

    //załadować plik .json do listy
    void loadJSON(const std::string &filename) {
        std::ifstream ifs(filename);
        if (!ifs.is_open()) {
            std::cerr << "Can't open file " << filename << std::endl;
            return;
        }

        clear();
        std::string line;

        while (std::getline(ifs, line)) {
            //jeśli linia to [ lub ] to pomiń
            if (line.find('[') != std::string::npos || line.find(']') != std::string::npos) {
                continue;
            }

            //jeśli linia jest pusta to pomiń
            if (line.length() < 1) {
                continue;
            }

            if (line.back() == ',') {
                line.pop_back();
            }

            T item;

            //sprawdzamy czy to są typy standardowe
            if constexpr (std::is_arithmetic_v<T>) {
                std::stringstream ss(line);
                ss >> item;
            } else if constexpr (std::is_same_v<T, std::string>) {
                size_t firstQuote = line.find('"');
                size_t secondQuote = line.find('"', firstQuote + 1);

                if (firstQuote != std::string::npos && secondQuote > firstQuote) {
                    item = line.substr(firstQuote + 1, secondQuote - firstQuote - 1);
                }
            } else {
                item.loadFromJSON(line);
            }

            push_back(item);
        }

        ifs.close();
    }
};


#endif //FORWARDLIST_H
