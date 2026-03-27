#pragma once

// I don't know if I'll need to use this, but just in case I'll keep it.

#include <iostream>
#include <filesystem>

class PathManager
{
public:
	void initialize(const std::string& executablePath);
	std::string getResourcePath(const std::string& relativePath);

private:
	std::filesystem::path m_basePath;
	std::filesystem::path findProjectRoot(const std::filesystem::path& startPath);
};