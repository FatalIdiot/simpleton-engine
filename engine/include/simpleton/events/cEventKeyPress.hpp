#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventKeyPress : public IEvent {
        public:
            CEventKeyPress() = delete;
            CEventKeyPress(int keyCode) :
                mKeyCode(keyCode) 
            {
                mType = EventType::KEYPRESS;
            };

            int mKeyCode = 0;
    };
}