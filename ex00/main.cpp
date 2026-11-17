#include "Zombie.hpp"
#include <iostream>

int main(void){
	std::cout << "---- newZombie ----" << std::endl;
	Zombie* z;
	z = newZombie("Foo");
	z->announce();
	std::cout << "---- randomChump ----" << std::endl;
	randomChump("Bar");

	std::cout << "---- delete Foo ----" << std::endl;
	delete z;

	return (0);
}