#ifndef BOOK_H
#define BOOK_H
#include <string>
using namespace std;

class Book{
public:
    Book();
    Book(string title, string author, int year, int pages);

    string title() const;
    string author() const;
    int year() const;
    int pages() const;
    string description() const;

    void checkout();
    bool isAvailable() const;

private:
    string title_;
    string author_;
    int year_;
    int pages_;
    bool available_;
};

bool compareByYear(const Book& a, const Book& b);
#endif