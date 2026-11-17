#include "Zombie.hpp"

#include <iostream>

int main(){
	int N = 5;

	std::cout << "---- Horde created ----" << std::endl;
	Zombie* horde;
	horde = zombieHorde(N, "zom");
	if (horde == NULL)
	{
		std::cout << "Invalid horde size" << std::endl;
		return (1);
	}
	std::cout << "---- Announce ----" << std::endl;
	int i = 0;
	while (i < N)
	{
		horde[i].announce();
		i++;
	}
	std::cout << "---- Destruction ----" << std::endl;
	delete[] horde;
	return (0);
}