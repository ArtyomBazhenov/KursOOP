#pragma once
#include <vector>
#include <string>
#include "../models/Contact.h"

class IStorage {
public:
    virtual ~IStorage() = default;
    virtual std::vector<Contact> load() = 0;
    virtual bool save(const std::vector<Contact>& contacts) = 0;
};