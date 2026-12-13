#pragma once

#include "AbstractLibraryResource.h"

class Book : public AbstractLibraryResource
{
public:
    Book(std::string id, std::string title, std::string author, int year,
        std::string genre, int copies, std::string isbn);

    const char* getResourceType() const override { return "Book"; }
    void displayInfo(std::ostream& out) const override;
    const std::string& getISBN() const { return isbn; }

private:
    std::string isbn;
};
