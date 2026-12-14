#pragma once
#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "AbstractMember.h"

//Create child class "FacultyMember"
class FacultyMember: public AbstractMember {
	
	public:
		//Create Constructor
		FacultyMember( const std::string& memberID,
					   const std::string& name,
					   const std::string& email);
		~FacultyMember() = default;
		//Inherit Virtual interface from AbstractMember.h
		int getMaxBorrowLimit() const override;
		double getFineMultiplier() const override;
		int getLoanPeriodDays() const override;
		std::string getMemberType() const override;
};