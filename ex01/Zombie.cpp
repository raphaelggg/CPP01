#include "Zombie.hpp"
#include <iostream>
#include <string>

Zombie::Zombie(void) : _name(){
	std::cout << "Objet construit" << std::endl;
}

Zombie::~Zombie(void){
	std::cout << _name << " is destroyed" << std::endl;
}

void Zombie::announce(void){
	std::cout << _name << ": " << "BraiiiiiiinnnzzzZ..." << std::endl;
}

void Zombie::setName(std::string name){
	_name = name;
}