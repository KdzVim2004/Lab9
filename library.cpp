#include "library.h"
#include "book_comparators.h"
#include <algorithm>
#include <iterator>
#include <stdexcept>
using namespace std;

Library::Library(){}

void Library::add(const Book& book)
{
    books_.push_back(book);
}

void Library::remove(int id)
{
    if (id >= 0 && id < static_cast<int>(books_.size()))
    {
        books_.erase(books_.begin() + id);
    }
}

size_t Library::size() const
{
    return books_.size();
}

ostream& operator<<(ostream& os, const Library& lib)
{
    for (auto it = lib.books_.begin(); it != lib.books_.end(); ++it)
    {
        os << it->description() << endl;
    }

    return os;
}

void Library::printReverse(ostream& os) const
{
    for (auto it = books_.rbegin(); it != books_.rend(); ++it)
    {
        os << it->description() << endl;
    }
}

Book Library::first() const
{
    if (books_.empty())
    {
        throw out_of_range("Библиотека пуста");
    }

    return *books_.begin();
}

void Library::sortByYear(bool ascending)
{
    sort(books_.begin(), books_.end(),
        [ascending](const Book& a, const Book& b)
        {
            if (ascending)
            {
                return a.year() < b.year();
            }

            return a.year() > b.year();
        });
}

void Library::sortByPages()
{
    sort(books_.begin(), books_.end(), CompareByPages());
}

void Library::sortByTitle()
{
    sort(books_.begin(), books_.end(),
        [](const Book& a, const Book& b)
        {
            return a.title() < b.title();
        });
}

int Library::findByTitle(const string& title) const
{
    auto it = find_if(books_.begin(), books_.end(),
        [&title](const Book& book)
        {
            return book.title() == title;
        });

    if (it == books_.end())
    {
        return -1;
    }

    return static_cast<int>(distance(books_.begin(), it));
}

Library Library::findByAuthor(const string& author) const
{
    Library result;

    auto it = books_.begin();

    while (it != books_.end())
    {
        it = find_if(it, books_.end(),
            [&author](const Book& book)
            {
                return book.author() == author;
            });

        if (it != books_.end())
        {
            result.add(*it);
            ++it;
        }
    }

    return result;
}

Library Library::findByYearRange(int from, int to) const
{
    Library result;

    copy_if(books_.begin(), books_.end(),
        back_inserter(result.books_),
        [from, to](const Book& book)
        {
            return book.year() >= from && book.year() <= to;
        });

    return result;
}

size_t Library::countAvailable() const
{
    return count_if(books_.begin(), books_.end(),
        [](const Book& book)
        {
            return book.isAvailable();
        });
}

void Library::removeByAuthor(const string& author)
{
    auto it = remove_if(books_.begin(), books_.end(),
        [&author](const Book& book)
        {
            return book.author() == author;
        });

    books_.erase(it, books_.end());
}

void Library::removeUnavailable()
{
    auto it = remove_if(books_.begin(), books_.end(),
        [](const Book& book)
        {
            return !book.isAvailable();
        });

    books_.erase(it, books_.end());
}