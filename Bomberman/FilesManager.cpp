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
