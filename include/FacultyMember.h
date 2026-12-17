#pragma once
#include "AbstractMember.h"

// Doc gia Giang vien: muon toi da 10 tai nguyen, 30 ngay, phat 50%
class FacultyMember : public AbstractMember {
	public:
		FacultyMember(const std::string& memberID,
					  const std::string& name,
					  const std::string& email);

		int getMaxBorrowLimit() const override;
		double getFineMultiplier() const override;
		int getLoanPeriodDays() const override;
		std::string getMemberType() const override;
};
