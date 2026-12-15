#include "FineCalculator.h"
#include "AbstractMember.h"

FineCalculator::FineCalculator(double baseDailyFine)
    : baseDailyFine(baseDailyFine >= 0.0 ? baseDailyFine : 0.0) {}

double FineCalculator::getBaseDailyFine() const {
    return baseDailyFine;
}

void FineCalculator::setBaseDailyFine(double fine) {
    baseDailyFine = (fine >= 0.0) ? fine : 0.0;
}

double FineCalculator::calculateFine(int overdueDays, const AbstractMember* member) const {
    if (overdueDays <= 0 || member == nullptr) {
        return 0.0;
    }

    double multiplier = member->getFineMultiplier();
    if (multiplier < 0.0) {
        multiplier = 0.0;
    }

    return static_cast<double>(overdueDays) * baseDailyFine * multiplier;
}

double FineCalculator::calculateFine(int overdueDays, double fineMultiplier) const {
    if (overdueDays <= 0 || fineMultiplier < 0.0) {
        return 0.0;
    }

    return static_cast<double>(overdueDays) * baseDailyFine * fineMultiplier;
}

double FineCalculator::calculateTotalFineFromDays(const std::vector<int>& overdueDaysList,
                                                  double fineMultiplier) const {
    if (fineMultiplier < 0.0) {
        return 0.0;
    }

    double total = 0.0;
    for (int days : overdueDaysList) {
        if (days > 0) {
            total += static_cast<double>(days) * baseDailyFine * fineMultiplier;
        }
    }
    return total;
}

bool FineCalculator::isLoanSettled(const LoanRecord& loan) const {
    return loan.getIsReturned();
}
