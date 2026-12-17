#include "Journal.h"

#include <ostream>

Journal::Journal(const std::string& id, const std::string& title, const std::string& author, int year,
        const std::string& genre, int copies, const std::string& issn)
    : AbstractLibraryResource(id, title, author, year, genre, copies),
      issn(issn)
{
    requireText(issn, "ISSN");
}

void Journal::displayInfo(std::ostream& out) const
{
    displayCommonInfo(out);
    out << " | ISSN: " << issn;
}
