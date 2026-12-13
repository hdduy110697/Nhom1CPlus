#include "EBook.h"

#include <cmath>
#include <stdexcept>
#include <ostream>
#include <utility>

EBook::EBook(std::string id, std::string title, std::string author, int year,
        std::string genre, int copies, std::string isbn, double fileSizeMB)
    : AbstractLibraryResource(std::move(id), std::move(title), std::move(author),
                              year, std::move(genre), copies),
      isbn(std::move(isbn)), fileSizeMB(fileSizeMB)
{
    requireText(this->isbn, "ISBN");
    if (!std::isfinite(fileSizeMB) || fileSizeMB <= 0)
        throw std::invalid_argument("File size must be positive and finite");
}

void EBook::displayInfo(std::ostream& out) const
{
    displayCommonInfo(out);
    out << " | ISBN: " << isbn << " | " << fileSizeMB << " MB";
}
