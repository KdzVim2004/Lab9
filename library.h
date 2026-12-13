#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <iostream>
#include <string>
#include <cstddef>
#include "book.h"
using namespace std;

class Library
{
public:
    Library();

    void add(const Book& book);
    void remove(int id);
    size_t size() const;

    void printReverse(ostream& os) const;
    Book first() const;

    void sortByYear(bool ascending = true);
    void sortByPages();
    void sortByTitle();

    int findByTitle(const string& title) const;
    Library findByAuthor(const string& author) const;
    Library findByYearRange(int from, int to) const;
    size_t countAvailable() const;

    void removeByAuthor(const string& author);
    void removeUnavailable();

    friend ostream& operator<<(ostream& os, const Library& lib);

private:
    vector<Book> books_;
};
#endif