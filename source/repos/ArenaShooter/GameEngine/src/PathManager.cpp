#include "PathManager.h"

std::filesystem::path PathManager::findProjectRoot(const std::filesystem::path& startPath)
{
	auto currentPath = startPath;

	while (currentPath.has_parent_path() && !std::filesystem::exists(currentPath / "res"))
	{
		currentPath = currentPath.parent_path();
	}

	if (std::filesystem::exists(currentPath / "res"))
		return currentPath;

	throw std::runtime_error("Could not find resources directory in parent directories");
}

void PathManager::initialize(const std::string& executablePath)
{
	std::filesystem::path execPath(executablePath);
	auto projectRoot = findProjectRoot(execPath.parent_path());
	m_basePath = projectRoot / "res";
}

std::string PathManager::getResourcePath(const std::string& relativePath)
{
	std::string fullPath = (PathManager::m_basePath / relativePath).string();
	std::cout << "Loading resource: " << fullPath << std::endl;
	return fullPath;
}
