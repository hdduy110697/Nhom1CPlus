#ifndef FINE_H
#define FINE_H

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

// Luu tru thong tin khoan phi phat qua han.
// So tien do FineCalculator tinh roi truyen vao, lop nay khong tu tinh.
class Fine {
private:
    std::string fineId;
    std::string recordId;
    std::string memberId;
    int overdueDays;
    double totalAmount;
    bool isPaid;

public:
    // Constructors
    Fine() : overdueDays(0), totalAmount(0.0), isPaid(false) {}

    Fine(const std::string& fineId, const std::string& recordId,
         const std::string& memberId, int overdueDays,
         double totalAmount, bool isPaid = false)
        : fineId(fineId), recordId(recordId), memberId(memberId),
          overdueDays(overdueDays > 0 ? overdueDays : 0),
          totalAmount(totalAmount > 0.0 ? totalAmount : 0.0),
          isPaid(isPaid) {}

    // Getters
    std::string getFineId() const { return fineId; }
    std::string getRecordId() const { return recordId; }
    std::string getMemberId() const { return memberId; }
    int getOverdueDays() const { return overdueDays; }
    double getTotalAmount() const { return totalAmount; }
    bool getIsPaid() const { return isPaid; }

    // Setters
    void setFineId(const std::string& fineId) { this->fineId = fineId; }
    void setRecordId(const std::string& recordId) { this->recordId = recordId; }
    void setMemberId(const std::string& memberId) { this->memberId = memberId; }
    void setOverdueDays(int days) { this->overdueDays = (days > 0 ? days : 0); }
    void setTotalAmount(double amount) { this->totalAmount = (amount > 0.0 ? amount : 0.0); }
    void setIsPaid(bool paid) { this->isPaid = paid; }

    // Hien thi thong tin phi phat
    void displayInfo() const {
        // Dung bo dem rieng de khong lam doi dinh dang cua std::cout
        std::ostringstream out;
        out << "| " << std::left << std::setw(10) << fineId
            << "| " << std::setw(10) << recordId
            << "| " << std::setw(10) << memberId
            << "| " << std::setw(10) << overdueDays
            << "| " << std::setw(14) << std::fixed << std::setprecision(0) << totalAmount
            << "| " << std::setw(16) << (isPaid ? "Da thanh toan" : "Chua thanh toan") << " |";
        std::cout << out.str() << "\n";
    }
};

#endif // FINE_H
