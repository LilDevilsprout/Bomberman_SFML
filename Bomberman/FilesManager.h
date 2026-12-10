#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <list>
#include <algorithm>

class FilesManager
{
	public:
		FilesManager();
		~FilesManager();
	
		void InputFile(std::string path, std::string text);
		std::string GetStringFile(std::string path);
		void SortFile(std::string path);

	private:
		void ClearFile(std::string path);
		bool hasHigherScore(std::string string1, std::string string2);
};