#include "Zombie.hpp"
#include <cstddef>
#include <string>

Zombie* zombieHorde( int N, std::string name ){
	if (N <= 0)
		return (NULL);
	Zombie* tab = new Zombie[N];
	int i = 0;
	while (i < N)
	{
		tab[i].setName(name);
		i++;
	}
	return (tab);
}
