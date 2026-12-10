#pragma once
#include <iostream>
#include <fstream>
#include <sstream>

class FilesManager
{
	public:
		FilesManager();
		~FilesManager();
	
		void InputFile(std::string path, std::string text);
		std::string GetStringFile(std::string path);
		void ClearFile(std::string path);
};