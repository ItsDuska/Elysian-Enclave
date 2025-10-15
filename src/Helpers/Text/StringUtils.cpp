#include "StringUtils.h"

std::string strUtil::firstNameFromString(const std::string& original)
{
    const size_t underscorePos = original.find('_');
    return (underscorePos != std::string::npos) ? original.substr(0, underscorePos) : original;
}

std::string strUtil::fileNameFromPath(const std::filesystem::path& path)
{
    return path.filename().string();
}

std::string strUtil::firstNameFromPath(const std::filesystem::path& path)
{
    return firstNameFromString(fileNameFromPath(path));
}


