#include "Book.h"
#include "EBook.h"
#include "Journal.h"

#include <cassert>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<AbstractLibraryResource>> resources;
    resources.push_back(std::make_unique<Book>("B1", "Algorithms", "An", 2020, "CS", 2, "97801"));
    resources.push_back(std::make_unique<EBook>("E1", "Networks", "Bao", 2021, "CS", 1, "97802", 3.5));
    resources.push_back(std::make_unique<Journal>("J1", "Computing", "Chi", 2022, "CS", 0, "1234-5679"));

    std::ostringstream out;
    for (const auto& resource : resources)
        resource->displayInfo(out);
    assert(out.str().find("Book [B1]") != std::string::npos);
    assert(out.str().find("EBook [E1]") != std::string::npos);
    assert(out.str().find("3.5 MB") != std::string::npos);
    assert(out.str().find("Journal [J1]") != std::string::npos);
    assert(out.str().find("ISSN: 1234-5679") != std::string::npos);
    assert(!resources[2]->getIsAvailable());

    auto& book = *resources.front();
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
