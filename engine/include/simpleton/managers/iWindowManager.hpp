#pragma once

#include <string>
#include "simpleton/managers/iManager.hpp"

namespace Simpleton {
    class IWindowManager : public IManager {
        public:
            virtual void SetTitle(std::string title) = 0;
    };
}