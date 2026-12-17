#pragma once

#include "AbstractLibraryResource.h"

class Book : public AbstractLibraryResource
{
public:
    Book(const std::string& id, const std::string& title, const std::string& author, int year,
        const std::string& genre, int copies, const std::string& isbn);

    const char* getResourceType() const override { return "Book"; }
    void displayInfo(std::ostream& out) const override;
    const std::string& getISBN() const { return isbn; }

private:
    std::string isbn;
};
