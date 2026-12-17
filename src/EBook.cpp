#include "EBook.h"

#include <cmath>
#include <stdexcept>
#include <ostream>

EBook::EBook(const std::string& id, const std::string& title, const std::string& author, int year,
        const std::string& genre, int copies, const std::string& isbn, double fileSizeMB)
    : AbstractLibraryResource(id, title, author, year, genre, copies),
      isbn(isbn), fileSizeMB(fileSizeMB)
{
    requireText(isbn, "ISBN");
    if (!std::isfinite(fileSizeMB) || fileSizeMB <= 0)
        throw std::invalid_argument("File size must be positive and finite");
}

void EBook::displayInfo(std::ostream& out) const
{
    displayCommonInfo(out);
    out << " | ISBN: " << isbn << " | " << fileSizeMB << " MB";
}
