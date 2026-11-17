#include "Harl.hpp"

#include <iostream>

int main(void){
	Harl harl;
	
	std::cout << "---- Valid levels ----" << std::endl;
	harl.complain("DEBUG");
	harl.complain("INFO");
	harl.complain("WARNING");
	harl.complain("ERROR");
	std::cout << "---- Invalid levels ----" << std::endl;
	harl.complain("NULNUL");
	harl.complain("debug");
	harl.complain("");
	return (0);
}