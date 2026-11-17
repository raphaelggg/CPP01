#ifndef HUMANB_H
#define HUMANB_H

#include "Weapon.hpp"
#include <string>
class HumanB{
	private:
	const std::string _name;
	Weapon*	_weapon;

	public:
	HumanB(const std::string &name);
	~HumanB(void);

	void setWeapon(Weapon &weapon);
	void attack(void);
};

#endif