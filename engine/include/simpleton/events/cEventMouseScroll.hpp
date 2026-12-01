#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventMouseScroll : public IEvent {
        public:
            CEventMouseScroll() = delete;
            CEventMouseScroll(double x, double y) :
                scrollX(x), scrollY(y) 
            {
                mType = EventType::MOUSESCROLL;
            };

            double scrollX, scrollY;
    };
}