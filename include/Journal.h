#pragma once

#include "AbstractLibraryResource.h"

class Journal : public AbstractLibraryResource
{
public:
    Journal(std::string id, std::string title, std::string author, int year,
        std::string genre, int copies, std::string issn);

    const char* getResourceType() const override { return "Journal"; }
    void displayInfo(std::ostream& out) const override;
    const std::string& getISSN() const { return issn; }

private:
    std::string issn;
};
