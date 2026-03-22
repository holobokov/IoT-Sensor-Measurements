//
// Created by Alexandr on 27/01/2026.
//

#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <sstream>

class Book {
private:
    std::string title;
    std::string author;
    int year;
    double price;

public:
    //konstruktor bezargumentowy
    Book(): title("Nieznany"), author("Nieznany"), year(0), price(0.0) {
    }

    //konstruktor wieloargumentowy
    Book(const std::string &t, const std::string &a, int y, double p)
        : title(t), author(a), year(y), price(p) {
    }

    //zapisywanie elementu do pliku
    void saveToJSON(std::ofstream &ofs) {
        ofs << "    {";
        ofs << "\"title\": \"" << title << "\",    ";
        ofs << "\"author\": \"" << author << "\",   ";
        ofs << "\"year\": " << year << ",   ";
        ofs << "\"price\": " << price;
        ofs << "}";
    }

    //załadowanie elementu z pliku
    void loadFromJSON(std::string &line) {
        //szukamy tytułu
        size_t pos = line.find("\"title\":");
        if (pos != std::string::npos) {
            size_t start = line.find('"', pos + 8) + 1;
            size_t end = line.find('"', start);
            title = line.substr(start, end - start);
        }

        //szukamy autora
        pos = line.find("\"author\":");
        if (pos != std::string::npos) {
            size_t start = line.find('"', pos + 9) + 1;
            size_t end = line.find('"', start);
            author = line.substr(start, end - start);
        }

        //szukamy roku
        pos = line.find("\"year\":");
        if (pos != std::string::npos) {
            std::string textFragment = line.substr(pos + 7);
            year = std::stoi(textFragment);
        }

        //szukamy ceny
        pos = line.find("\"price\":");
        if (pos != std::string::npos) {
            std::string textFragment = line.substr(pos + 8);
            price = std::stod(textFragment);
        }
    }

    //operator strumieniowy
    friend std::ostream &operator<<(std::ostream &os, const Book &b) {
        os << "\"" << b.title << "\" by " << b.author << " (" << b.year << "), " << b.price << " PLN";
        return os;
    }

    // ====== gettery =======

    std::string getTitle() const {
        return title;
    }

    std::string getAuthor() const {
        return author;
    }

    int getYear() const {
        return year;
    }

    double getPrice() const {
        return price;
    }
};

#endif //BOOK_H
