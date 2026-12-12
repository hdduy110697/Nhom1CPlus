#ifndef LOAN_RECORD_H
#define LOAN_RECORD_H

#include <string>
#include <iostream>
#include <iomanip>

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

public:
    // Constructors
    LoanRecord()
        : recordId(""), memberId(""), resourceId(""),
          borrowDate(""), dueDate(""), returnDate(""), isReturned(false) {}

    LoanRecord(const std::string& recordId, const std::string& memberId,
               const std::string& resourceId, const std::string& borrowDate,
               const std::string& dueDate, const std::string& returnDate = "",
               bool isReturned = false)
        : recordId(recordId), memberId(memberId), resourceId(resourceId),
          borrowDate(borrowDate), dueDate(dueDate), returnDate(returnDate),
          isReturned(isReturned) {}

    // Getters
    std::string getRecordId() const { return recordId; }
    std::string getMemberId() const { return memberId; }
    std::string getResourceId() const { return resourceId; }
    std::string getBorrowDate() const { return borrowDate; }
    std::string getDueDate() const { return dueDate; }
    std::string getReturnDate() const { return returnDate; }
    bool getIsReturned() const { return isReturned; }

    // Setters
    void setRecordId(const std::string& recordId) { this->recordId = recordId; }
    void setMemberId(const std::string& memberId) { this->memberId = memberId; }
    void setResourceId(const std::string& resourceId) { this->resourceId = resourceId; }
    void setBorrowDate(const std::string& borrowDate) { this->borrowDate = borrowDate; }
    void setDueDate(const std::string& dueDate) { this->dueDate = dueDate; }
    void setReturnDate(const std::string& returnDate) { this->returnDate = returnDate; }
    void setIsReturned(bool isReturned) { this->isReturned = isReturned; }

    // Hien thi thong tin phieu muon
    void displayInfo() const {
        std::cout << "| " << std::left << std::setw(10) << recordId
                  << "| " << std::setw(10) << memberId
                  << "| " << std::setw(10) << resourceId
                  << "| " << std::setw(12) << borrowDate
                  << "| " << std::setw(12) << dueDate
                  << "| " << std::setw(12) << (isReturned ? returnDate : "Chua tra")
                  << "| " << std::setw(12) << (isReturned ? "Da tra" : "Dang muon") << " |" << std::endl;
    }
};

#endif // LOAN_RECORD_H
