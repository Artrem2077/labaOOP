#ifndef STATUSFACTORY_H
#define STATUSFACTORY_H

#include "StatusType.h"
#include "Status.h"
#include <memory>

class StatusFactory {
public:
    std::unique_ptr<Status> create(StatusType type);
    std::unique_ptr<Status> createFromData(StatusData& data);
};

#endif