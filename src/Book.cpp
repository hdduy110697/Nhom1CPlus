#include "Book.h"

#include <ostream>
#include <utility>

Book::Book(std::string id, std::string title, std::string author, int year,
        std::string genre, int copies, std::string isbn)
    : AbstractLibraryResource(std::move(id), std::move(title), std::move(author),
                              year, std::move(genre), copies),
      isbn(std::move(isbn))
{
    requireText(this->isbn, "ISBN");
}

void Book::displayInfo(std::ostream& out) const
{
    displayCommonInfo(out);
    out << " | ISBN: " << isbn;
}
