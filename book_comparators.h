#ifndef BOOK_COMPARATORS_H
#define BOOK_COMPARATORS_H
#include "book.h"

class CompareByPages {
public:
    bool operator()(const Book& a, const Book& b) const
    {
        return a.pages() < b.pages();
    }
};

class CompareByYear
{
public:
    CompareByYear(bool ascending);

    bool operator()(const Book& a, const Book& b) const;

private:
    bool ascending_;
};

inline CompareByYear::CompareByYear(bool ascending)
    : ascending_(ascending){}

inline bool CompareByYear::operator()(const Book& a, const Book& b) const
{
    if (ascending_)
    {
        return a.year() < b.year();
    }

    return a.year() > b.year();
}
#endif