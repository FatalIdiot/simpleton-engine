#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventSecondPassed : public IEvent {
        public:
            CEventSecondPassed() 
            {
                mType = EventType::SECONDPASSED;
            };
    };
}