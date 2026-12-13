#pragma once

#include <iosfwd>
#include <string>

class AbstractLibraryResource
{
public:
    virtual ~AbstractLibraryResource() = default;
    virtual const char* getResourceType() const = 0;
    virtual void displayInfo(std::ostream& out) const = 0;

    const std::string& getId() const { return id; }
    const std::string& getTitle() const { return title; }
    const std::string& getAuthor() const { return author; }
    const std::string& getGenre() const { return genre; }
    int getYear() const { return year; }
    int getTotalCopies() const { return totalCopies; }
    int getAvailableCopies() const { return availableCopies; }
    bool getIsAvailable() const { return availableCopies > 0; }
    unsigned long long getBorrowCount() const { return borrowCount; }

    // Each successful checkout or return changes inventory by one copy.
    // LoanManager records successful loans separately via incrementBorrowCount().
    void setIsAvailable(bool returningCopy);
    void incrementBorrowCount() { ++borrowCount; }

protected:
    AbstractLibraryResource(std::string id, std::string title, std::string author,
                            int year, std::string genre, int copies);
    void displayCommonInfo(std::ostream& out) const;
    static void requireText(const std::string& value, const char* field);

private:
    std::string id;
    std::string title;
    std::string author;
    int year;
    std::string genre;
    int totalCopies;
    int availableCopies;
    unsigned long long borrowCount = 0;
};
