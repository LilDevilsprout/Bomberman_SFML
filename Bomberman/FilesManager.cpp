#include "FilesManager.h"

FilesManager::FilesManager()
{
	std::cout << "new file manager" << std::endl;
}

FilesManager::~FilesManager()
{
	std::cout << "file manager destroyed" << std::endl;
}

void FilesManager::InputFile(std::string path, std::string text)
{
	std::ofstream file(path, std::ios_base::app);
	if (file.is_open())
	{
		file << text << std::endl;
	}
	file.close();
}

std::string FilesManager::GetStringFile(std::string path)
{
	std::ifstream file(path);
	if (file.is_open())
	{
		std::string result;
		std::string line;
		while (std::getline(file, line))
		{
			result += line + "\n";
		}
		return result;
	}
}

void FilesManager::ClearFile(std::string path)
{
	std::ofstream file(path);
	file.clear();
}

bool FilesManager::hasHigherScore(std::string string1, std::string string2)
{
	size_t sep1 = string1.find(':');
	size_t sep2 = string2.find(':');
	if (sep1 != std::string::npos && sep2 != std::string::npos)
	{
		std::string val1 = string1.substr(sep1 + 2);
		std::string val2 = string2.substr(sep2 + 2);
		return std::stoi(val1) > std::stoi(val2);
	}
	else if (sep1 != std::string::npos && (string2.find("Égalité") || string1.find(" galit ")))
	{
		return true;
	}
	else if (sep2 != std::string::npos && (string1.find("Égalité") || string1.find(" galit ")))
	{
		return false;
	}
	else
	{
		return false;
	}
	return true;
}

void FilesManager::SortFile(std::string path)
{
	std::ifstream fileRead(path);
	if (fileRead.is_open())
	{
		std::list<std::string> result;
		std::string line;
		while (std::getline(fileRead, line))
		{
			result.push_back(line);
			result.sort([this](std::string& s1, std::string& s2) {return hasHigherScore(s1, s2);});// le this dans capture est probablement gros
		}
		 ClearFile(path);

		for (std::string el : result)
		{
			InputFile(path, el);
		}
	}
}
