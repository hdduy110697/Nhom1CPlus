#include "LoanRecord.h"
#include <iomanip>

LoanRecord::LoanRecord() : isReturned(false), extensionCount(0) {}

LoanRecord::LoanRecord(const std::string& recordId, const std::string& memberId,
                       const std::string& resourceId, const std::string& borrowDate,
                       const std::string& dueDate, const std::string& returnDate,
                       bool isReturned, int extensionCount)
    : recordId(recordId), memberId(memberId), resourceId(resourceId),
      borrowDate(borrowDate), dueDate(dueDate), returnDate(returnDate),
      isReturned(isReturned), extensionCount(extensionCount) {}

std::string LoanRecord::getRecordId() const { return recordId; }
std::string LoanRecord::getMemberId() const { return memberId; }
std::string LoanRecord::getResourceId() const { return resourceId; }
std::string LoanRecord::getBorrowDate() const { return borrowDate; }
std::string LoanRecord::getDueDate() const { return dueDate; }
std::string LoanRecord::getReturnDate() const { return returnDate; }
bool LoanRecord::getIsReturned() const { return isReturned; }
int LoanRecord::getExtensionCount() const { return extensionCount; }

void LoanRecord::setRecordId(const std::string& recordId) { this->recordId = recordId; }
void LoanRecord::setMemberId(const std::string& memberId) { this->memberId = memberId; }
void LoanRecord::setResourceId(const std::string& resourceId) { this->resourceId = resourceId; }
void LoanRecord::setBorrowDate(const std::string& borrowDate) { this->borrowDate = borrowDate; }
void LoanRecord::setDueDate(const std::string& dueDate) { this->dueDate = dueDate; }
void LoanRecord::setReturnDate(const std::string& returnDate) { this->returnDate = returnDate; }
void LoanRecord::setIsReturned(bool isReturned) { this->isReturned = isReturned; }
void LoanRecord::setExtensionCount(int extensionCount) { this->extensionCount = extensionCount; }

// In mot dong thong tin phieu muon (dung trong bang cua ConsoleUI)
void LoanRecord::displayInfo() const {
    std::cout << std::left
              << std::setw(8) << recordId
              << std::setw(10) << memberId
              << std::setw(10) << resourceId
              << std::setw(12) << borrowDate
              << std::setw(12) << dueDate
              << std::setw(12) << (isReturned ? returnDate : "-")
              << (isReturned ? "Da tra" : "Dang muon") << "\n";
}
