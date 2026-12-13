#include "Book.h"

#include <ostream>

Book::Book(const std::string& id, const std::string& title, const std::string& author, int year,
        const std::string& genre, int copies, const std::string& isbn)
    : AbstractLibraryResource(id, title, author, year, genre, copies),
      isbn(isbn)
{
    requireText(isbn, "ISBN");
}

void Book::displayInfo(std::ostream& out) const
{
    displayCommonInfo(out);
    out << " | ISBN: " << isbn;
}
