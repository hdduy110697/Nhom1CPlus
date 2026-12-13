#pragma once

#include "AbstractLibraryResource.h"

class Journal : public AbstractLibraryResource
{
public:
    Journal(const std::string& id, const std::string& title, const std::string& author, int year,
        const std::string& genre, int copies, const std::string& issn);

    const char* getResourceType() const override { return "Journal"; }
    void displayInfo(std::ostream& out) const override;
    const std::string& getISSN() const { return issn; }

private:
    std::string issn;
};
