#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventMousePress : public IEvent {
        public:
            CEventMousePress() = delete;
            CEventMousePress(int buttonCode) :
                mButtonCode(buttonCode) 
            {
                mType = EventType::MOUSEPRESS;
            };

            int mButtonCode = 0;
    };
}