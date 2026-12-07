#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "SaveData.h"
#include "JsonWriter.h"
#include "JsonReader.h"
#include <string>
#include <optional>

class SaveSystem{
    JsonWriter writer_;
    JsonReader reader_;
public:
    bool save(SaveData& data, const std::string& path);
    std::optional<SaveData> load(const std::string& path);

};

#endif