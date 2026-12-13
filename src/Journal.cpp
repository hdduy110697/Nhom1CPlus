#include "Journal.h"

#include <ostream>
#include <utility>

Journal::Journal(std::string id, std::string title, std::string author, int year,
        std::string genre, int copies, std::string issn)
    : AbstractLibraryResource(std::move(id), std::move(title), std::move(author),
                              year, std::move(genre), copies),
      issn(std::move(issn))
{
    requireText(this->issn, "ISSN");
}

void Journal::displayInfo(std::ostream& out) const
{
    displayCommonInfo(out);
    out << " | ISSN: " << issn;
}
