#include <iostream>
#include <stdexcept>
#include <clocale>
#include "book.h"
#include "library.h"
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "=== Часть 1. Работа с итераторами ===" << endl;
    Library lib;

    lib.add(Book("Дюна", "Фрэнк Герберт", 1965, 412));
    lib.add(Book("1984", "Джордж Оруэлл", 1949, 328));
    lib.add(Book("Война и мир", "Лев Толстой", 1869, 1225));
    lib.add(Book("Скотный двор", "Джордж Оруэлл", 1945, 112));
    lib.add(Book("Хоббит", "Джон Толкин", 1937, 310));
    lib.add(Book("Основание", "Айзек Азимов", 1951, 255));

    cout << "\nСодержимое библиотеки:" << endl;
    cout << lib;

    cout << "\nКниги в обратном порядке:" << endl;
    lib.printReverse(cout);

    cout << "\nПервая книга:" << endl;

    try
    {
        cout << lib.first().description() << endl;
    }
    catch (const out_of_range& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }

    Library emptyLib;

    cout << "\nПроверка пустой библиотеки:" << endl;

    try
    {
        cout << emptyLib.first().description() << endl;
    }
    catch (const out_of_range& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }

    cout << "\n=== Часть 2. Сортировка книг ===" << endl;

    cout << "\nСортировка по количеству страниц:" << endl;
    lib.sortByPages();
    cout << lib;

    cout << "\nСортировка по названию:" << endl;
    lib.sortByTitle();
    cout << lib;

    cout << "\n=== Часть 3. Функторы с внутренним состоянием ===" << endl;

    cout << "\nСортировка по году от старых к новым:" << endl;
    lib.sortByYear(true);
    cout << lib;

    cout << "\nСортировка по году от новых к старым:" << endl;
    lib.sortByYear(false);
    cout << lib;

    cout << "\n=== Часть 4. Поиск и фильтрация книг ===" << endl;

    cout << "\nПоиск книги «1984»:" << endl;

    int index = lib.findByTitle("1984");

    if (index != -1)
    {
        cout << "Книга найдена. Индекс: " << index << endl;
    }
    else
    {
        cout << "Книга не найдена" << endl;
    }

    cout << "\nПоиск отсутствующей книги:" << endl;

    index = lib.findByTitle("Гарри Поттер");

    if (index != -1)
    {
        cout << "Книга найдена. Индекс: " << index << endl;
    }
    else
    {
        cout << "Книга не найдена" << endl;
    }

    cout << "\nКниги автора Джордж Оруэлл:" << endl;
    Library orwellBooks = lib.findByAuthor("Джордж Оруэлл");
    cout << orwellBooks;

    cout << "\nКниги, изданные с 1900 по 1950 год:" << endl;
    Library periodBooks = lib.findByYearRange(1900, 1950);
    cout << periodBooks;

    Book unavailableBook("Процесс", "Франц Кафка", 1925, 255);
    unavailableBook.checkout();
    lib.add(unavailableBook);

    cout << "\nОбщее количество книг: " << lib.size() << endl;
    cout << "Количество доступных книг: " << lib.countAvailable() << endl;

    cout << "\n=== Часть 5. Удаление книг по условию ===" << endl;

    cout << "\nИсходное содержимое библиотеки:" << endl;
    cout << lib;
    cout << "Размер библиотеки: " << lib.size() << endl;

    lib.removeByAuthor("Джордж Оруэлл");

    cout << "\nПосле удаления книг Джорджа Оруэлла:" << endl;
    cout << lib;
    cout << "Размер библиотеки: " << lib.size() << endl;

    lib.removeUnavailable();

    cout << "\nПосле удаления недоступных книг:" << endl;
    cout << lib;
    cout << "Размер библиотеки: " << lib.size() << endl;

    lib.removeByAuthor("Несуществующий автор");

    cout << "\nПосле попытки удалить книги несуществующего автора:" << endl;
    cout << lib;
    cout << "Размер библиотеки: " << lib.size() << endl;
    return 0;
}