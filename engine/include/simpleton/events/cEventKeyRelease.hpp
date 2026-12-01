#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventKeyRelease : public IEvent {
        public:
            CEventKeyRelease() = delete;
            CEventKeyRelease(int keyCode) :
                mKeyCode(keyCode) 
            {
                mType = EventType::KEYRELEASE;
            };

            int mKeyCode = 0;
    };
}