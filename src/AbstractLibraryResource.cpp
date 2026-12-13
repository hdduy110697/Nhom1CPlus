#include "AbstractLibraryResource.h"

#include <ostream>
#include <stdexcept>
#include <utility>

AbstractLibraryResource::AbstractLibraryResource(std::string id, std::string title,
        std::string author, int year, std::string genre, int copies)
    : id(std::move(id)), title(std::move(title)), author(std::move(author)),
      year(year), genre(std::move(genre)), totalCopies(copies), availableCopies(copies)
{
    requireText(this->id, "ID");
    requireText(this->title, "Title");
    requireText(this->author, "Author");
    requireText(this->genre, "Genre");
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
    if (returningCopy && availableCopies < totalCopies)
        ++availableCopies;
    else if (!returningCopy && availableCopies > 0)
        --availableCopies;
    else
        throw std::logic_error("Invalid copy inventory transition");
}

void AbstractLibraryResource::displayCommonInfo(std::ostream& out) const
{
    out << getResourceType() << " [" << id << "] " << title << " | " << author
        << " | " << year << " | " << genre << " | Copies: "
        << availableCopies << '/' << totalCopies;
}
