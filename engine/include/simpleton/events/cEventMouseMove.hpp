#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventMouseMove : public IEvent {
        public:
            CEventMouseMove() = delete;
            CEventMouseMove(double x, double y) :
                x(x), y(y) 
            {
                mType = EventType::MOUSEMOVE;
            };

            double x, y;
    };
}