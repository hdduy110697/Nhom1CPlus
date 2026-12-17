#ifndef LOAN_RECORD_H
#define LOAN_RECORD_H

#include <string>
#include <iostream>

// Cau truc / Lop luu tru thong tin phieu muon tai lieu
class LoanRecord {
private:
    std::string recordId;
    std::string memberId;
    std::string resourceId;
    std::string borrowDate;
    std::string dueDate;
    std::string returnDate;
    bool isReturned;
    int extensionCount; // so lan da gia han

public:
    // Constructors
    LoanRecord();
    LoanRecord(const std::string& recordId, const std::string& memberId,
               const std::string& resourceId, const std::string& borrowDate,
               const std::string& dueDate, const std::string& returnDate = "",
               bool isReturned = false, int extensionCount = 0);

    // Getters
    std::string getRecordId() const;
    std::string getMemberId() const;
    std::string getResourceId() const;
    std::string getBorrowDate() const;
    std::string getDueDate() const;
    std::string getReturnDate() const;
    bool getIsReturned() const;
    int getExtensionCount() const;

    // Setters
    void setRecordId(const std::string& recordId);
    void setMemberId(const std::string& memberId);
    void setResourceId(const std::string& resourceId);
    void setBorrowDate(const std::string& borrowDate);
    void setDueDate(const std::string& dueDate);
    void setReturnDate(const std::string& returnDate);
    void setIsReturned(bool isReturned);
    void setExtensionCount(int extensionCount);

    // Hien thi thong tin phieu muon
    void displayInfo() const;
};

#endif // LOAN_RECORD_H
