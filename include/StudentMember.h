#pragma once
#include "AbstractMember.h"

//Create child class "StudentMember"
class StudentMember: public AbstractMember {
	
	public:
		//Create Constructor
		StudentMember( const std::string& memberID,
					   const std::string& name,
					   const std::string& email);
		~StudentMember() = default;
		//Inherit Virtual interface
		int getMaxBorrowLimit() const override;
		double getFineMultiplier() const override;
};