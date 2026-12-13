#include "Book.h"
#include "EBook.h"
#include "Journal.h"

#include <cassert>
#include <sstream>
#include <stdexcept>
#include <vector>

int main()
{
    Book book("B1", "Algorithms", "An", 2020, "CS", 2, "97801");
    EBook ebook("E1", "Networks", "Bao", 2021, "CS", 1, "97802", 3.5);
    Journal journal("J1", "Computing", "Chi", 2022, "CS", 0, "1234-5679");

    // Cung goi displayInfo qua lop cha, moi loai hien thi thong tin rieng.
    std::vector<AbstractLibraryResource*> resources = {&book, &ebook, &journal};
    std::ostringstream out;
    for (const AbstractLibraryResource* resource : resources)
        resource->displayInfo(out);
    assert(out.str().find("Book [B1]") != std::string::npos);
    assert(out.str().find("EBook [E1]") != std::string::npos);
    assert(out.str().find("3.5 MB") != std::string::npos);
    assert(out.str().find("Journal [J1]") != std::string::npos);
    assert(out.str().find("ISSN: 1234-5679") != std::string::npos);
    assert(!journal.getIsAvailable());

    for (int i = 0; i < 2; ++i)
    {
        assert(book.getIsAvailable());
        book.setIsAvailable(false);
        book.incrementBorrowCount();
    }
    assert(!book.getIsAvailable() && book.getBorrowCount() == 2);
    try
    {
        book.setIsAvailable(false);
        assert(false);
    }
    catch (const std::logic_error&) {}
    book.setIsAvailable(true);
    assert(book.getAvailableCopies() == 1);
    book.setIsAvailable(true);
    try
    {
        book.setIsAvailable(true);
        assert(false);
    }
    catch (const std::logic_error&) {}
    assert(book.getAvailableCopies() == book.getTotalCopies());
    try
    {
        EBook invalid("E2", "Networks", "Bao", 2021, "CS", 1, "97802", -1);
        assert(false);
    }
    catch (const std::invalid_argument&) {}
}
