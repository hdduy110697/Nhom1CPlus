#pragma once
#include "AbstractMember.h"

// Doc gia Sinh vien: muon toi da 3 tai nguyen, 14 ngay, phat 100%
class StudentMember : public AbstractMember {
	public:
		StudentMember(const std::string& memberID,
					  const std::string& name,
					  const std::string& email);

		int getMaxBorrowLimit() const override;
		double getFineMultiplier() const override;
		int getLoanPeriodDays() const override;
		std::string getMemberType() const override;
};
