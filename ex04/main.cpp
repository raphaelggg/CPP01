#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

std::string replaceAll(const std::string &text, const std::string &s1, const std::string &s2){
	std::string res;
	
	size_t pos = 0;
	size_t found;

	found = text.find(s1, pos);
	while (found != std::string::npos)
	{
		res += text.substr(pos, found - pos);
		res += s2;
		pos = found + s1.length();
		found = text.find(s1, pos);
	}
	res += text.substr(pos);
	return (res);
}

int main(int ac, char **av)
{
	if (ac != 4)
	{
		std::cerr << "correct usage: ./sed <filename> <s1> <s2>" << std::endl;
		return (1);
	}
	std::string filename = av[1];
	std::string s1 = av[2];
	std::string s2 = av[3];
	if (s1.empty())
	{
		std::cerr << "error: s1 is empty" << std::endl;
		return (1);
	}
	std::ifstream in(filename.c_str());
	if (!in.is_open())
	{
		std::cerr << "error: cannot open " << filename << std::endl;
		return (1);
	}

	std::string content;
	std::stringstream tamp;
	tamp << in.rdbuf();
	content = tamp.str();

	std::ofstream out((filename + ".replace").c_str());
	if (!out.is_open())
	{
		std::cerr << "error: cannot create " << filename << ".replace" << std::endl;
		return (1);
	}
	out << replaceAll(content, s1, s2);
	return (0);
}
