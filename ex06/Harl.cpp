#include "Harl.hpp"

#include <iostream>
#include <string>

Harl::Harl(void){
}

Harl::~Harl(void){
}

void Harl::debug(void){
	std::cout << "[ DEBUG ]" << "\nI love having extra bacon for my 7XL-double-cheese-triple-pickle-special-ketchup burger. I really do!\n" << std::endl;
}

void Harl::info(void){
	std::cout << "[ INFO ]" << "\nI cannot believe adding extra bacon costs more money. You didn't put enough bacon in my burger! If you did, I wouldn't be asking for more!\n" << std::endl;
}

void Harl::warning(void){
	std::cout << "[ WARNING ]" << "\nI think I deserve to have some extra bacon for free. I've been coming for years, whereas you started working here just last month.\n" << std::endl;
}

void Harl::error(void){
	std::cout << "[ ERROR ]" << "\nThis is unacceptable! I want to speak to the manager now.\n" << std::endl;
}

void Harl::complain(std::string level){
	switch (getLevelIndex(level))
	{
	case 0:
		Harl::debug();
		//fall through
	case 1:
		Harl::info();
		//fall through
	case 2:
		Harl::warning();
		//fall through
	case 3:
		Harl::error();
		break;
	default:
		std::cout << "[ Probably complaining about insignificant problems ]" << std::endl;
	}
}

int Harl::getLevelIndex(std::string level){
	std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};

	for (int i = 0; i < 4; i++){
		if (levels[i] == level)
			return (i);
	}
	return (-1);
}