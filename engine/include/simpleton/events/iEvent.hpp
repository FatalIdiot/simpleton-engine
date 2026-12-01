#pragma once

namespace Simpleton {
    enum class EventType {
        KEYPRESS,
        KEYRELEASE,
        MOUSEMOVE,
        MOUSEPRESS,
        MOUSERELEASE,
        MOUSESCROLL,
        SECONDPASSED,
        WINDOWCLOSE
    };

    class IEvent {
        public:
            virtual ~IEvent() = default;
            EventType mType;
    };

    template<typename T>
    const T* EventCast(const IEvent& event)
    {
        return dynamic_cast<const T*>(&event);
    }
}