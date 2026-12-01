#pragma once

#include "simpleton/events/iEvent.hpp"

namespace Simpleton {
    class CEventWindowClose : public IEvent {
        public:
            CEventWindowClose()
            {
                mType = EventType::WINDOWCLOSE;
            };
    };
}