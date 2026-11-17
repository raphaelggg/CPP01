#ifndef HUMANA_H
#define HUMANA_H

#include "Weapon.hpp"

#include <string>
class HumanA{
	private:
	const std::string _name;
	Weapon &_weapon;

	public:
	HumanA(const std::string &name, Weapon &weapon);
	~HumanA(void);

	void attack(void);
};

#endif