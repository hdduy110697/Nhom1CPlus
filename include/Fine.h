#ifndef FINE_H
#define FINE_H

#include <string>
#include <iostream>
#include <iomanip>

// Cau truc / Lop luu tru thong tin khoan phi phat qua han
class Fine {
private:
    std::string fineId;
    std::string recordId;
    std::string memberId;
    int overdueDays;
    double baseRatePerDay;
    double memberMultiplier;
    double totalAmount;
    bool isPaid;

public:
    // Constructors
    Fine()
        : fineId(""), recordId(""), memberId(""), overdueDays(0),
          baseRatePerDay(5000.0), memberMultiplier(1.0),
          totalAmount(0.0), isPaid(false) {}

    Fine(const std::string& fineId, const std::string& recordId,
         const std::string& memberId, int overdueDays,
         double baseRatePerDay = 5000.0, double memberMultiplier = 1.0,
         bool isPaid = false)
        : fineId(fineId), recordId(recordId), memberId(memberId),
          overdueDays(overdueDays > 0 ? overdueDays : 0),
          baseRatePerDay(baseRatePerDay), memberMultiplier(memberMultiplier),
          isPaid(isPaid) {
        calculateTotal();
    }

    // Tinh tong tien phat
    double calculateTotal() {
        if (overdueDays <= 0) {
            totalAmount = 0.0;
        } else {
            totalAmount = overdueDays * baseRatePerDay * memberMultiplier;
        }
        return totalAmount;
    }

    // Getters
    std::string getFineId() const { return fineId; }
    std::string getRecordId() const { return recordId; }
    std::string getMemberId() const { return memberId; }
    int getOverdueDays() const { return overdueDays; }
    double getBaseRatePerDay() const { return baseRatePerDay; }
    double getMemberMultiplier() const { return memberMultiplier; }
    double getTotalAmount() const { return totalAmount; }
    bool getIsPaid() const { return isPaid; }

    // Setters
    void setFineId(const std::string& fineId) { this->fineId = fineId; }
    void setRecordId(const std::string& recordId) { this->recordId = recordId; }
    void setMemberId(const std::string& memberId) { this->memberId = memberId; }
    void setOverdueDays(int days) {
        this->overdueDays = (days > 0 ? days : 0);
        calculateTotal();
    }
    void setBaseRatePerDay(double rate) {
        this->baseRatePerDay = rate;
        calculateTotal();
    }
    void setMemberMultiplier(double multiplier) {
        this->memberMultiplier = multiplier;
        calculateTotal();
    }
    void setIsPaid(bool paid) { this->isPaid = paid; }

    // Hien thi thong tin phi phat
    void displayInfo() const {
        std::cout << "| " << std::left << std::setw(10) << fineId
                  << "| " << std::setw(10) << recordId
                  << "| " << std::setw(10) << memberId
                  << "| " << std::setw(10) << overdueDays
                  << "| " << std::setw(14) << std::fixed << std::setprecision(0) << totalAmount
                  << "| " << std::setw(14) << (isPaid ? "Da thanh toan" : "Chua thanh toan") << " |" << std::endl;
    }
};

#endif // FINE_H
