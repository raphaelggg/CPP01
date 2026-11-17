#ifndef WEAPON_H
#define WEAPON_H

#include <string>
class Weapon{
	private:
	std::string _type;

	public:
	Weapon(const std::string &type);
	~Weapon(void);

	/* == Getter == */
	const std::string &getType(void) const;

	/* == Setter == */
	void setType(const std::string &type);
};

#endif
