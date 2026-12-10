#ifndef FINE_CALCULATOR_H
#define FINE_CALCULATOR_H

#include <string>
#include <vector>
#include "LoanRecord.h"

class AbstractMember;

class FineCalculator {
private:
    double baseDailyFine; // Mức phạt cơ bản ví dụ 5k/1ngày

public:
    explicit FineCalculator(double baseDailyFine = 5000.0);

    double getBaseDailyFine() const;
    void setBaseDailyFine(double fine);

    // Tính phạt theo số ngày quá hạn và hệ số của độc giả
    double calculateFine(int overdueDays, const AbstractMember* member) const;

    // Quá tải tiện lợi khi chỉ có hệ số nhân
    double calculateFine(int overdueDays, double fineMultiplier = 1.0) const;

    // Tính tổng phí phạt từ danh sách phiếu mượn
    double calculateTotalFineFromDays(const std::vector<int>& overdueDaysList,
    double fineMultiplier = 1.0) const;

    // Kiểm tra phiếu mượn đã trả chưa
    bool isLoanSettled(const LoanRecord& loan) const;
};

#endif // FINE_CALCULATOR_H
