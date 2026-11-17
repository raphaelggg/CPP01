#include "HumanA.hpp"
#include <string>
#include <iostream>

HumanA::HumanA(const std::string &name, Weapon &weapon) : _name(name), _weapon(weapon){

}

HumanA::~HumanA(void){
}

void HumanA::attack(void){
	std::cout << _name << " attacks with their " << _weapon.getType() << std::endl;
}