#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventMouseRelease : public IEvent {
        public:
            CEventMouseRelease() = delete;
            CEventMouseRelease(int buttonCode) :
                mButtonCode(buttonCode) 
            {
                mType = EventType::MOUSERELEASE;
            };

            int mButtonCode = 0;
    };
}