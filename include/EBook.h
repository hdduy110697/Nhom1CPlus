#pragma once

#include "AbstractLibraryResource.h"

class EBook : public AbstractLibraryResource
{
public:
    EBook(const std::string& id, const std::string& title, const std::string& author, int year,
        const std::string& genre, int copies, const std::string& isbn, double fileSizeMB);

    const char* getResourceType() const override { return "EBook"; }
    void displayInfo(std::ostream& out) const override;
    const std::string& getISBN() const { return isbn; }
    double getFileSizeMB() const { return fileSizeMB; }

private:
    std::string isbn;
    double fileSizeMB;
};
