#pragma once
#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "AbstractMember.h"

//Create child class "StudentMember"
class StudentMember: public AbstractMember {
	
	public:
		//Create Constructor
		StudentMember( const std::string& memberID,
					   const std::string& name,
					   const std::string& email);
		~StudentMember() = default;
		//Inherit Virtual interface from AbstractMember.h
		int getMaxBorrowLimit() const override;
		double getFineMultiplier() const override;
		int getLoanPeriodDays() const override;
		std::string getMemberType() const override;
};