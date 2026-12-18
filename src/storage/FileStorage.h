#pragma once
#include "IStorage.h"
#include <string>

class FileStorage : public IStorage {
public:
    explicit FileStorage(const std::string& filePath);

    std::vector<Contact> load() override;
    bool save(const std::vector<Contact>& contacts) override;

private:
    std::string filePath;
};