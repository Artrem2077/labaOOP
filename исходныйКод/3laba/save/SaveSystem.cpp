#include "SaveSystem.h"
#include <fstream>

bool SaveSystem::save(SaveData& data,const std::string& path){
    std::ofstream file(path);
    if (!file) return false;

    nlohmann::json j = writer_.dataToJson(data);
    file << j.dump(2);
    return file.good();
}

std::optional<SaveData> SaveSystem::load(const std::string& path){
    std::ifstream file(path);
    if (!file) return std::nullopt;

    try {
        nlohmann::json j;
        file >> j;
        return reader_.jsonToData(j);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}