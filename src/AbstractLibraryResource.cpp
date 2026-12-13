#include "AbstractLibraryResource.h"

#include <ostream>
#include <stdexcept>

AbstractLibraryResource::AbstractLibraryResource(const std::string& id, const std::string& title,
        const std::string& author, int year, const std::string& genre, int copies)
    : id(id), title(title), author(author),
      year(year), genre(genre), totalCopies(copies), availableCopies(copies)
{
    requireText(id, "ID");
    requireText(title, "Title");
    requireText(author, "Author");
    requireText(genre, "Genre");
    if (year <= 0 || copies < 0)
        throw std::invalid_argument("Year must be positive and copies nonnegative");
}

void AbstractLibraryResource::requireText(const std::string& value, const char* field)
{
    if (value.find_first_not_of(" \t\r\n\f\v") == std::string::npos)
        throw std::invalid_argument(std::string(field) + " must contain text");
}

void AbstractLibraryResource::setIsAvailable(bool returningCopy)
{
    if (returningCopy)
    {
        if (availableCopies == totalCopies)
            throw std::logic_error("Tat ca cac ban da duoc tra");
        ++availableCopies;
    }
    else
    {
        if (availableCopies == 0)
            throw std::logic_error("Da het ban de muon");
        --availableCopies;
    }
}

void AbstractLibraryResource::displayCommonInfo(std::ostream& out) const
{
    out << getResourceType() << " [" << id << "] " << title << " | " << author
        << " | " << year << " | " << genre << " | Copies: "
        << availableCopies << '/' << totalCopies;
}
